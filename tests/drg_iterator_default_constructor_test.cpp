#include <gtest/gtest.h>

#define private public
#include "../DRG.h"
#undef private

TEST(DRGIteratorDefaultConstructorTest, InitializesPointerToNull) {
    DRG<int, int>::Iterator iterator(&sentinel);

    EXPECT_EQ(nullptr, iterator.pointer);
}