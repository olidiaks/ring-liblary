//
// Created by olidiaks on 5.12.2026.
//

#ifndef LAB2_DRG_H
#define LAB2_DRG_H

template<typename Key, typename Info>

class DRG {
private:
    struct Node {
        Key key;
        Info info;
        void *next;
        void *prev;
    };

    struct Sentinel {
        void *prev;
        void *next;
    };

    Sentinel sentinel;

public:
    DRG();
};

template<typename Key, typename Info>
::DRG<Key, Info>::DRG() {
    sentinel.next = nullptr;
    sentinel.prev = nullptr;
}


#endif //LAB2_DRG_H
