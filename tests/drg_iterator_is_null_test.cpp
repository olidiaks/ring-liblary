#include <gtest/gtest.h>

#define private public
#include "../DRG.h"
#undef private

TEST(DRGIteratorIsNullTest, ReturnsTrueForNullIterator) {
    DRG<int, int>::Iterator iterator;

    EXPECT_TRUE(iterator.is_null());
}

TEST(DRGIteratorIsNullTest, ReturnsFalseForContainerIterator) {
    DRG<int, int> container;
    DRG<int, int>::Iterator iterator = container.end();

    EXPECT_FALSE(iterator.is_null());
}