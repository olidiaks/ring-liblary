#include <gtest/gtest.h>

#include <stdexcept>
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

TEST(ShuffleTest, FollowsWhiteboardExampleAndPreservesInfo) {
    DRG<char, int> first;
    for (int i = 0; i < 6; ++i) {
        first.insert(static_cast<char>('A' + i), i + 1);
    }

    DRG<char, int> second;
    for (int i = 1; i <= 6; ++i) {
        second.insert(static_cast<char>('0' + i), i);
    }

    const auto result = Shuffle(first, 1, 2, true, second, -2, 3, false, 5);

    const std::vector<std::pair<char, int>> expected{
        {'B', 2}, {'C', 3}, {'5', 5}, {'4', 4}, {'3', 3}
    };
    EXPECT_TRUE(entries(result) == expected);
}

TEST(ShuffleTest, WrapsAroundInBothDirectionsAndRepeatsBlocks) {
    DRG<char, int> first;
    first.insert('A', 1);
    first.insert('B', 2);
    first.insert('C', 3);

    DRG<char, int> second;
    second.insert('X', 4);
    second.insert('Y', 5);

    const auto result = Shuffle(first, 2, 1, true, second, -1, 1, false, 5);

    const std::vector<std::pair<char, int>> expected{
        {'C', 3}, {'Y', 5}, {'A', 1}, {'X', 4}, {'B', 2}
    };
    EXPECT_TRUE(entries(result) == expected);
}

TEST(ShuffleTest, ZeroLengthProducesAnEmptyList) {
    DRG<char, int> first;
    DRG<char, int> second;

    const auto result = Shuffle(first, 0, 1, true, second, 0, 1, false, 0);

    EXPECT_TRUE(entries(result).empty());
}

TEST(ShuffleTest, RejectsInvalidLengthStepAndStart) {
    DRG<char, int> first;
    first.insert('A', 1);
    DRG<char, int> second;
    second.insert('B', 2);

    EXPECT_THROW(Shuffle(first, 0, 1, true, second, 0, 1, false, -1), std::invalid_argument);
    EXPECT_THROW(Shuffle(first, 0, 0, true, second, 0, 1, false, 1), std::invalid_argument);
    EXPECT_THROW(Shuffle(first, 1, 1, true, second, 0, 1, false, 1), std::out_of_range);
}

TEST(ShuffleTest, RejectsNonzeroLengthWhenEitherInputIsEmpty) {
    DRG<char, int> empty;
    DRG<char, int> nonempty;
    nonempty.insert('A', 1);

    EXPECT_THROW(Shuffle(empty, 0, 1, true, nonempty, 0, 1, false, 1), std::out_of_range);
    EXPECT_THROW(Shuffle(nonempty, 0, 1, true, empty, 0, 1, false, 1), std::out_of_range);
}