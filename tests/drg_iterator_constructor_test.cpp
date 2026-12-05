#include <gtest/gtest.h>

#include "../DRG.h"

TEST(DRGIteratorConstructorTest, StoresContainerSentinelPointer) {
    DRG<int, int> container;

    auto end = container.end();

    EXPECT_TRUE(end == container.end());
}

TEST(DRGIteratorConstructorTest, StoresDistinctPointersForDifferentContainers) {
    DRG<int, int> first;
    DRG<int, int> second;

    auto firstEnd = first.end();
    auto secondEnd = second.end();

    EXPECT_FALSE(firstEnd == secondEnd);
}