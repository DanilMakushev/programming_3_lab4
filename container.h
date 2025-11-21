#pragma once

#include <memory>

template<typename T, typename Alloc = std::allocator<T>>
class MyCont {
private:
    struct Node {
        T value;
        Node* next;
    };

    using NodeAlloc = typename std::allocator_traits<Alloc>::template rebind_alloc<Node>;
    using AllocTraits = std::allocator_traits<NodeAlloc>;

    NodeAlloc alloc;
    Node* first = nullptr;
    Node* last = nullptr;
    size_t count = 0;

    // Вспомогательная функция создания узла
    Node* createNode(const T& value) {
        Node* n = AllocTraits::allocate(alloc, 1);
        AllocTraits::construct(alloc, n, Node{value, nullptr});
        return n;
    }

public:

    // Итератор
    class iterator {
        Node* ptr;
    public:
        explicit iterator(Node* p) : ptr(p) {}

        T& operator*() const { return ptr->value; }
        T* operator->() const { return &ptr->value; }

        iterator& operator++() { ptr = ptr->next; return *this; }
        iterator operator++(int) { iterator tmp = *this; ++(*this); return tmp; }

        bool operator==(const iterator& other) const { return ptr == other.ptr; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    // Конструкторы
    MyCont() : alloc(NodeAlloc()) {}
    explicit MyCont(const Alloc& a) : alloc(a) {}

    // Добавление элемента в начало
    void push_front(const T& value) {
        Node* node = createNode(value);
        node->next = first;
        first = node;
        if (!last) last = node;
        ++count;
    }

    // Добавление элемента в конец
    void push_back(const T& value) {
        Node* node = createNode(value);

        if (!first) {
            first = last = node;
        }
        else {
            last->next = node;
            last = node;
        }

        ++count;
    }

    // Размер
    size_t size() const { return count; }

    // Пуст ли контейнер
    bool empty() const { return count == 0; }

    // Итераторы
    iterator begin() { return iterator(first); }
    iterator end() { return iterator(nullptr); }

    // Деструктор
    ~MyCont() {
        Node* cur = first;
        while (cur) {
            Node* next = cur->next;
            AllocTraits::destroy(alloc, cur);
            AllocTraits::deallocate(alloc, cur, 1);
            cur = next;
        }
    }
};
