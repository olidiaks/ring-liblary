#include <gtest/gtest.h>

#include "../DRG.h"

TEST(DRGIteratorIsSentinelTest, EmptyListIteratorsPointToSentinel) {
    DRG<int, int> list;

    EXPECT_TRUE(list.end().is_sentinel());
    EXPECT_TRUE(list.begin().is_sentinel());
}

TEST(DRGIteratorIsSentinelTest, IteratorToElementDoesNotPointToSentinel) {
    DRG<int, int> list;
    list.insert(1, 10);

    EXPECT_FALSE(list.begin().is_sentinel());
    EXPECT_TRUE(list.end().is_sentinel());
}