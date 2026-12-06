//
// Created by olidiaks on 5.12.2026.
//

#ifndef LAB2_SHUFFLE_H
#define LAB2_SHUFFLE_H

#include <iostream>

#include "DRG.h"


template<typename Key, typename Info>
DRG<Key, Info> Shuffle(const DRG<Key, Info> &first, int start1, int step1, bool direction1,
                       const DRG<Key, Info> &second, int start2, int step2, bool direction2,
                       int length) {
    auto first_iter = first.begin();
    auto second_iter = second.begin();
    first_iter += start1;
    second_iter += start2;

    for (int i = 0, coin = 1; i < length; coin = !coin) {
        for (int j = 0; (j < coin ? step1 : step2) && i < length; ++i, ++j) {
            std::cout << "Key:" << coin
                ? first.get_key(first_iter)
                : second.get_key(second_iter)
                  << " Info:" << coin
                      ? first_iter.get_info(first_iter)
                      : second.get_info(second_iter) << std::endl;
            coin ? ++first_iter : ++second_iter;
        }
    }
}


#endif //LAB2_SHUFFLE_H
