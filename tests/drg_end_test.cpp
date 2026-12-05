#include <gtest/gtest.h>

#include "../DRG.h"

TEST(DRGEndTest, ReturnsIteratorForEmptyContainer) {
    DRG<int, int> container;

    EXPECT_NO_THROW({
        DRG<int, int>::Iterator end = container.end();
        (void)end;
    });
}