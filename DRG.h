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

    class Iterator {
    private:
        void *pointer;
        friend DRG<Key, Info>;

    protected:
        Iterator();

    public:
        Iterator(Iterator &other);

        Iterator(Iterator &&other) noexcept;

        Iterator operator=(const Iterator &other);

        bool operator==(const Iterator &other) const;

        bool operator!=(const Iterator &other) const;

        Iterator operator++();
    };


    Iterator end();

    Iterator begin();
};

template<typename Key, typename Info>
::DRG<Key, Info>::DRG() {
    sentinel.next = &sentinel;
    sentinel.prev = &sentinel;
}

template<typename Key, typename Info>
DRG<Key, Info>::Iterator::Iterator() {
    this->pointer = sentinel;
}

template<typename Key, typename Info>
DRG<Key, Info>::Iterator::Iterator(Iterator &other) : pointer(other.pointer) {
}

template<typename Key, typename Info>
DRG<Key, Info>::Iterator::Iterator(Iterator &&other) noexcept : pointer(other.pointer) {
}

template<typename Key, typename Info>
typename DRG<Key, Info>::Iterator DRG<Key, Info>::Iterator::operator=(const Iterator &other) {
    pointer = other.pointer;
    return *this;
}

template<typename Key, typename Info>
bool DRG<Key, Info>::Iterator::operator==(const Iterator &other) const {
    return pointer == other.pointer;
}

template<typename Key, typename Info>
bool DRG<Key, Info>::Iterator::operator!=(const Iterator &other) const {
    return this != other;
}

template<typename Key, typename Info>
typename DRG<Key, Info>::Iterator DRG<Key, Info>::Iterator::operator++() {
    pointer = pointer->next;
}

template<typename Key, typename Info>
DRG<Key, Info>::Iterator DRG<Key, Info>::end() {
    return Iterator(&sentinel);
}

template<typename Key, typename Info>
typename DRG<Key, Info>::Iterator DRG<Key, Info>::begin() {
    return Iterator(sentinel.next);
}


#endif //LAB2_DRG_H
