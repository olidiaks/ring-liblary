#include <gtest/gtest.h>

#include "../DRG.h"

TEST(DRGIteratorIncrementTest, PrefixIncrementOnEmptyListStaysAtEnd) {
    DRG<int, int> list;
    auto iterator = list.begin();
    const auto end = list.end();

    auto incremented = ++iterator;

    EXPECT_TRUE(iterator == end);
    EXPECT_TRUE(incremented == end);
}

TEST(DRGIteratorIncrementTest, RepeatedPrefixIncrementOnEmptyListStaysAtEnd) {
    DRG<int, int> list;
    auto iterator = list.end();
    const auto end = list.end();

    ++iterator;
    ++iterator;

    EXPECT_TRUE(iterator == end);
}