#include <gtest/gtest.h>

#include "../DRG.h"

TEST(DRGIteratorSubtractionAssignmentTest, PositiveOffsetOnEmptyListRemainsAtEnd) {
    DRG<int, int> list;
    auto iterator = list.end();

    auto result = (iterator -= 3);

    EXPECT_EQ(iterator, list.end());
    EXPECT_EQ(result, list.end());
}

TEST(DRGIteratorSubtractionAssignmentTest, ZeroOffsetLeavesIteratorUnchanged) {
    DRG<int, int> list;
    auto iterator = list.end();

    iterator -= 0;

    EXPECT_EQ(iterator, list.end());
}

TEST(DRGIteratorSubtractionAssignmentTest, NegativeOffsetLeavesIteratorUnchanged) {
    DRG<int, int> list;
    auto iterator = list.end();

    iterator -= -3;

    EXPECT_EQ(iterator, list.end());
}