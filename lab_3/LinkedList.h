#pragma once
#include <iostream>
#include <stdexcept>
#include <random>


template <typename T>
struct Node {
    T data;
    Node* prev, * next;

    Node(T value) : data(value), prev(nullptr), next(nullptr) {}
};

template <typename T>
class LinkedList {
private:
    Node<T>* _head;

public:

    LinkedList() : _head(nullptr) {}

    LinkedList(const LinkedList& other) : _head(nullptr)
    {
        if (!other._head) return;

        _head = new Node<T>(other._head->data);
        Node<T>* iter = _head;
        Node<T>* iter_other = other._head->next;

        while (iter_other != other._head)
        {
            Node<T>* new_node = new Node<T>(iter_other->data);

            iter->next = new_node;
            new_node->prev = iter;
            new_node->next = _head;

            iter = new_node;
            iter_other = iter_other->next;
        }

        _head->prev = iter;
    }

    LinkedList(size_t count, T min_val, T max_val, unsigned int seed) : _head(nullptr) {

        if (min_val > max_val) {
            throw std::invalid_argument("min_val > max_val");
        }
        if (count == 0) return;

        std::default_random_engine gen(seed);

        if constexpr (std::is_integral_v<T>) {

            std::uniform_int_distribution<T> dist(min_val, max_val);
            for (size_t i = 0; i < count; ++i) {
                push_tail(dist(gen));
            }
        }
        else if constexpr (std::is_floating_point_v<T>) {

            std::uniform_real_distribution<T> dist(min_val, max_val);
            for (size_t i = 0; i < count; ++i) {
                push_tail(dist(gen));
            }
        }
        else {
            for (size_t i = 0; i < count; ++i) {
                push_tail(min_val);
            }
        }
    }

    ~LinkedList()
    {
        if (_head)
        {
            _head->prev->next = nullptr;
            while (_head->next)
            {
                _head = _head->next;
                delete _head->prev;
            }
            delete _head;
        }
        _head = nullptr;
    }

    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) {
            this->~LinkedList();

            if (other._head != nullptr) {
                Node<T>* current = other._head;
                do {
                    push_tail(current->data);
                    current = current->next;
                } while (current != other._head);
            }
        }
        return *this;
    }

    void push_tail(const T& value) {
        Node<T>* node = new Node<T>(value);

        if (_head == nullptr) {
            node->next = node;
            node->prev = node;
            _head = node;
        }
        else {
            Node<T>* tail = _head->prev;
            tail->next = node;
            node->prev = tail;
            node->next = _head;
            _head->prev = node;
        }
    }

    void push_tail(const LinkedList& other) {
        if (other._head != nullptr) {
            Node<T>* current = other._head;
            do {
                push_tail(current->data);
                current = current->next;
            } while (current != other._head);
        }
    }

    void push_head(const T& value) {
        push_tail(value);
        _head = _head->prev;
    }

    void push_head(const LinkedList& other) {
        if (other._head != nullptr) {
            Node<T>* current = other._head->prev;
            do {
                push_head(current->data);
                current = current->prev;
            } while (current != other._head->prev);
        }
    }

    void pop_head() {
        if (_head == nullptr) {
            throw std::out_of_range("pop from empty list");
        }

        Node<T>* node = _head;

        if (_head->next == _head) {
            _head = nullptr;
        }
        else {
            Node<T>* tail = _head->prev;
            _head = _head->next;
            _head->prev = tail;
            tail->next = _head;
        }

        delete node;
    }

    void pop_tail() {
        if (_head == nullptr) {
            throw std::out_of_range("pop from empty list");
        }
        _head = _head->prev;
        pop_head();
    }

    void delete_node(const T& value) {
        if (_head == nullptr) return;

        Node<T>* cur = _head;
        bool found = true;

        while (found) {
            found = false;

            Node<T>* start = cur;
            do {
                if (cur->data == value) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != start);

            if (found) {
                if (cur == _head) {
                    if (_head->next == _head) {

                        delete _head;
                        _head = nullptr;
                        return;
                    }
                    else {
                        pop_head();
                        cur = _head;
                    }
                }
                else {
                    Node<T>* p = cur->prev;
                    Node<T>* n = cur->next;
                    p->next = n;
                    n->prev = p;
                    delete cur;
                    cur = n;
                }
            }
        }
    }

    T& operator[](size_t index) {
        if (index >= size()) {
            throw std::out_of_range("index out of range");
        }
        Node<T>* cur = _head;
        for (size_t i = 0; i < index; ++i) {
            cur = cur->next;
        }
        return cur->data;
    }

    const T& operator[](size_t index) const {
        if (index >= size()) {
            throw std::out_of_range("index out of range");
        }
        Node<T>* cur = _head;
        for (size_t i = 0; i < index; ++i) {
            cur = cur->next;
        }
        return cur->data;
    }

    size_t size() const {
        if (_head == nullptr) return 0;

        size_t count = 0;
        Node<T>* current = _head;
        do {
            ++count;
            current = current->next;
        } while (current != _head);

        return count;
    }
};

template<typename T>
void reverse(LinkedList<T>& list) {
    if (list.size() < 2) return;

    LinkedList<T> temp;
    for (size_t i = 0; i < list.size(); ++i) {
        temp.push_head(list[i]);
    }
    list = temp;
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const LinkedList<T>& list) {
    if (list.size() == 0) {
        os << "[]";
        return os;
    }

    os << "[";
    for (size_t i = 0; i < list.size(); ++i) {
        os << list[i];
        if (i < list.size() - 1) os << ", ";
    }
    os << "]";
    return os;
}