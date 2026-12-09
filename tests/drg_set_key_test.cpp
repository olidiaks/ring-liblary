#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "../DRL.h"

TEST(DRGSetKeyTest, UpdatesKeyForValidIterator) {
    DRL<int, std::string> drg;
    drg.insert(1, "info");
    auto iterator = drg.begin();

    drg.set_key(iterator, 2);

    EXPECT_TRUE(drg.get_key(iterator) == 2);
}

TEST(DRGSetKeyTest, ThrowsForNullIterator) {
    DRL<int, int> drg;

    drg.insert(1, 1);

    auto iterator = drg.begin();

    drg.remove(iterator);

    try {
        drg.set_key(iterator, 1);
        FAIL() << "Expected set_key to reject a null iterator";
    } catch (const std::out_of_range &error) {
        EXPECT_STREQ(error.what(), "DRG::get_info: cannot set a key into a null iterator.");
    }
}

TEST(DRGSetKeyTest, ThrowsForEndIterator) {
    DRL<int, int> drg;

    EXPECT_THROW(drg.set_key(drg.end(), 1), std::out_of_range);
}

TEST(DRGSetKeyTest, ThrowsForIteratorFromDifferentDrg) {
    DRL<int, int> drg;
    DRL<int, int> other;
    other.insert(42, 100);
    auto iterator = other.begin();

    EXPECT_THROW(drg.set_key(iterator, 1), std::out_of_range);
}