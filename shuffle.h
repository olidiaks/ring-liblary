//
// Created by olidiaks on 5.12.2026.
//

#ifndef LAB2_SHUFFLE_H
#define LAB2_SHUFFLE_H

#include <iostream>

#include "DRL.h"


template<typename Key, typename Info>
DRL<Key, Info> Shuffle(const DRL<Key, Info> &first, int start1, int step1, bool direction1,
                       const DRL<Key, Info> &second, int start2, int step2, bool direction2,
                       int length) {
    DRL<Key, Info> result;
    auto first_iter = first.begin();
    auto second_iter = second.begin();
    first_iter += start1;
    second_iter += start2;

    auto advance_iterator = [](auto &iterator, bool forward) {
        if (forward) {
            ++iterator;
            if (iterator.is_end()) ++iterator;
        } else {
            --iterator;
            if (iterator.is_end()) --iterator;
        }
    };

    for (int i = 0, coin = 1; i < length; coin = !coin) {
        for (int j = 0; j < (coin ? step1 : step2) && i < length; ++i, ++j) {
            result.insert((coin
                               ? first.get_key(first_iter)
                               : second.get_key(second_iter)),
                          (coin
                               ? first.get_info(first_iter)
                               : second.get_info(second_iter)));
            coin ? advance_iterator(first_iter, direction1) : advance_iterator(second_iter, direction2);
        }
    }
    return result;
}


#endif //LAB2_SHUFFLE_H
