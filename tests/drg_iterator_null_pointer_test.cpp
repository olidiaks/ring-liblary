#include <gtest/gtest.h>
#include <stdexcept>

#define private public
#include "../DRG.h"
#undef private

TEST(DRGIteratorNullPointerTest, PrefixIncrementThrowsForNullPointer) {
    DRG<int, int>::Iterator iterator;

    try {
        ++iterator;
        FAIL() << "Expected prefix increment to reject a null iterator";
    } catch (const std::out_of_range &error) {
        EXPECT_STREQ(error.what(), "DRG::Iterator::operator++: cannot increment a null iterator.");
    }
}

TEST(DRGIteratorNullPointerTest, PostfixIncrementThrowsForNullPointer) {
    DRG<int, int>::Iterator iterator;

    try {
        iterator++;
        FAIL() << "Expected postfix increment to reject a null iterator";
    } catch (const std::out_of_range &error) {
        EXPECT_STREQ(error.what(), "DRG::Iterator::operator++(int): cannot increment a null iterator.");
    }
}

TEST(DRGIteratorNullPointerTest, AdditionThrowsForNullPointer) {
    DRG<int, int>::Iterator iterator;

    try {
        static_cast<void>(iterator + 1);
        FAIL() << "Expected addition to reject a null iterator";
    } catch (const std::out_of_range &error) {
        EXPECT_STREQ(error.what(), "DRG::Iterator::operator+: cannot advance a null iterator.");
    }
}

TEST(DRGIteratorNullPointerTest, AdditionAssignmentThrowsForNullPointer) {
    DRG<int, int>::Iterator iterator;

    try {
        iterator += 1;
        FAIL() << "Expected addition assignment to reject a null iterator";
    } catch (const std::out_of_range &error) {
        EXPECT_STREQ(error.what(), "DRG::Iterator::operator+=: cannot advance a null iterator.");
    }
}

TEST(DRGIteratorNullPointerTest, PrefixDecrementThrowsForNullPointer) {
    DRG<int, int>::Iterator iterator;

    try {
        --iterator;
        FAIL() << "Expected prefix decrement to reject a null iterator";
    } catch (const std::out_of_range &error) {
        EXPECT_STREQ(error.what(), "DRG::Iterator::operator--: cannot decrement a null iterator.");
    }
}

TEST(DRGIteratorNullPointerTest, PostfixDecrementThrowsForNullPointer) {
    DRG<int, int>::Iterator iterator;

    try {
        iterator--;
        FAIL() << "Expected postfix decrement to reject a null iterator";
    } catch (const std::out_of_range &error) {
        EXPECT_STREQ(error.what(), "DRG::Iterator::operator--(int): cannot decrement a null iterator.");
    }
}