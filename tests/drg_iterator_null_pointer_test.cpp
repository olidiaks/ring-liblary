#include <cstddef>
#include <gtest/gtest.h>

#define private public
#include "../DRG.h"
#undef private

TEST(DRGIteratorNullPointerTest, PrefixIncrementThrowsForNullPointer) {
    DRG<int, int>::Iterator iterator(&sentinel);

    EXPECT_THROW(++iterator, std::nullptr_t);
}

TEST(DRGIteratorNullPointerTest, PostfixIncrementThrowsForNullPointer) {
    DRG<int, int>::Iterator iterator(&sentinel);

    EXPECT_THROW(iterator++, std::nullptr_t);
}

TEST(DRGIteratorNullPointerTest, AdditionThrowsForNullPointer) {
    DRG<int, int>::Iterator iterator(&sentinel);

    EXPECT_THROW(iterator + 1, std::nullptr_t);
}

TEST(DRGIteratorNullPointerTest, AdditionAssignmentThrowsForNullPointer) {
    DRG<int, int>::Iterator iterator(&sentinel);

    EXPECT_THROW(iterator += 1, std::nullptr_t);
}

TEST(DRGIteratorNullPointerTest, PrefixDecrementThrowsForNullPointer) {
    DRG<int, int>::Iterator iterator(&sentinel);

    EXPECT_THROW(--iterator, std::nullptr_t);
}

TEST(DRGIteratorNullPointerTest, PostfixDecrementThrowsForNullPointer) {
    DRG<int, int>::Iterator iterator(&sentinel);

    EXPECT_THROW(iterator--, std::nullptr_t);
}