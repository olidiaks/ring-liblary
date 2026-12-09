#include <gtest/gtest.h>

#include "../DRL.h"

TEST(DRGEndTest, ReturnsIteratorForEmptyContainer) {
    DRL<int, int> container;

    EXPECT_NO_THROW(container.end());
}