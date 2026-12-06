#include <gtest/gtest.h>

#include "../DRG.h"

TEST(DRGIteratorSubtractionTest, SubtractsPositiveOffset) {
    DRG<int, int> drg;
    drg.insert(1, 10);
    drg.insert(2, 20);
    drg.insert(3, 30);

    auto start = drg.begin() + 2;
    auto result = start - 1;

    EXPECT_TRUE(result == drg.begin() + 1);
    EXPECT_TRUE(start == drg.begin() + 2);
}

TEST(DRGIteratorSubtractionTest, SubtractsZeroOffset) {
    DRG<int, int> drg;
    drg.insert(1, 10);

    auto start = drg.begin();
    auto result = start - 0;

    EXPECT_TRUE(result == start);
}

TEST(DRGIteratorSubtractionTest, NegativeOffsetAdvancesIterator) {
    DRG<int, int> drg;
    drg.insert(1, 10);
    drg.insert(2, 20);
    drg.insert(3, 30);
    drg.insert(4, 40);

    auto start = drg.begin() + 1;
    auto result = start - (-2);

    EXPECT_TRUE(result == drg.begin() + 3);
    EXPECT_TRUE(start == drg.begin() + 1);
}