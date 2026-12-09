#include <gtest/gtest.h>

#include <cstddef>
#include <memory>
#include <string>
#include <type_traits>
#include <vector>

#include "../DRL.h"

namespace {

struct NonDefaultConstructible {
    int value;
    NonDefaultConstructible() = delete;
    explicit NonDefaultConstructible(int v) : value(v) {}
};

struct CustomStruct {
    int id = 42;
    std::string label = "default";
};

TEST(DRGConstructorTest, TypeTraitsDefaultConstructible) {
    EXPECT_TRUE((std::is_default_constructible_v<DRL<int, int>>));
    EXPECT_TRUE((std::is_default_constructible_v<DRL<std::string, CustomStruct>>));
    EXPECT_TRUE((std::is_default_constructible_v<DRL<NonDefaultConstructible, NonDefaultConstructible>>));
}

TEST(DRGConstructorTest, ConstructsWithPrimitiveTypes) {
    auto construct = []() {
        DRL<int, int> int_drg;
        DRL<double, char> mixed_drg;
        (void)int_drg;
        (void)mixed_drg;
    };
    EXPECT_NO_THROW(construct());
}

TEST(DRGConstructorTest, ConstructsWithStandardLibraryTypes) {
    auto construct = []() {
        DRL<std::string, std::vector<int>> str_vec_drg;
        DRL<std::string, CustomStruct> custom_drg;
        (void)str_vec_drg;
        (void)custom_drg;
    };
    EXPECT_NO_THROW(construct());
}

TEST(DRGConstructorTest, ConstructsWithPointerTypes) {
    auto construct = []() {
        DRL<int*, const double*> ptr_drg;
        DRL<void*, const void*> void_ptr_drg;
        (void)ptr_drg;
        (void)void_ptr_drg;
    };
    EXPECT_NO_THROW(construct());
}

TEST(DRGConstructorTest, ConstructsWithNonDefaultConstructibleKeyAndInfo) {
    auto construct = []() {
        DRL<NonDefaultConstructible, NonDefaultConstructible> drg;
        (void)drg;
    };
    EXPECT_NO_THROW(construct());
}

TEST(DRGConstructorTest, ConstructsWithMoveOnlyTypes) {
    auto construct = []() {
        DRL<std::unique_ptr<int>, std::unique_ptr<std::string>> move_only_drg;
        (void)move_only_drg;
    };
    EXPECT_NO_THROW(construct());
}

TEST(DRGConstructorTest, ConstructsMultipleInstancesAndHeapAllocation) {
    DRL<int, int> first;
    DRL<int, int> second;
    EXPECT_NE(&first, &second);

    auto heap_drg = std::make_unique<DRL<int, std::string>>();
    EXPECT_NE(heap_drg.get(), nullptr);

    std::vector<DRL<int, int>> container(5);
    EXPECT_EQ(container.size(), std::size_t{5});
}

}  // namespace
