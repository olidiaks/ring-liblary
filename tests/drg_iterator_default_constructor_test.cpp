#include <gtest/gtest.h>

#define private public
#include "../DRL.h"
#undef private

TEST(DRGIteratorDefaultConstructorTest, InitializesPointerToNull) {
    DRL<int, int>::Iterator iterator;

    EXPECT_TRUE(iterator.is_null());
}
