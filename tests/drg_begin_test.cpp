#include <gtest/gtest.h>

#include "../DRL.h"

TEST(DRGBeginTest, ReturnsIteratorForEmptyContainer) {
    DRL<int, int> container;

    EXPECT_NO_THROW(container.begin());
}