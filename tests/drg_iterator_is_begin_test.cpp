#include <gtest/gtest.h>

#define private public
#include "../DRG.h"
#undef private

TEST(DRGIteratorIsBeginTest, ReturnsFalseForDefaultIterator) {
    DRG<int, int>::Iterator iterator;

    EXPECT_FALSE(iterator.is_begin());
}

TEST(DRGIteratorIsBeginTest, ReturnsFalseWhenSentinelIsNull) {
    DRG<int, int> list;
    DRG<int, int>::Iterator iterator(&list.sentinel, nullptr);

    EXPECT_FALSE(iterator.is_begin());
}

TEST(DRGIteratorIsBeginTest, ReturnsTrueForBeginOfEmptyList) {
    DRG<int, int> list;
    DRG<int, int>::Iterator iterator(&list.sentinel, &list.sentinel);

    EXPECT_TRUE(iterator.is_begin());
}

TEST(DRGIteratorIsBeginTest, IdentifiesFirstElementOnly) {
    DRG<int, int> list;
    using Iterator = DRG<int, int>::Iterator;
    Iterator sentinel_iterator(&list.sentinel, &list.sentinel);
    ASSERT_TRUE(list.insert(sentinel_iterator, 1, 10));

    Iterator first_iterator(list.sentinel.next, &list.sentinel);
    ASSERT_TRUE(list.insert(first_iterator, 2, 20));

    Iterator first(list.sentinel.next, &list.sentinel);
    Iterator second(list.sentinel.next->next, &list.sentinel);
    Iterator end(&list.sentinel, &list.sentinel);

    EXPECT_TRUE(first.is_begin());
    EXPECT_FALSE(second.is_begin());
    EXPECT_FALSE(end.is_begin());
}