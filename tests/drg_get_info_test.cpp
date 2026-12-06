#include <gtest/gtest.h>

#include <stdexcept>

#include "../DRG.h"

TEST(DRGGetInfoTest, ThrowsForNullIterator) {
    DRG<int, int> drg;
    DRG<int, int>::Iterator iterator;

    EXPECT_THROW(drg.get_info(iterator), std::out_of_range);
}

TEST(DRGGetInfoTest, ReportsEndIterator) {
    DRG<int, int> drg;
    auto iterator = drg.end();

    try {
        drg.get_info(iterator);
        FAIL() << "Expected get_info to reject the end iterator";
    } catch (const std::out_of_range &error) {
        EXPECT_STREQ(error.what(), "DRG::get_info: cannot retrieve a info from the end iterator.");
    }
}