#include <gtest/gtest.h>

#include "../DRL.h"

TEST(DRGRemoveTest, ReturnsFalseForEndIteratorOnEmptyList) {
    DRL<int, int> list;
    auto end = list.end();

    EXPECT_FALSE(list.remove(end));
    EXPECT_TRUE(list.begin() == end);
}

TEST(DRGRemoveTest, RemovesOnlyElement) {
    DRL<int, int> list;
    list.insert(1, 10);
    auto element = list.begin();

    EXPECT_TRUE(list.remove(element));
    EXPECT_TRUE(list.begin() == list.end());
}

TEST(DRGRemoveTest, RemovesMiddleElementAndLinksNeighbors) {
    DRL<int, int> list;
    list.insert(1, 10);
    list.insert(2, 20);
    list.insert(3, 30);

    auto first = list.begin();
    auto middle = first;
    ++middle;
    auto last = middle;
    ++last;

    EXPECT_TRUE(list.remove(middle));

    ++first;
    EXPECT_TRUE(first == last);
    ++last;
    EXPECT_TRUE(last == list.end());
}

TEST(DRGRemoveTest, RemovesFirstAndLastElements) {
    DRL<int, int> list;
    list.insert(1, 10);
    list.insert(2, 20);
    list.insert(3, 30);

    auto first = list.begin();
    auto middle = first;
    ++middle;
    auto last = list.end();
    --last;

    EXPECT_TRUE(list.remove(first));
    EXPECT_TRUE(list.begin() == middle);
    EXPECT_TRUE(list.remove(last));
    auto afterMiddle = middle;
    ++afterMiddle;
    EXPECT_TRUE(afterMiddle == list.end());
}