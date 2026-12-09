#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "../DRL.h"

TEST(DRGSetInfoTest, UpdatesInfoForValidIterator) {
    DRL<int, std::string> drg;
    drg.insert(1, "initial");
    auto iterator = drg.begin();

    drg.set_info(iterator, "updated");

    EXPECT_TRUE(drg.get_info(iterator) == "updated");
}

TEST(DRGSetInfoTest, ThrowsForNullIterator) {
    DRL<int, int> drg;

    drg.insert(1, 1);

    auto iterator = drg.begin();

    drg.remove(iterator);

    try {
        drg.set_info(iterator, 1);
        FAIL() << "Expected set_info to reject a null iterator";
    } catch (const std::out_of_range &error) {
        EXPECT_STREQ(error.what(), "DRG::get_info: cannot set a info into a null iterator.");
    }
}

TEST(DRGSetInfoTest, ThrowsForEndIterator) {
    DRL<int, int> drg;
    auto iterator = drg.end();

    try {
        drg.set_info(iterator, 1);
        FAIL() << "Expected set_info to reject the end iterator";
    } catch (const std::out_of_range &error) {
        EXPECT_STREQ(error.what(), "DRG::get_info: cannot set a info into the end iterator.");
    }
}

TEST(DRGSetInfoTest, ThrowsForIteratorFromDifferentDrg) {
    DRL<int, int> drg;
    DRL<int, int> other;
    auto iterator = other.end();

    try {
        drg.set_info(iterator, 1);
        FAIL() << "Expected set_info to reject an iterator from a different DRG";
    } catch (const std::out_of_range &error) {
        EXPECT_STREQ(error.what(), "DRG::get_info: cannot set a info into different DRG");
    }
}