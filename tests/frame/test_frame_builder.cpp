#include <compiler/backend/frame/FrameBuilder.h>
#include <gtest/gtest.h>

#include <cstddef>

using cpp20::compiler::backend::FrameBuilder;
using cpp20::compiler::backend::abi::ABIContract;

TEST(FrameBuilderTest, BuildsFramesThatMeetTheContract) {
    FrameBuilder builder;
    const auto params =
        builder.classifyParameters({{4, 4}, {8, 8}, {8, 8}, {8, 8}, {4, 4}, {4, 4}});

    for (const std::size_t localSize : {0u, 4u, 8u, 12u, 16u, 20u, 32u}) {
        const auto layout = builder.buildFrameLayout(params, localSize, 24);
        EXPECT_TRUE(ABIContract::validateFrameLayout(layout)) << localSize << " bytes of locals";
        EXPECT_EQ(layout.totalSize, ABIContract::calculateStackSize(params, localSize, 24));
        EXPECT_EQ(layout.parameterAreaSize, 16u) << "the fifth and the sixth argument";
    }
}

TEST(FrameBuilderTest, RejectsAFrameThatBreaksTheContract) {
    FrameBuilder builder;
    auto layout = builder.buildFrameLayout({}, 16, 0);
    ASSERT_TRUE(builder.validateFrame(layout));

    layout.shadowSpaceSize = 0;
    EXPECT_FALSE(builder.validateFrame(layout));
}
