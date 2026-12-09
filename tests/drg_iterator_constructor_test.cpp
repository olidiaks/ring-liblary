#include <gtest/gtest.h>

#include "../DRL.h"

TEST(DRGIteratorConstructorTest, StoresContainerSentinelPointer) {
    DRL<int, int> container;

    auto end = container.end();

    EXPECT_TRUE(end == container.end());
}

TEST(DRGIteratorConstructorTest, StoresDistinctPointersForDifferentContainers) {
    DRL<int, int> first;
    DRL<int, int> second;

    auto firstEnd = first.end();
    auto secondEnd = second.end();

    EXPECT_FALSE(firstEnd == secondEnd);
}