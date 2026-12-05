#include <gtest/gtest.h>

#include <type_traits>

#include "../DRG.h"

TEST(DRGIteratorCopyConstructorTest, IsConstructibleFromConstIterator) {
    using Iterator = DRG<int, int>::Iterator;

    EXPECT_TRUE((std::is_constructible_v<Iterator, const Iterator&>));
}

TEST(DRGIteratorCopyConstructorTest, CopiesIteratorWithNullPointer) {
    using Iterator = DRG<int, int>::Iterator;
    Iterator source(nullptr);

    EXPECT_NO_THROW({
        Iterator copy(source);
        (void)copy;
    });
}

TEST(DRGIteratorCopyConstructorTest, CopiesIteratorWithNonNullPointer) {
    using Iterator = DRG<int, int>::Iterator;
    int value = 42;
    Iterator source(&value);

    EXPECT_NO_THROW({
        Iterator copy(source);
        (void)copy;
    });
}