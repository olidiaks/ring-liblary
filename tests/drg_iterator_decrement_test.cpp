#include <gtest/gtest.h>

#include "../DRL.h"

TEST(DRGIteratorDecrementTest, DecrementingEndOfEmptyListRemainsEnd) {
    DRL<int, int> drg;
    auto iterator = drg.end();

    auto returned = --iterator;

    EXPECT_EQ(iterator, drg.end());
    EXPECT_EQ(returned, iterator);
}