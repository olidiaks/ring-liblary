#include <gtest/gtest.h>

#include <utility>

#include "../DRL.h"

TEST(DRGIteratorMoveAssignmentTest, AssignsSourcePositionToDestination) {
    DRL<int, int> sourceContainer;
    DRL<int, int> destinationContainer;
    auto source = sourceContainer.end();
    auto destination = destinationContainer.end();
    auto expected = source;

    auto result = (destination = std::move(source));

    EXPECT_EQ(destination, expected);
    EXPECT_EQ(result, expected);
}