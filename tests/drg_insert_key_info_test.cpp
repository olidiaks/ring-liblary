#include <gtest/gtest.h>

#include "../DRG.h"

#include <string>

TEST(DRGInsertKeyInfoTest, InsertsSingleElementIntoEmptyList) {
    DRG<int, std::string> list;

    list.insert(1, "one");

    auto current = list.end();
    current++;
    EXPECT_FALSE(current == list.end());
    current++;
    EXPECT_TRUE(current == list.end());
}

TEST(DRGInsertKeyInfoTest, AppendsElementsInInsertionOrder) {
    DRG<int, std::string> list;
    list.insert(1, "one");
    auto first = list.end();
    first--;

    list.insert(2, "two");
    auto second = list.end();
    second--;

    list.insert(3, "three");
    auto third = list.end();
    third--;

    auto current = list.end();
    current++;
    EXPECT_TRUE(current == first);
    current++;
    EXPECT_TRUE(current == second);
    current++;
    EXPECT_TRUE(current == third);
    current++;
    EXPECT_TRUE(current == list.end());
}
