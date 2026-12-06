#include <gtest/gtest.h>

#include "../DRG.h"

TEST(DRGRemoveForeignIteratorTest, RejectsIteratorFromDifferentListWithoutRemovingEitherElement) {
    DRG<int, int> list;
    DRG<int, int> otherList;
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