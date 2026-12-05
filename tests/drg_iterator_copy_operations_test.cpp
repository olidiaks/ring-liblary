#include <gtest/gtest.h>

#include <type_traits>

#include "../DRG.h"

TEST(DRGIteratorCopyOperationsTest, CopiesIteratorFromMutableLvalue) {
    using Iterator = DRG<int, int>::Iterator;
    DRG<int, int> drg;
    Iterator source = drg.begin();

    EXPECT_NO_THROW({
        Iterator copy(source);
        (void)copy;
    });
}

TEST(DRGIteratorCopyOperationsTest, IsCopyConstructibleFromConstIterator) {
    using Iterator = DRG<int, int>::Iterator;

    EXPECT_TRUE((std::is_copy_constructible_v<Iterator>));
}

TEST(DRGIteratorCopyOperationsTest, SupportsCopyAssignment) {
    using Iterator = DRG<int, int>::Iterator;

    EXPECT_TRUE((std::is_copy_assignable_v<Iterator>));
}

TEST(DRGIteratorCopyOperationsTest, SupportsMoveAssignment) {
    using Iterator = DRG<int, int>::Iterator;

    EXPECT_TRUE((std::is_move_assignable_v<Iterator>));
}