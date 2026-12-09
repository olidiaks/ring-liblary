#include <gtest/gtest.h>

#include <utility>

#include "../DRL.h"

TEST(DRGIteratorCopyOperationsTest, CopyConstructorCopiesIterator) {
    using Iterator = DRL<int, int>::Iterator;
    DRL<int, int> drg;
    Iterator source = drg.begin();
    Iterator copy(source);

    EXPECT_TRUE(copy == source);
}

TEST(DRGIteratorCopyOperationsTest, CopyAssignmentCopiesIterator) {
    using Iterator = DRL<int, int>::Iterator;
    DRL<int, int> drg;
    Iterator source = drg.begin();
    Iterator destination = drg.end();

    destination = source;

    EXPECT_TRUE(destination == source);
}

TEST(DRGIteratorCopyOperationsTest, MoveAssignmentCopiesIterator) {
    using Iterator = DRL<int, int>::Iterator;
    DRL<int, int> drg;
    Iterator source = drg.begin();
    Iterator destination = drg.end();

    destination = std::move(source);

    EXPECT_TRUE(destination == source);
}