#include <gtest/gtest.h>

#include "../DRL.h"

TEST(DRGIteratorIncrementTest, PrefixIncrementOnEmptyListStaysAtEnd) {
    DRL<int, int> list;
    auto iterator = list.begin();
    const auto end = list.end();

    auto incremented = ++iterator;

    EXPECT_TRUE(iterator == end);
    EXPECT_TRUE(incremented == end);
}

TEST(DRGIteratorIncrementTest, RepeatedPrefixIncrementOnEmptyListStaysAtEnd) {
    DRL<int, int> list;
    auto iterator = list.end();
    const auto end = list.end();

    ++iterator;
    ++iterator;

    EXPECT_TRUE(iterator == end);
}