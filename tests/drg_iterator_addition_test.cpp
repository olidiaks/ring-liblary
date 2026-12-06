#include <gtest/gtest.h>

#include "../DRG.h"

TEST(DRGIteratorAdditionTest, ZeroOffsetReturnsSamePosition) {
    DRG<int, int> list;
    list.insert(1, 10);

    auto start = list.begin();
    auto result = start + 0;

    EXPECT_TRUE(result == start);
}

TEST(DRGIteratorAdditionTest, AdvancesByMultipleNodesWithoutChangingOriginal) {
    DRG<int, int> list;
    list.insert(1, 10);
    list.insert(2, 20);
    list.insert(3, 30);

    auto start = list.begin();
    auto expected = list.begin();
    ++expected;
    ++expected;

    auto result = start + 2;

    EXPECT_TRUE(result == expected);
    EXPECT_TRUE(start == list.begin());
}

TEST(DRGIteratorAdditionTest, AdvancingByListSizeReturnsEnd) {
    DRG<int, int> list;
    list.insert(1, 10);
    list.insert(2, 20);
    list.insert(3, 30);

    auto start = list.begin();

    EXPECT_TRUE(start + 3 == list.end());
}