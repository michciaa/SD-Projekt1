#pragma once
#include <iostream>
#include <stdexcept>

#include "List.h"

template<typename T>
class DoubleLinkedList : public List<T> {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        Node(T val, Node* prevOne = nullptr, Node* nextOne = nullptr)
            : data(val), prev(prevOne), next(nextOne) {}
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    std::size_t count = 0;

    Node* node_at(std::size_t index) const {
        if (index >= count) {
            throw std::out_of_range("Index out of range!");
        }

        if (index < count / 2) {
            Node* curr = head;
            for (std::size_t i = 0; i < index; ++i) {
                curr = curr->next;
            }
            return curr;
        }

        Node* curr = tail;
        for (std::size_t i = count - 1; i > index; --i) {
            curr = curr->prev;
        }
        return curr;
    }

public:
    DoubleLinkedList() = default;
    ~DoubleLinkedList() override { clear(); }

    bool empty() const override {
        return count == 0;
    }

    std::size_t size() const override {
        return count;
    }

    void clear() override {
        Node* curr = head;
        while (curr != nullptr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }

        head = tail = nullptr;
        count = 0;
    }

    void push_front(T value) override {
        Node* newNode = new Node(value, nullptr, head);
        if (head != nullptr) {
            head->prev = newNode;
        } else {
            tail = newNode;
        }
        head = newNode;
        ++count;
    }

    void push_back(T value) override {
        Node* newNode = new Node(value, tail, nullptr);
        if (tail != nullptr) {
            tail->next = newNode;
        } else {
            head = newNode;
        }
        tail = newNode;
        ++count;
    }

    void insert_by_index(std::size_t index, T value) override {
        if (index > count) {
            throw std::out_of_range("Index out of range!");
        }

        if (index == 0) {
            push_front(value);
            return;
        }
        if (index == count) {
            push_back(value);
            return;
        }

        Node* curr = node_at(index);
        Node* previous = curr->prev;
        Node* newNode = new Node(value, previous, curr);
        previous->next = newNode;
        curr->prev = newNode;
        ++count;
    }

    void pop_front() override {
        if (head == nullptr) {
            return;
        }

        Node* oldHead = head;
        head = head->next;
        if (head != nullptr) {
            head->prev = nullptr;
        } else {
            tail = nullptr;
        }
        delete oldHead;
        --count;
    }

    void pop_back() override {
        if (tail == nullptr) {
            return;
        }

        Node* oldTail = tail;
        tail = tail->prev;
        if (tail != nullptr) {
            tail->next = nullptr;
        } else {
            head = nullptr;
        }
        delete oldTail;
        --count;
    }

    void remove_by_index(std::size_t index) override {
        if (index >= count) {
            throw std::out_of_range("Index out of range!");
        }

        if (index == 0) {
            pop_front();
            return;
        }
        if (index == count - 1) {
            pop_back();
            return;
        }

        Node* curr = node_at(index);
        Node* previous = curr->prev;
        Node* next = curr->next;
        previous->next = next;
        next->prev = previous;
        delete curr;
        --count;
    }

    T front() const override {
        if (head == nullptr) {
            throw std::out_of_range("List is empty!");
        }
        return head->data;
    }

    T back() const override {
        if (tail == nullptr) {
            throw std::out_of_range("List is empty!");
        }
        return tail->data;
    }

    int search_by_element(T value) const override {
        Node* curr = head;
        int index = 0;
        while (curr != nullptr) {
            if (curr->data == value) {
                return index;
            }
            curr = curr->next;
            ++index;
        }
        return -1;
    }

    T search_by_index(std::size_t index) const override {
        return node_at(index)->data;
    }

    void show() const {
        Node* curr = head;
        std::cout << "[";
        while (curr != nullptr) {
            std::cout << curr->data;
            if (curr->next != nullptr) {
                std::cout << " <-> ";
            }
            curr = curr->next;
        }
        std::cout << "]\n";
        std::cout << "Total size: " << size() << "\n";
    }
};
