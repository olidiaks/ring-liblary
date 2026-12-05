#include <gtest/gtest.h>

#include "../DRG.h"

TEST(DRGIteratorPostfixIncrementTest, EmptyListIteratorRemainsAtEnd) {
    DRG<int, int> list;
    auto iterator = list.begin();
    const auto end = list.end();

    const auto previous = iterator++;

    EXPECT_EQ(previous, end);
    EXPECT_EQ(iterator, end);
}