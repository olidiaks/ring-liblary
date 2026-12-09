#include <gtest/gtest.h>

#include "../DRL.h"

TEST(DRGIteratorAdditionAssignmentTest, PositiveOffsetMovesIteratorAndReturnsUpdatedPosition) {
    DRL<int, int> list;
    list.insert(1, 10);
    list.insert(2, 20);
    list.insert(3, 30);

    auto iterator = list.begin();
    auto expected = list.begin();
    ++expected;
    ++expected;

    auto result = iterator += 2;

    EXPECT_TRUE(iterator == expected);
    EXPECT_TRUE(result == expected);
}

TEST(DRGIteratorAdditionAssignmentTest, ZeroOffsetKeepsIteratorAtSamePosition) {
    DRL<int, int> list;
    list.insert(1, 10);

    auto iterator = list.begin();
    auto result = iterator += 0;

    EXPECT_TRUE(iterator == list.begin());
    EXPECT_TRUE(result == iterator);
}

TEST(DRGIteratorAdditionAssignmentTest, NegativeOffsetMovesIteratorBackward) {
    DRL<int, int> list;
    list.insert(1, 10);
    list.insert(2, 20);
    list.insert(3, 30);
    list.insert(4, 40);

    auto iterator = list.begin();
    ++iterator;
    ++iterator;
    ++iterator;
    auto expected = list.begin();
    ++expected;

    auto result = iterator += -2;

    EXPECT_TRUE(iterator == expected);
    EXPECT_TRUE(result == expected);
}

TEST(DRGIteratorAdditionAssignmentTest, OffsetEqualToSizeReachesEnd) {
    DRL<int, int> list;
    list.insert(1, 10);
    list.insert(2, 20);
    list.insert(3, 30);

    auto iterator = list.begin();
    auto result = iterator + 3;

    EXPECT_TRUE(--iterator == list.end());
    EXPECT_TRUE(result == list.end());
}