#include <gtest/gtest.h>

#include "../DRL.h"

#include <string>

TEST(DRGInsertTest, InsertsIntoEmptyList) {
    DRL<int, std::string> list;
    auto end = list.end();

    list.insert(end, 1, "one");

    auto current = list.end();
    current++;
    EXPECT_FALSE(current == list.end());
    current++;
    EXPECT_TRUE(current == list.end());
}

TEST(DRGInsertTest, InsertsAfterGivenIterator) {
    DRL<int, std::string> list;
    auto position = list.end();

    list.insert(position, 1, "one");
    position++;
    list.insert(position, 2, "two");

    auto current = list.end();
    current++;
    EXPECT_FALSE(current == list.end());
    current++;
    EXPECT_FALSE(current == list.end());
    current++;
    EXPECT_TRUE(current == list.end());
}
