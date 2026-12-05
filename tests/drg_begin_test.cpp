#include <gtest/gtest.h>

#include "../DRG.h"

TEST(DRGBeginTest, ReturnsIteratorForEmptyContainer) {
    DRG<int, int> container;

    EXPECT_NO_THROW(container.begin());
}