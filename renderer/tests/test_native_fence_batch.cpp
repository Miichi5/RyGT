// SPDX-License-Identifier: GPL-2.0-or-later
#include <cmath>
#include <limits>
#include <gtest/gtest.h>
#include "video_core/renderer_vulkan/native_fence_batch.h"

TEST(NativeFenceBatch, OnlyOptionalDirectHeldFlushesShareTheInterval) {
    using Vulkan::SubmitNativeFence;
    EXPECT_TRUE(SubmitNativeFence(true, true, false, false, false, true, 5'000'000, 0, 2'000'000));
    EXPECT_FALSE(SubmitNativeFence(true, true, false, false, false, true, 6'000'000, 5'000'000, 2'000'000));
    EXPECT_TRUE(SubmitNativeFence(true, true, false, false, false, true, 7'000'000, 5'000'000, 2'000'000));
    EXPECT_TRUE(SubmitNativeFence(true, true, false, false, false, true, 4'000'000, 5'000'000, 2'000'000));
    EXPECT_TRUE(SubmitNativeFence(true, true, false, false, false, true, 6'000'000, 5'000'000, 0));
    EXPECT_TRUE(SubmitNativeFence(true, false, true, false, false, true, 6'000'000, 5'000'000, 2'000'000));
    EXPECT_TRUE(SubmitNativeFence(true, false, false, true, false, true, 6'000'000, 5'000'000, 2'000'000));
    EXPECT_TRUE(SubmitNativeFence(true, false, false, false, true, true, 6'000'000, 5'000'000, 2'000'000));
    EXPECT_TRUE(SubmitNativeFence(true, false, false, false, false, false, 6'000'000, 5'000'000, 2'000'000));
    EXPECT_FALSE(SubmitNativeFence(true, false, false, false, false, true, 10'000'000, 5'000'000, 2'000'000));
    // Without an idle callback, a VO-label waiter can be the next operation.
    // Its preceding mandatory flush must never be batched.
    EXPECT_TRUE(SubmitNativeFence(false, true, false, false, false, true, 6'000'000, 5'000'000, 2'000'000));
}

TEST(NativeFenceBatch, ParsesAnExplicitOffAndRejectsMalformedIntervals) {
    using Vulkan::NativeFenceBatchNs;
    EXPECT_EQ(NativeFenceBatchNs(""), 2'000'000);
    EXPECT_EQ(NativeFenceBatchNs("0"), 0);
    EXPECT_EQ(NativeFenceBatchNs(" 2.5 "), 2'500'000);
    for (const auto value : {"-1", "nan", "inf", "1x", "2000", "1e1000"})
        EXPECT_EQ(NativeFenceBatchNs(value), 2'000'000);
}

TEST(NativeFenceBatch, HeldLabelFlushRequiresGpuBacklogNotCpuBottleneck) {
    using Vulkan::HeldLabelShouldFlush;
    // Fast GPU that is CPU-bound (slow flips 55-90 ms, GPU fences finishing in 0.5-3 ms):
    // must NOT trigger FIX-SGT-273 immediate-flush storm.
    EXPECT_FALSE(HeldLabelShouldFlush(false, 55.0, 0.7));
    EXPECT_FALSE(HeldLabelShouldFlush(false, 90.0, 2.5));
    EXPECT_FALSE(HeldLabelShouldFlush(false, 65.0, 15.0));

    // Slow GPU (e.g. Radeon 610M at 55-400 ms GPU-bound frames): activates cleanly.
    EXPECT_TRUE(HeldLabelShouldFlush(false, 55.0, 25.0));
    EXPECT_TRUE(HeldLabelShouldFlush(false, 180.0, 120.0));

    // Hysteresis once active: stays on while frames > 33 ms and GPU lag > 8 ms.
    EXPECT_TRUE(HeldLabelShouldFlush(true, 40.0, 10.0));
    EXPECT_TRUE(HeldLabelShouldFlush(true, 34.0, 8.5));

    // Turns back off once GPU backlog clears, even if CPU still keeps frames at 40 ms.
    EXPECT_FALSE(HeldLabelShouldFlush(true, 45.0, 8.0));
    EXPECT_FALSE(HeldLabelShouldFlush(true, 60.0, 2.0));

    // Turns back off once frames speed up below 33 ms.
    EXPECT_FALSE(HeldLabelShouldFlush(true, 33.0, 20.0));
    EXPECT_FALSE(HeldLabelShouldFlush(true, 16.7, 12.0));

    // Rejects non-finite inputs safely.
    EXPECT_FALSE(HeldLabelShouldFlush(false, std::nan(""), 30.0));
    EXPECT_FALSE(HeldLabelShouldFlush(true, 60.0, std::numeric_limits<double>::infinity()));
}
