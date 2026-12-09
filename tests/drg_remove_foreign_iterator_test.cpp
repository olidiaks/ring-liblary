#include <gtest/gtest.h>

#include "../DRL.h"

TEST(DRGRemoveForeignIteratorTest, RejectsIteratorFromDifferentListWithoutRemovingEitherElement) {
    DRL<int, int> list;
    DRL<int, int> otherList;
    list.insert(1, 10);
    otherList.insert(2, 20);
    auto foreignIterator = otherList.end();
    --foreignIterator;

    EXPECT_FALSE(list.remove(foreignIterator));
    EXPECT_TRUE(list.remove());
    EXPECT_TRUE(otherList.remove());
    EXPECT_FALSE(list.remove());
    EXPECT_FALSE(otherList.remove());
}