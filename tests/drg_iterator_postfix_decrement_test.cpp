#include <gtest/gtest.h>

#include "../DRG.h"

TEST(DRGIteratorPostfixDecrementTest, DecrementingEndOfEmptyListReturnsOriginalPosition) {
    DRG<int, int> drg;
    auto iterator = drg.end();
    auto original = iterator;

    auto returned = iterator--;

    EXPECT_EQ(returned, original);
    EXPECT_EQ(iterator, drg.end());
}