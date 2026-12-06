#include <gtest/gtest.h>

#include "../DRG.h"

TEST(DRGRemoveNoArgsTest, ReturnsFalseForEmptyList) {
    DRG<int, int> list;

    EXPECT_FALSE(list.remove());
    EXPECT_TRUE(list.begin() == list.end());
}

TEST(DRGRemoveNoArgsTest, RemovesOnlyElement) {
    DRG<int, int> list;
    list.insert(1, 10);

    EXPECT_TRUE(list.remove());
    EXPECT_TRUE(list.begin() == list.end());
}

TEST(DRGRemoveNoArgsTest, RemovesLastElement) {
    DRG<int, int> list;
    list.insert(1, 10);
    list.insert(2, 20);
    list.insert(3, 30);

    auto first = list.begin();
    auto middle = first;
    ++middle;

    EXPECT_TRUE(list.remove());
    EXPECT_TRUE(list.begin() == first);

    auto afterMiddle = middle;
    ++afterMiddle;
    EXPECT_TRUE(afterMiddle == list.end());
}