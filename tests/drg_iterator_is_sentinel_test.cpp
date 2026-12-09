#include <gtest/gtest.h>

#include "../DRL.h"

TEST(DRGIteratorIsSentinelTest, EmptyListIteratorsPointToSentinel) {
    DRL<int, int> list;

    EXPECT_TRUE(list.end().is_end());
    EXPECT_TRUE(list.begin().is_end());
}

TEST(DRGIteratorIsSentinelTest, IteratorToElementDoesNotPointToSentinel) {
    DRL<int, int> list;
    list.insert(1, 10);

    EXPECT_FALSE(list.begin().is_end());
    EXPECT_TRUE(list.end().is_end());
}