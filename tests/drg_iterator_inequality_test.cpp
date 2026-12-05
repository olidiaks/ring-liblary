#include <gtest/gtest.h>

#include "../DRG.h"

TEST(DRGIteratorInequalityTest, EmptyContainerBeginAndEndAreNotUnequal) {
    DRG<int, int> container;
    auto begin = container.begin();
    auto end = container.end();

    EXPECT_FALSE(begin != end);
}

TEST(DRGIteratorInequalityTest, IteratorsFromDistinctContainersAreUnequal) {
    DRG<int, int> first_container;
    DRG<int, int> second_container;
    auto first = first_container.begin();
    auto second = second_container.begin();

    EXPECT_TRUE(first != second);
}