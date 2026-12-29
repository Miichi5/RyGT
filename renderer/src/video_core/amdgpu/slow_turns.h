// SPDX-FileCopyrightText: Copyright 2026 RyGT Team
// SPDX-License-Identifier: GPL-2.0-or-later
// DIAG-SGT-531: which thread sets the pace. In a build with RYGT_SLOW_TURNS defined here, RYTY_SLOW_TURNS=<us> with one SHADGT_RECORDERS
// (3) gives one stage after the other so many us of work more a picture, 16 pictures each, and the lines of the turns say how much longer
// the pictures took for it: near all of it for the one everything waits for, nothing for one with time to spare. RYTY_SLOW_ONLY: one alone. In any other build
// nothing of this is there.
#pragma once
// #define RYGT_SLOW_TURNS
#ifdef RYGT_SLOW_TURNS
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdlib>
#include <utility>
#include <immintrin.h>
#include "common/types.h"

namespace AmdGpu::SlowTurns {

enum Stage : u32 { None, Commands, Recorder, Helpers, Vulkan, Card, Slowed, SeenBefore = Slowed, JobsBefore, SmallBefore, ShorterPasses, FewerJobs, Further, NextBefore, Count };
inline constexpr std::array<const char*, Count> Names{"as it is", "command thread more", "main recorder more", "helpers more", "Vulkan thread more", "card more", "draws recognised as before", "jobs looked up as before", "without the small changes", "shorter passes shared", "128 jobs elsewhere", "768 ahead", "without the last two changes"};
inline std::atomic<u32> g_stage{};
inline std::atomic<u64> g_frame{}, g_ticks{}; ///< the picture being decoded; what is asked for, in ticks
inline std::array<std::atomic<u64>, Count> g_added{};
inline u32 g_quiet_turns = 0; ///< the replay's: turns of a flight so far (the decoder's)

inline u32 Asked() {
    static const u32 us = [] {
        const char* const env = std::getenv("RYTY_SLOW_TURNS");
        return env ? u32(std::strtoul(env, nullptr, 10)) : 0u;
    }();
    return us;
}
constexpr Stage OfRecorder(u32 who) noexcept { return who == 0 ? Recorder : Helpers; }
/// RYTY_SLOW_ONLY=<stage>: that one alone against the pictures as they are; 6: without PERF-SGT-533 and 534; 7: without 535; 8: without 535, 550 and 551. Numbers that were
/// never compared: 9: a pass is long from 16 draws, not 32 (24 the last time, not 48); 10: 128 jobs ahead outside of long passes, not 256;
/// 11: 768 draws ahead, not 512; 12: without PERF-SGT-553 and 554. Several, "8,9,11": each in its turn.
struct Chosen {
    std::array<u32, 7> of{};
    u32 count = 0;
};
inline const Chosen& Only() {
    static const Chosen only = [] {
        Chosen chosen;
        for (const char* at = std::getenv("RYTY_SLOW_ONLY"); at && *at && chosen.count < chosen.of.size();) {
            char* end = nullptr;
            const u32 stage = u32(std::strtoul(at, &end, 10));
            if (end == at) break;
            if (stage != 0 && stage < Count) chosen.of[chosen.count++] = stage;
            at = *end == ',' ? end + 1 : "";
        }
        return chosen;
    }();
    return only;
}
inline u32 Turns() { return Only().count != 0 ? Only().count + 1 : u32(Slowed); }
inline bool Is(Stage stage) { return g_stage.load(std::memory_order_relaxed) == stage; }
inline bool SeenAsBefore() { return g_stage.load(std::memory_order_relaxed) == SeenBefore; }
inline bool JobsAsBefore() { return Is(JobsBefore) || Is(SmallBefore); }
inline bool SmallAsBefore() { return g_stage.load(std::memory_order_relaxed) == SmallBefore; }
inline u32 StageOf(u32 arm) { return arm != 0 && Only().count != 0 ? Only().of[arm - 1] : arm; }
/// `units` of the stage's work are about to be done: its share of the time, going by how many a picture has. Its own thread's.
[[gnu::noinline]] inline void Take(Stage stage, u32 units = 1) noexcept {
    struct Seen {
        u64 frame{}, units{}, frames{}; ///< over the last 16 to 32 pictures: a thread is not at a picture's end when the decoder is
    };
    static thread_local std::array<Seen, Count> seen{};
    static thread_local bool helper = false; // (they draw by the main recorder's function)
    helper |= stage == Helpers;
    if (Asked() == 0 || (helper && stage == Recorder)) return;
    Seen& s = seen[stage];
    if (const u64 frame = g_frame.load(std::memory_order_relaxed); frame != s.frame) {
        if (s.frame != 0) s.frames += frame - s.frame;
        s.frame = frame;
        if (s.frames >= 32) s.frames /= 2, s.units /= 2;
    }
    s.units += units;
    if (g_stage.load(std::memory_order_relaxed) != stage || s.frames < 8) return;
    const u64 from = __rdtsc(), more = g_ticks.load(std::memory_order_relaxed) * units * s.frames / s.units;
    while (__rdtsc() - from < more) _mm_pause();
    g_added[stage].fetch_add(__rdtsc() - from, std::memory_order_relaxed);
}
/// For the card, once a picture: true, and it gets a fill.
inline bool TakeCard() noexcept {
    static u64 last{};
    const u64 frame = g_frame.load(std::memory_order_relaxed);
    if (Asked() == 0 || g_stage.load(std::memory_order_relaxed) != Card || std::exchange(last, frame) == frame) return false;
    g_added[Card].fetch_add(1, std::memory_order_relaxed);
    return true;
}

} // namespace AmdGpu::SlowTurns
#define SLOW_TURN(...) ::AmdGpu::SlowTurns::Take(::AmdGpu::SlowTurns::__VA_ARGS__)
#define SLOW_TURN_AND(...) && (__VA_ARGS__)
#define SLOW_TURN_OR(...) || (__VA_ARGS__)
#else
#define SLOW_TURN(...) ((void)0)
#define SLOW_TURN_AND(...)
#define SLOW_TURN_OR(...)
#endif