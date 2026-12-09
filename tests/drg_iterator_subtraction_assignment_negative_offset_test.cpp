#include <gtest/gtest.h>

#include "../DRL.h"

TEST(DRGIteratorSubtractionAssignmentNegativeOffsetTest, NegativeOffsetMovesIteratorForward) {
    DRL<int, int> list;
    list.insert(1, 10);
    list.insert(2, 20);
    list.insert(3, 30);
    list.insert(4, 40);

    auto iterator = list.begin();
    ++iterator;
    auto expected = iterator;
    ++expected;
    ++expected;

    auto result = iterator -= -2;

    EXPECT_TRUE(iterator == expected);
    EXPECT_TRUE(result == expected);
}