#include <gtest/gtest.h>

#include "../DRL.h"

TEST(DRGIteratorSubtractionAssignmentTest, PositiveOffsetOnEmptyListRemainsAtEnd) {
    DRL<int, int> list;
    auto iterator = list.end();

    auto result = (iterator -= 3);

    EXPECT_EQ(iterator, list.end());
    EXPECT_EQ(result, list.end());
}

TEST(DRGIteratorSubtractionAssignmentTest, ZeroOffsetLeavesIteratorUnchanged) {
    DRL<int, int> list;
    auto iterator = list.end();

    iterator -= 0;

    EXPECT_EQ(iterator, list.end());
}

TEST(DRGIteratorSubtractionAssignmentTest, NegativeOffsetLeavesIteratorUnchanged) {
    DRL<int, int> list;
    auto iterator = list.end();

    iterator -= -3;

    EXPECT_EQ(iterator, list.end());
}