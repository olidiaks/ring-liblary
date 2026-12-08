#include <gtest/gtest.h>

#include <stdexcept>

#include "../DRG.h"

TEST(DRGGetInfoTest, ThrowsForNullIterator) {
    DRG<int, int> drg;

    drg.insert(1, 1);

    auto iterator = drg.begin();

    drg.remove(iterator);

    try {
        auto tmp = drg.get_info(iterator);
        FAIL() << "Expected get_info to reject a null iterator";
    } catch (const std::out_of_range &error) {
        EXPECT_STREQ(error.what(), "DRG::get_info: cannot retrieve a info from a null iterator.");
    }
}

TEST(DRGGetInfoTest, ReportsEndIterator) {
    DRG<int, int> drg;
    auto iterator = drg.end();

    try {
        auto tmp = drg.get_info(iterator);
        FAIL() << "Expected get_info to reject the end iterator";
    } catch (const std::out_of_range &error) {
        EXPECT_STREQ(error.what(), "DRG::get_info: cannot retrieve a info from the end iterator.");
    }
}