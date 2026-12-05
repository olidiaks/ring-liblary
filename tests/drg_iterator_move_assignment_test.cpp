#include <gtest/gtest.h>

#include <utility>

#include "../DRG.h"

TEST(DRGIteratorMoveAssignmentTest, AssignsSourcePositionToDestination) {
    DRG<int, int> sourceContainer;
    DRG<int, int> destinationContainer;
    auto source = sourceContainer.end();
    auto destination = destinationContainer.end();
    auto expected = source;

    auto result = (destination = std::move(source));

    EXPECT_EQ(destination, expected);
    EXPECT_EQ(result, expected);
}