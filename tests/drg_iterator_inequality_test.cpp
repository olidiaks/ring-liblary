#include <gtest/gtest.h>

#include "../DRL.h"

TEST(DRGIteratorInequalityTest, EmptyContainerBeginAndEndAreNotUnequal) {
    DRL<int, int> container;
    auto begin = container.begin();
    auto end = container.end();

    EXPECT_FALSE(begin != end);
}

TEST(DRGIteratorInequalityTest, IteratorsFromDistinctContainersAreUnequal) {
    DRL<int, int> first_container;
    DRL<int, int> second_container;
    auto first = first_container.begin();
    auto second = second_container.begin();

    EXPECT_TRUE(first != second);
}