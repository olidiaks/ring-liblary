//
// Created by olidiaks on 5.12.2026.
//

#ifndef LAB2_SHUFFLE_H
#define LAB2_SHUFFLE_H

#include <cstddef>
#include <stdexcept>

#include "DRG.h"

class shuffle {
private:
    template<typename Key, typename Info>
    static std::size_t size(const DRG<Key, Info> &list) {
        auto &mutableList = const_cast<DRG<Key, Info> &>(list);
        auto iterator = mutableList.begin();
        const auto end = mutableList.end();
        std::size_t result = 0;
        while (iterator != end) {
            ++iterator;
            ++result;
        }
        return result;
    }

    template<typename Key, typename Info>
    static std::size_t startIndex(int start, std::size_t listSize) {
        const long long index = start >= 0
                                    ? static_cast<long long>(start)
                                    : static_cast<long long>(listSize) + start;
        if (index < 0 || static_cast<unsigned long long>(index) >= listSize) {
            throw std::out_of_range("Shuffle: start index is outside the list.");
        }
        return static_cast<std::size_t>(index);
    }

    template<typename Key, typename Info>
    static void appendNext(const DRG<Key, Info> &source, std::size_t &index, bool direction,
                           DRG<Key, Info> &result) {
        auto &mutableSource = const_cast<DRG<Key, Info> &>(source);
        auto iterator = mutableSource.begin();
        for (std::size_t i = 0; i < index; ++i) {
            ++iterator;
        }
        result.insert(source.get_key(iterator), source.get_info(iterator));

        const std::size_t listSize = size(source);
        if (direction) {
            index = index + 1 == listSize ? 0 : index + 1;
        } else {
            index = index == 0 ? listSize - 1 : index - 1;
        }
    }

public:
    template<typename Key, typename Info>
    static DRG<Key, Info> Shuffle(const DRG<Key, Info> &first, int start1, int step1, bool direction1,
                                  const DRG<Key, Info> &second, int start2, int step2, bool direction2,
                                  int length) {
        if (length < 0) {
            throw std::invalid_argument("Shuffle: length cannot be negative.");
        }
        if (step1 <= 0 || step2 <= 0) {
            throw std::invalid_argument("Shuffle: steps must be positive.");
        }

        DRG<Key, Info> result;
        if (length == 0) {
            return result;
        }

        const std::size_t firstSize = size(first);
        const std::size_t secondSize = size(second);
        if (firstSize == 0 || secondSize == 0) {
            throw std::out_of_range("Shuffle: cannot select elements from an empty list.");
        }
        std::size_t firstIndex = startIndex<Key, Info>(start1, firstSize);
        std::size_t secondIndex = startIndex<Key, Info>(start2, secondSize);

        int remaining = length;
        while (remaining > 0) {
            const int firstCount = remaining < step1 ? remaining : step1;
            for (int i = 0; i < firstCount; ++i) {
                appendNext(first, firstIndex, direction1, result);
            }
            remaining -= firstCount;
            if (remaining == 0) {
                break;
            }

            const int secondCount = remaining < step2 ? remaining : step2;
            for (int i = 0; i < secondCount; ++i) {
                appendNext(second, secondIndex, direction2, result);
            }
            remaining -= secondCount;
        }
        return result;
    }
};

template<typename Key, typename Info>
DRG<Key, Info> Shuffle(const DRG<Key, Info> &first, int start1, int step1, bool direction1,
                       const DRG<Key, Info> &second, int start2, int step2, bool direction2,
                       int length) {
    return shuffle::Shuffle(first, start1, step1, direction1, second, start2, step2, direction2, length);
}


#endif //LAB2_SHUFFLE_H
