//
// Created by olidiaks on 5.12.2026.
//

#ifndef LAB2_DRG_H
#define LAB2_DRG_H

template<typename Key, typename Info>
class DRL {
private:
    struct BaseNode {
        BaseNode *prev;
        BaseNode *next;
    };

    struct Node : BaseNode {
        Key key;
        Info info;
    };

    BaseNode sentinel;

public:
    DRL();

    class Iterator {
    private:
        BaseNode *sentinel;
        BaseNode *pointer;
        friend DRL<Key, Info>;

        Iterator(BaseNode *sentinel);

        Iterator(BaseNode *pointer, BaseNode *sentinel);

        constexpr Iterator(const BaseNode *pointer, const BaseNode *sentinel);

    public:
        Iterator();

        Iterator(const Iterator &other);

        Iterator(Iterator &&other) noexcept;

        Iterator operator=(const Iterator &other);

        Iterator operator=(Iterator &&other) noexcept;

        [[nodiscard]] bool operator==(const Iterator &other) const;

        [[nodiscard]] bool operator!=(const Iterator &other) const;

        Iterator operator++();

        Iterator operator++(int);

        [[nodiscard]] Iterator operator+(int n) const;

        Iterator operator+=(int n);

        Iterator operator--();

        Iterator operator--(int);

        [[nodiscard]] Iterator operator-(int n) const;

        Iterator operator-=(int n);

        [[nodiscard]] bool is_null() const;

        [[nodiscard]] bool is_begin() const;

        [[nodiscard]] bool is_end() const;

        ~Iterator();
    };


    [[nodiscard]] Iterator begin() const;

    [[nodiscard]] Iterator end() const;

    bool insert(const Iterator &it, const Key &key, const Info &info);

    void insert(const Key &key, const Info &info);

    bool remove(Iterator &it);

    bool remove();

    [[nodiscard]] Key &get_key(const Iterator &it) const;

    [[nodiscard]] Info &get_info(const Iterator &it) const;

    void set_key(const Iterator &it, const Key &key);

    void set_info(const Iterator &it, const Info &info);

    ~DRL();
};

template<typename Key, typename Info>
::DRL<Key, Info>::DRL() {
    sentinel.next = &sentinel;
    sentinel.prev = &sentinel;
}

template<typename Key, typename Info>
DRL<Key, Info>::Iterator::Iterator(BaseNode *sentinel) : pointer(nullptr), sentinel(sentinel) {
}

template<typename Key, typename Info>
DRL<Key, Info>::Iterator::Iterator() : pointer(nullptr), sentinel(nullptr) {
}

template<typename Key, typename Info>
DRL<Key, Info>::Iterator::Iterator(BaseNode *pointer, BaseNode *sentinel) : pointer(pointer), sentinel(sentinel) {
}

template<typename Key, typename Info>
constexpr DRL<Key, Info>::Iterator::Iterator(const BaseNode *pointer, const BaseNode *sentinel)
    : pointer(const_cast<BaseNode *>(pointer)), sentinel(const_cast<BaseNode *>(sentinel)) {
}

template<typename Key, typename Info>
DRL<Key, Info>::Iterator::Iterator(const Iterator &other) : pointer(other.pointer), sentinel(other.sentinel) {
}

template<typename Key, typename Info>
DRL<Key, Info>::Iterator::Iterator(Iterator &&other) noexcept : pointer(other.pointer), sentinel(other.sentinel) {
}

template<typename Key, typename Info>
typename DRL<Key, Info>::Iterator DRL<Key, Info>::Iterator::operator=(const Iterator &other) {
    if (this == &other) {
        return *this;
    }
    pointer = other.pointer;
    sentinel = other.sentinel;
    return *this;
}

template<typename Key, typename Info>
typename DRL<Key, Info>::Iterator DRL<Key, Info>::Iterator::operator=(Iterator &&other) noexcept {
    if (this == &other) {
        return *this;
    }
    pointer = other.pointer;
    sentinel = other.sentinel;
    return *this;
}

template<typename Key, typename Info>
bool DRL<Key, Info>::Iterator::operator==(const Iterator &other) const {
    return pointer == other.pointer && sentinel == other.sentinel;
}

template<typename Key, typename Info>
bool DRL<Key, Info>::Iterator::operator!=(const Iterator &other) const {
    return !(*this == other);
}

template<typename Key, typename Info>
typename DRL<Key, Info>::Iterator DRL<Key, Info>::Iterator::operator++() {
    if (pointer == nullptr) throw std::out_of_range("DRG::Iterator::operator++: cannot increment a null iterator.");
    pointer = pointer->next;
    if (pointer == sentinel)
    {
        pointer = pointer->next;
    }
    return *this;
}

template<typename Key, typename Info>
typename DRL<Key, Info>::Iterator DRL<Key, Info>::Iterator::operator++(int) {
    if (pointer == nullptr)
        throw
                std::out_of_range("DRG::Iterator::operator++(int): cannot increment a null iterator.");
    Iterator it(*this);
    pointer = pointer->next;
    if (pointer == sentinel)
    {
        pointer = pointer->next;
    }
    return it;
}

template<typename Key, typename Info>
typename DRL<Key, Info>::Iterator DRL<Key, Info>::Iterator::operator+(int n) const {
    if (pointer == nullptr) throw std::out_of_range("DRG::Iterator::operator+: cannot advance a null iterator.");
    if (n < 0) {
        return *this - (n * -1);
    }
    Iterator it(*this);
    for (int i = 0; i < n; i++) {
        it.pointer = it.pointer->next;
    }
    return it;
}

template<typename Key, typename Info>
typename DRL<Key, Info>::Iterator DRL<Key, Info>::Iterator::operator+=(int n) {
    if (pointer == nullptr) throw std::out_of_range("DRG::Iterator::operator+=: cannot advance a null iterator.");
    if (n < 0) {
        return *this -= (n * -1);
    }
    for (int i = 0; i < n; i++) {
        pointer = pointer->next;
    }
    return *this;
}

template<typename Key, typename Info>
typename DRL<Key, Info>::Iterator DRL<Key, Info>::Iterator::operator--() {
    if (pointer == nullptr) throw std::out_of_range("DRG::Iterator::operator--: cannot decrement a null iterator.");
    pointer = pointer->prev;
    if (pointer == sentinel)
    {
        pointer = pointer->next;
    }
    return *this;
}

template<typename Key, typename Info>
typename DRL<Key, Info>::Iterator DRL<Key, Info>::Iterator::operator--(int) {
    if (pointer == nullptr)
        throw
                std::out_of_range("DRG::Iterator::operator--(int): cannot decrement a null iterator.");
    Iterator it(*this);
    pointer = pointer->prev;
    if (pointer == sentinel)
    {
        pointer = pointer->prev;
    }
    return it;
}

template<typename Key, typename Info>
typename DRL<Key, Info>::Iterator DRL<Key, Info>::Iterator::operator-(int n) const {
    if (n < 0) {
        return *this + (n * -1);
    }
    Iterator it(*this);
    for (int i = 0; i < n; i++) {
        it.pointer = it.pointer->prev;
    }
    return it;
}

template<typename Key, typename Info>
typename DRL<Key, Info>::Iterator DRL<Key, Info>::Iterator::operator-=(int n) {
    if (n < 0) {
        return *this += (n * -1);
    }
    for (int i = 0; i < n; i++) {
        pointer = pointer->prev;
    }
    return *this;
}

template<typename Key, typename Info>
bool DRL<Key, Info>::Iterator::is_null() const {
    return pointer == nullptr;
}

template<typename Key, typename Info>
bool DRL<Key, Info>::Iterator::is_begin() const {
    if (pointer == nullptr || sentinel == nullptr) return false;
    return pointer == sentinel->next;
}

template<typename Key, typename Info>
bool DRL<Key, Info>::Iterator::is_end() const {
    if (pointer == nullptr) return false;
    return pointer == sentinel;
}

template<typename Key, typename Info>
DRL<Key, Info>::Iterator::~Iterator() {
    pointer = nullptr;
    sentinel = nullptr;
}

template<typename Key, typename Info>
DRL<Key, Info>::Iterator DRL<Key, Info>::end() const {
    return Iterator(&sentinel, &sentinel);
}

template<typename Key, typename Info>
typename DRL<Key, Info>::Iterator DRL<Key, Info>::begin() const {
    Iterator it(sentinel.next, &sentinel);
    return it;
}

template<typename Key, typename Info>
bool DRL<Key, Info>::insert(const Iterator &it, const Key &key, const Info &info) {
    if (it.pointer == nullptr || it.sentinel != &sentinel) return false;
    Node *newNode = new Node();
    newNode->key = key;
    newNode->info = info;
    newNode->prev = it.pointer;
    newNode->next = it.pointer->next;

    newNode->prev->next = newNode;
    newNode->next->prev = newNode;
    return true;
}

template<typename Key, typename Info>
void DRL<Key, Info>::insert(const Key &key, const Info &info) {
    Iterator it = end();
    insert(--it, key, info);
}

template<typename Key, typename Info>
bool DRL<Key, Info>::remove(Iterator &it) {
    BaseNode *ptr = it.pointer;
    if (it.pointer == nullptr || it.pointer == &sentinel || it.sentinel != &sentinel) {
        return false;
    }
    BaseNode *prev = ptr->prev;
    BaseNode *next = ptr->next;
    prev->next = next;
    next->prev = prev;
    it.pointer = nullptr;
    Node *tmp = static_cast<Node *>(ptr);
    delete tmp;
    return true;
}

template<typename Key, typename Info>
bool DRL<Key, Info>::remove() {
    Iterator it = end();
    --it;
    return remove(it);
}

template<typename Key, typename Info>
Key &DRL<Key, Info>::get_key(const Iterator &it) const {
    if (it.sentinel != &sentinel) throw std::out_of_range("DRG::get_key: cannot retrieve a key from different DRG");
    if (it.pointer == nullptr) throw std::out_of_range("DRG::get_key: cannot retrieve a key from a null iterator.");
    if (it.pointer == &sentinel) throw std::out_of_range("DRG::get_key: cannot retrieve a key from the end iterator.");

    Node *tmp = static_cast<Node *>(it.pointer);
    return tmp->key;
}

template<typename Key, typename Info>
Info &DRL<Key, Info>::get_info(const Iterator &it) const {
    if (it.sentinel != &sentinel) throw std::out_of_range("DRG::get_info: cannot retrieve a info from different DRG");
    if (it.pointer == nullptr) throw std::out_of_range("DRG::get_info: cannot retrieve a info from a null iterator.");
    if (it.pointer == &sentinel) throw
            std::out_of_range("DRG::get_info: cannot retrieve a info from the end iterator.");

    Node *tmp = static_cast<Node *>(it.pointer);
    return tmp->info;
}

template<typename Key, typename Info>
void DRL<Key, Info>::set_key(const Iterator &it, const Key &key) {
    if (it.sentinel != &sentinel) throw std::out_of_range("DRG::get_info: cannot set a key into different DRG");
    if (it.pointer == nullptr) throw std::out_of_range("DRG::get_info: cannot set a key into a null iterator.");
    if (it.pointer == &sentinel) throw std::out_of_range("DRG::get_info: cannot set a key into the end iterator.");

    Node *tmp = static_cast<Node *>(it.pointer);
    tmp->key = key;
}

template<typename Key, typename Info>
void DRL<Key, Info>::set_info(const Iterator &it, const Info &info) {
    if (it.sentinel != &sentinel) throw std::out_of_range("DRG::get_info: cannot set a info into different DRG");
    if (it.pointer == nullptr) throw std::out_of_range("DRG::get_info: cannot set a info into a null iterator.");
    if (it.pointer == &sentinel) throw std::out_of_range("DRG::get_info: cannot set a info into the end iterator.");

    Node *tmp = static_cast<Node *>(it.pointer);
    tmp->info = info;
}

template<typename Key, typename Info>
DRL<Key, Info>::~DRL() {
    BaseNode *ptr = sentinel.next;
    while (ptr != &sentinel) {
        Node *temp = static_cast<Node *>(ptr);
        ptr = ptr->next;
        delete temp;
    }
}


#endif //LAB2_DRG_H
