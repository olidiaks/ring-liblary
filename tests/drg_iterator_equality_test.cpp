#include <gtest/gtest.h>

#include "../DRG.h"

TEST(DRGIteratorEqualityTest, IteratorsAtSamePositionCompareEqual) {
    DRG<int, int> drg;
    auto iterator = drg.begin();
    auto copy = iterator;

    EXPECT_TRUE(iterator == copy);
}

TEST(DRGIteratorEqualityTest, IteratorsFromDifferentContainersCompareUnequal) {
    DRG<int, int> first;
    DRG<int, int> second;
    auto firstIterator = first.begin();
    auto secondIterator = second.begin();

    EXPECT_FALSE(firstIterator == secondIterator);
}