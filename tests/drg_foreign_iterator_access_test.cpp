#include <gtest/gtest.h>

#include <stdexcept>

#include "../DRL.h"

TEST(DRGForeignIteratorAccessTest, GetKeyRejectsIteratorFromDifferentDrg) {
    DRL<int, int> drg;
    DRL<int, int> other;
    other.insert(42, 100);
    auto iterator = other.begin();

    EXPECT_THROW(drg.get_key(iterator), std::out_of_range);
}

TEST(DRGForeignIteratorAccessTest, GetInfoRejectsIteratorFromDifferentDrg) {
    DRL<int, int> drg;
    DRL<int, int> other;
    other.insert(42, 100);
    auto iterator = other.begin();

    EXPECT_THROW(drg.get_info(iterator), std::out_of_range);
}

TEST(DRGForeignIteratorAccessTest, SetKeyRejectsIteratorFromDifferentDrg) {
    DRL<int, int> drg;
    DRL<int, int> other;
    other.insert(42, 100);
    auto iterator = other.begin();

    EXPECT_THROW(drg.set_key(iterator, 84), std::out_of_range);
    EXPECT_TRUE(other.get_key(iterator) == 42);
}

TEST(DRGForeignIteratorAccessTest, SetInfoRejectsIteratorFromDifferentDrg) {
    DRL<int, int> drg;
    DRL<int, int> other;
    other.insert(42, 100);
    auto iterator = other.begin();

    EXPECT_THROW(drg.set_info(iterator, 200), std::out_of_range);
    EXPECT_TRUE(other.get_info(iterator) == 100);
}