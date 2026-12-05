#include <gtest/gtest.h>

#include <utility>

#include "../DRG.h"

TEST(DRGIteratorCopyOperationsTest, CopyConstructorCopiesIterator) {
    using Iterator = DRG<int, int>::Iterator;
    DRG<int, int> drg;
    Iterator source = drg.begin();
    Iterator copy(source);

    EXPECT_TRUE(copy == source);
}

TEST(DRGIteratorCopyOperationsTest, CopyAssignmentCopiesIterator) {
    using Iterator = DRG<int, int>::Iterator;
    DRG<int, int> drg;
    Iterator source = drg.begin();
    Iterator destination = drg.end();

    destination = source;

    EXPECT_TRUE(destination == source);
}

TEST(DRGIteratorCopyOperationsTest, MoveAssignmentCopiesIterator) {
    using Iterator = DRG<int, int>::Iterator;
    DRG<int, int> drg;
    Iterator source = drg.begin();
    Iterator destination = drg.end();

    destination = std::move(source);

    EXPECT_TRUE(destination == source);
}