// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <charconv>
#include <cmath>
#include <cstdint>
#include <string_view>

namespace Vulkan {
inline std::int64_t NativeFenceBatchNs(std::string_view text) {
    constexpr std::int64_t Default = 2'000'000;
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == text.npos) return Default;
    text.remove_prefix(first);
    text = text.substr(0, text.find_last_not_of(" \t\r\n") + 1);
    double ms{};
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), ms);
    // Keep malformed settings from turning a batching interval into an indefinite wait.
    if (error != std::errc{} || end != text.data() + text.size() || !std::isfinite(ms) ||
        ms < 0 || ms > 1000) return Default;
    return static_cast<std::int64_t>(ms * 1'000'000.0);
}

inline bool SubmitNativeFence(bool pipelined, bool flush, bool hold_flush, bool readbacks, bool address_pending,
                               bool direct_hold, std::int64_t now, std::int64_t last_submit,
                               std::int64_t interval) {
    if (hold_flush || readbacks || address_pending || !direct_hold) return true;
    if (!flush) return false;
    if (!pipelined) return true; // no recorder-idle progress hook in this mode
    return interval <= 0 || last_submit <= 0 || now < last_submit || now - last_submit >= interval;
}

// FIX-SGT-273's immediate held-label flush exists for slow GPUs (e.g. Radeon 610M
// running 50-400 ms GPU-bound frames), where batching a held label delays it behind a whole GPU
// frame and drops GT7 HUD text. On a fast GPU that is CPU-bound (slow flip intervals >50 ms, but
// deferred fences still finish on the GPU in ~0.5-3 ms), flushing every held label turns into
// ~150+ extra vkQueueSubmits per frame and can trap frame times above the 33 ms turn-off point.
// Require both slow flip intervals and real GPU completion lag before enabling immediate flushes.
inline bool HeldLabelShouldFlush(bool currently_on, double flip_avg_ms, double gpu_lag_ms) {
    if (!std::isfinite(flip_avg_ms) || !std::isfinite(gpu_lag_ms)) return false;
    const bool flip_slow = currently_on ? flip_avg_ms > 33.0 : flip_avg_ms > 50.0;
    const bool gpu_slow = currently_on ? gpu_lag_ms > 8.0 : gpu_lag_ms > 15.0;
    return flip_slow && gpu_slow;
}
} // namespace Vulkan
