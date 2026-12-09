#include <gtest/gtest.h>

#include "../DRL.h"

TEST(DRGIteratorPostfixDecrementTest, DecrementingEndOfEmptyListReturnsOriginalPosition) {
    DRL<int, int> drg;
    auto iterator = drg.end();
    auto original = iterator;

    auto returned = iterator--;

    EXPECT_TRUE(returned == original);
    EXPECT_TRUE(iterator == drg.end());
}
