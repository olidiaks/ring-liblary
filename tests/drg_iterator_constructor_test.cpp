#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "../DRG.h"

namespace {

struct NonDefaultConstructible {
    int value;
    NonDefaultConstructible() = delete;
    explicit NonDefaultConstructible(int v) : value(v) {}
};

bool accepts_iterator(DRG<int, int>::Iterator) {
    return true;
}

TEST(DRGIteratorConstructorTest, TypeTraits) {
    using Iter = DRG<int, int>::Iterator;

    EXPECT_TRUE((std::is_constructible_v<Iter, void*>));
    EXPECT_TRUE((std::is_constructible_v<Iter, std::nullptr_t>));
    EXPECT_TRUE((std::is_constructible_v<Iter, int*>));
    EXPECT_TRUE((std::is_convertible_v<void*, Iter>));

    EXPECT_FALSE((std::is_default_constructible_v<Iter>));
    EXPECT_FALSE((std::is_constructible_v<Iter, const void*>));
    EXPECT_FALSE((std::is_constructible_v<Iter, int>));

    EXPECT_TRUE((std::is_copy_constructible_v<Iter>));
    EXPECT_TRUE((std::is_move_constructible_v<Iter>));
    EXPECT_TRUE((std::is_copy_assignable_v<Iter>));
    EXPECT_TRUE((std::is_move_assignable_v<Iter>));
}

TEST(DRGIteratorConstructorTest, ConstructsWithNullptr) {
    auto construct = []() {
        DRG<int, int>::Iterator from_nullptr(nullptr);
        DRG<int, int>::Iterator from_null_void(static_cast<void*>(nullptr));
        DRG<int, int>::Iterator implicit_null = nullptr;
        (void)from_nullptr;
        (void)from_null_void;
        (void)implicit_null;
    };
    EXPECT_NO_THROW(construct());
}

TEST(DRGIteratorConstructorTest, ConstructsWithVoidAndTypedPointers) {
    int value = 42;
    void* raw_ptr = &value;
    int* typed_ptr = &value;
    std::string text = "hello";

    auto construct = [&]() {
        DRG<int, int>::Iterator from_void(raw_ptr);
        DRG<int, int>::Iterator from_typed(typed_ptr);
        DRG<std::string, int>::Iterator from_obj(&text);
        (void)from_void;
        (void)from_typed;
        (void)from_obj;
    };
    EXPECT_NO_THROW(construct());
}

TEST(DRGIteratorConstructorTest, SupportsImplicitConversionFromPointer) {
    int value = 7;
    void* raw_ptr = &value;

    EXPECT_TRUE(accepts_iterator(raw_ptr));
    EXPECT_TRUE(accepts_iterator(&value));
    EXPECT_TRUE(accepts_iterator(nullptr));
}

TEST(DRGIteratorConstructorTest, ConstructsAcrossTemplateInstantiations) {
    auto construct = []() {
        DRG<NonDefaultConstructible, NonDefaultConstructible>::Iterator ndc_it(nullptr);
        DRG<std::unique_ptr<int>, std::vector<std::string>>::Iterator move_only_it(nullptr);
        DRG<const int*, void*>::Iterator ptr_key_it(nullptr);
        (void)ndc_it;
        (void)move_only_it;
        (void)ptr_key_it;
    };
    EXPECT_NO_THROW(construct());
}

TEST(DRGIteratorConstructorTest, ConstructsWithBoundaryPointerAddresses) {
    void* min_nonzero = reinterpret_cast<void*>(std::uintptr_t{1});
    void* max_addr = reinterpret_cast<void*>(~std::uintptr_t{0});

    DRG<int, int>::Iterator it_min(min_nonzero);
    DRG<int, int>::Iterator it_max(max_addr);
    EXPECT_NE(&it_min, &it_max);
}

TEST(DRGIteratorConstructorTest, MultipleInstancesCopyMoveAndContainers) {
    int first_val = 1;
    int second_val = 2;

    DRG<int, int>::Iterator it1(&first_val);
    DRG<int, int>::Iterator it2(&second_val);
    EXPECT_NE(&it1, &it2);

    DRG<int, int>::Iterator copied(it1);
    DRG<int, int>::Iterator moved(std::move(it2));
    EXPECT_NE(&copied, &it1);
    (void)moved;

    auto heap_it = std::make_unique<DRG<int, int>::Iterator>(&first_val);
    EXPECT_NE(heap_it.get(), nullptr);

    std::vector<DRG<int, int>::Iterator> iters;
    iters.emplace_back(nullptr);
    iters.emplace_back(&first_val);
    EXPECT_EQ(iters.size(), std::size_t{2});
}

}  // namespace
