#include <gtest/gtest.h>

#include "../DRL.h"

TEST(DRGIteratorEqualityTest, IteratorsAtSamePositionCompareEqual) {
    DRL<int, int> drg;
    auto iterator = drg.begin();
    auto copy = iterator;

    EXPECT_TRUE(iterator == copy);
}

TEST(DRGIteratorEqualityTest, IteratorsFromDifferentContainersCompareUnequal) {
    DRL<int, int> first;
    DRL<int, int> second;
    auto firstIterator = first.begin();
    auto secondIterator = second.begin();

    EXPECT_FALSE(firstIterator == secondIterator);
}