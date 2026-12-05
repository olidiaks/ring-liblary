#include <gtest/gtest.h>

#include "../DRG.h"

TEST(DRGIteratorDecrementTest, DecrementingEndOfEmptyListRemainsEnd) {
    DRG<int, int> drg;
    auto iterator = drg.end();

    auto returned = --iterator;

    EXPECT_EQ(iterator, drg.end());
    EXPECT_EQ(returned, iterator);
}