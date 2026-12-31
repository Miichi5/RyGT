// SPDX-FileCopyrightText: Copyright 2026 shadPS4 Emulator Project
// SPDX-License-Identifier: GPL-2.0-or-later

// FEAT-SGT-127: when a slice of the preparation tour is over, and whether it ran whole.

#include <gtest/gtest.h>
#include "ryty_gpu/prepare_tour.h"

namespace {

using PrepareTour::End;
using PrepareTour::Slice;

TEST(PrepareTour, FirstLoadOpensTheSliceAndWaitsThirtySeconds) {
    Slice slice;
    EXPECT_TRUE(PrepareTour::NoteLoad(slice, 10.0));
    EXPECT_FALSE(PrepareTour::WentQuiet(slice, 39.9));
    EXPECT_TRUE(PrepareTour::WentQuiet(slice, 40.0));
}

TEST(PrepareTour, LaterLoadsDoNotReopen) {
    Slice slice;
    PrepareTour::NoteLoad(slice, 0.0);
    EXPECT_FALSE(PrepareTour::NoteLoad(slice, 1.0));
    EXPECT_EQ(slice.loads, 2u);
}

TEST(PrepareTour, CarsEndAfterTwentySeconds) {
    Slice slice;
    for (int i = 0; i < 100; ++i) {
        PrepareTour::NoteLoad(slice, i * 1.0 + (i == 50 ? 0.4 : 0.0)); // longest gap 1.4 s
    }
    EXPECT_DOUBLE_EQ(PrepareTour::QuietSeconds(slice), 20.0);
    EXPECT_FALSE(PrepareTour::WentQuiet(slice, 99.0 + 19.9));
    EXPECT_TRUE(PrepareTour::WentQuiet(slice, 99.0 + 20.0));
}

TEST(PrepareTour, CoursesWaitSixTimesTheirLongestGap) {
    Slice slice;
    PrepareTour::NoteLoad(slice, 0.0);
    PrepareTour::NoteLoad(slice, 5.5);
    PrepareTour::NoteLoad(slice, 13.8); // 8.3 s
    EXPECT_NEAR(PrepareTour::QuietSeconds(slice), 49.8, 1e-9);
}

TEST(PrepareTour, ASlowPcWaitsTwoMinutesAtMost) {
    Slice slice;
    PrepareTour::NoteLoad(slice, 0.0);
    PrepareTour::NoteLoad(slice, 40.0);
    EXPECT_DOUBLE_EQ(PrepareTour::QuietSeconds(slice), 120.0);
}

TEST(PrepareTour, AClosedSliceNeverWentQuiet) {
    Slice slice;
    EXPECT_FALSE(PrepareTour::WentQuiet(slice, 1000.0));
}

TEST(PrepareTour, ReopeningStartsAFreshSlice) {
    Slice slice;
    PrepareTour::NoteLoad(slice, 0.0);
    PrepareTour::NoteLoad(slice, 60.0);
    slice.open = false; // closed by its caller
    EXPECT_TRUE(PrepareTour::NoteLoad(slice, 100.0));
    EXPECT_EQ(slice.loads, 1u);
    EXPECT_DOUBLE_EQ(PrepareTour::QuietSeconds(slice), 30.0);
}

TEST(PrepareTour, WholeOnlyWhenEveryQueuedLoadStarted) {
    EXPECT_TRUE(PrepareTour::RanWhole(500, 500u));
    EXPECT_TRUE(PrepareTour::RanWhole(501, 500u));
    EXPECT_FALSE(PrepareTour::RanWhole(499, 500u));
    EXPECT_FALSE(PrepareTour::RanWhole(10, std::nullopt));
    EXPECT_FALSE(PrepareTour::RanWhole(0, 0u));
}

TEST(PrepareTourChoices, NothingLeftOutByDefault) {
    const auto choices = PrepareTour::ParseLeaveOut("");
    EXPECT_TRUE(choices.drivers && choices.crowds && choices.wheels && choices.reward && choices.showroom);
    EXPECT_EQ(choices.unknown, 0u);
}

TEST(PrepareTourChoices, LeavesOutTheShowroom) { // FEAT-SGT-385
    const auto choices = PrepareTour::ParseLeaveOut("showroom");
    EXPECT_FALSE(choices.showroom);
    EXPECT_TRUE(choices.drivers && choices.crowds && choices.wheels && choices.reward);
    EXPECT_EQ(choices.unknown, 0u);
}

TEST(PrepareTourChoices, ReadsTheListWithSpaces) {
    const auto choices = PrepareTour::ParseLeaveOut(" crowds, reward ,,");
    EXPECT_TRUE(choices.drivers);
    EXPECT_FALSE(choices.crowds);
    EXPECT_TRUE(choices.wheels);
    EXPECT_FALSE(choices.reward);
    EXPECT_EQ(choices.unknown, 0u);
}

TEST(PrepareTourChoices, CountsUnknownWords) {
    const auto choices = PrepareTour::ParseLeaveOut("drivers,tyres,Wheels");
    EXPECT_FALSE(choices.drivers);
    EXPECT_TRUE(choices.wheels); // the words are lower case
    EXPECT_EQ(choices.unknown, 2u);
}

TEST(PrepareTourEnd, WholeIsDone) {
    EXPECT_EQ(PrepareTour::HowItEnds(true, false, false), End::Done);
    EXPECT_EQ(PrepareTour::HowItEnds(true, false, true), End::Done);
}

TEST(PrepareTourEnd, ACarChangeAlwaysRunsItAgain) {
    EXPECT_EQ(PrepareTour::HowItEnds(false, true, false), End::Again);
    EXPECT_EQ(PrepareTour::HowItEnds(false, true, true), End::Again);
}

TEST(PrepareTourEnd, StoppedShortTwiceIsLeft) {
    EXPECT_EQ(PrepareTour::HowItEnds(false, false, false), End::Again);
    EXPECT_EQ(PrepareTour::HowItEnds(false, false, true), End::GiveUp);
}

// FIX-SGT-586: race-pause state transitions for GT7 shader preparation.
TEST(PrepareTourRacePause, IdleDemoOnlyFromMenusWithoutRaceContext) {
    // True idle demo: no race app, not held for a place's page, no newer race-app file.
    EXPECT_TRUE(PrepareTour::IsIdleDemoRise(false, false, 100, 100));
    EXPECT_TRUE(PrepareTour::IsIdleDemoRise(false, false, 90, 100));
    // Active race app or newer marker is a real race.
    EXPECT_FALSE(PrepareTour::IsIdleDemoRise(true, false, 100, 100));
    EXPECT_FALSE(PrepareTour::IsIdleDemoRise(false, false, 101, 100));
    // Pre-race load/menu >15s timeout while still held on a circuit's page: never an idle demo.
    EXPECT_FALSE(PrepareTour::IsIdleDemoRise(false, true, 100, 100));
}

TEST(PrepareTourRacePause, PauseHoldsInRaceAndOnPlacePage) {
    EXPECT_FALSE(PrepareTour::ShouldPauseTour(false, true, true));
    EXPECT_FALSE(PrepareTour::ShouldPauseTour(true, false, false));
    EXPECT_TRUE(PrepareTour::ShouldPauseTour(true, true, false));
    EXPECT_TRUE(PrepareTour::ShouldPauseTour(true, false, true));
    EXPECT_TRUE(PrepareTour::ShouldPauseTour(true, true, true));
}

} // namespace
