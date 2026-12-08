#include <gtest/gtest.h>

#include <stdexcept>

#include "../DRG.h"

TEST(DRGGetKeyTest, ReturnsKeyForValidIterator) {
    DRG<int, int> list;
    list.insert(42, 100);
    auto it = list.end();
    --it;

    EXPECT_TRUE(list.get_key(it) == 42);
}

TEST(DRGGetKeyTest, ReturnsMutableReferenceToKey) {
    DRG<int, int> list;
    list.insert(42, 100);
    auto it = list.end();
    --it;

    int &key = list.get_key(it);
    key = 84;

    EXPECT_TRUE(list.get_key(it) == 84);
}

TEST(DRGGetKeyTest, ThrowsForNullIterator) {
    DRG<int, int> drg;

    drg.insert(1, 1);

    auto iterator = drg.begin();

    drg.remove(iterator);

    try {
        auto tmp = drg.get_key(iterator);
        FAIL() << "Expected get_key to reject a null iterator";
    } catch (const std::out_of_range &error) {
        EXPECT_STREQ(error.what(), "DRG::get_key: cannot retrieve a key from a null iterator.");
    }
}

TEST(DRGGetKeyTest, ThrowsForEndIterator) {
    DRG<int, int> list;

    EXPECT_THROW(list.get_key(list.end()), std::out_of_range);
}

TEST(DRGGetKeyTest, ThrowsForIteratorFromAnotherList) {
    DRG<int, int> list;
    DRG<int, int> otherList;
    otherList.insert(42, 100);
    auto foreignIt = otherList.end();
    --foreignIt;

    EXPECT_THROW(list.get_key(foreignIt), std::out_of_range);
}