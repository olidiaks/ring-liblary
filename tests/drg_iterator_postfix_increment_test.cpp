#include <gtest/gtest.h>

#include "../DRL.h"

TEST(DRGIteratorPostfixIncrementTest, EmptyListIteratorRemainsAtEnd) {
    DRL<int, int> list;
    auto iterator = list.begin();
    const auto end = list.end();

    const auto previous = iterator++;

    EXPECT_EQ(previous, end);
    EXPECT_EQ(iterator, end);
}