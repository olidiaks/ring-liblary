#include <gtest/gtest.h>

#include <utility>
#include <vector>

#include "../shuffle.h"

namespace {
template<typename Key, typename Info>
std::vector<std::pair<Key, Info>> entries(const DRG<Key, Info> &list) {
    auto &mutableList = const_cast<DRG<Key, Info> &>(list);
    auto iterator = mutableList.begin();
    const auto end = mutableList.end();
    std::vector<std::pair<Key, Info>> result;
    while (iterator != end) {
        result.emplace_back(list.get_key(iterator), list.get_info(iterator));
        ++iterator;
    }
    return result;
}
}

TEST(ShuffleTest, AlternatesForwardChunksAndPreservesInfo) {
    DRG<char, int> first;
    for (int i = 0; i < 6; ++i) {
        first.insert(static_cast<char>('A' + i), i + 1);
    }

    DRG<char, int> second;
    for (int i = 1; i <= 6; ++i) {
        second.insert(static_cast<char>('0' + i), i);
    }

    const auto result = Shuffle(first, 1, 2, true, second, 1, 2, true, 5);

    const std::vector<std::pair<char, int>> expected{
        {'B', 2}, {'C', 3}, {'2', 2}, {'3', 3}, {'D', 4}
    };
    EXPECT_TRUE(entries(result) == expected);
}

TEST(ShuffleTest, WrapsForwardAtTheEndOfEachInput) {
    DRG<char, int> first;
    first.insert('A', 1);
    first.insert('B', 2);
    first.insert('C', 3);
    first.insert('D', 6);
    first.insert('E', 7);
    first.insert('F', 8);

    DRG<char, int> second;
    second.insert('X', 4);
    second.insert('Y', 5);
    second.insert('Z', 9);

    const auto result = Shuffle(first, 2, 1, true, second, 2, 1, true, 4);

    const std::vector<std::pair<char, int>> expected{
        {'C', 3}, {'Z', 9}, {'D', 6}, {'X', 4}
    };
    EXPECT_TRUE(entries(result) == expected);
}

TEST(ShuffleTest, TraversesBackwardWhenDirectionIsFalse) {
    DRG<char, int> first;
    first.insert('A', 1);
    first.insert('B', 2);
    first.insert('C', 3);
    first.insert('D', 4);
    first.insert('E', 5);
    first.insert('F', 6);

    DRG<char, int> second;
    second.insert('U', 7);
    second.insert('V', 8);
    second.insert('W', 9);
    second.insert('X', 10);
    second.insert('Y', 11);
    second.insert('Z', 12);

    const auto result = Shuffle(first, 2, 1, false, second, 4, 1, false, 4);

    const std::vector<std::pair<char, int>> expected{
        {'C', 3}, {'Y', 11}, {'B', 2}, {'X', 10}
    };
    EXPECT_TRUE(entries(result) == expected);
}

TEST(ShuffleTest, ZeroLengthProducesAnEmptyList) {
    DRG<char, int> first;
    DRG<char, int> second;

    const auto result = Shuffle(first, 0, 1, true, second, 0, 1, false, 0);

    EXPECT_TRUE(entries(result).empty());
}
