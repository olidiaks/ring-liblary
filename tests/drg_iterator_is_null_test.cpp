#include <gtest/gtest.h>

#define private public
#include "../DRL.h"
#undef private

TEST(DRGIteratorIsNullTest, ReturnsTrueForNullIterator) {
    DRL<int, int>::Iterator iterator;

    EXPECT_TRUE(iterator.is_null());
}

TEST(DRGIteratorIsNullTest, ReturnsFalseForContainerIterator) {
    DRL<int, int> container;
    DRL<int, int>::Iterator iterator = container.end();

    EXPECT_FALSE(iterator.is_null());
}