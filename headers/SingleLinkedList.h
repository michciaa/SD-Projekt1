#pragma once
#include <iostream>
#include <stdexcept>

#include "List.h"

template<typename T>
class SingleLinkedList : public List<T> {
private:
    struct Node {
        T data;
        Node* next;
        Node(T val, Node* nextOne = nullptr) : data(val), next(nextOne) {}
    };

    Node* head = nullptr;
    Node* tail = nullptr;

    std::size_t count = 0;


public:

    SingleLinkedList() = default;
    ~SingleLinkedList() override { clear(); }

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
        Node* newNode = new Node(value, head);
        head = newNode;
        if (tail == nullptr) tail = newNode;
        ++count;
    }

    void push_back(T value) override {
        Node* newNode = new Node(value);
        if (tail == nullptr) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }

        ++count;
    }

    void insert_by_index(std::size_t index, T value) override {
        if (index > count) throw std::out_of_range("Index out of range!");

        if (index == 0) {
            push_front(value);
            return;
        }

        if (index == count) {
            push_back(value);
            return;
        }

        Node* previous = head;
        for (std::size_t i = 0; i < index - 1; ++i) {
            previous = previous->next;
        }

        Node* newNode = new Node(value, previous->next);
        previous->next = newNode;
        ++count;

    }

    void pop_front() override {

        if (head == nullptr) return;

        Node* currHead = head;
        head = head->next;
        delete currHead;
        if (head == nullptr) tail = nullptr;
        --count;
    }

    void pop_back() override {
        if (head == nullptr) return;

        if (head == tail) {
            delete head;
            head = tail = nullptr;
            count = 0;
            return;
        }

        Node* curr = head;
        while (curr->next != tail) {
            curr = curr->next;
        }

        delete tail;
        tail = curr;
        tail->next = nullptr;
        --count;
    }

    void remove_by_index(std::size_t index) override {
        if (index >= count) throw std::out_of_range("Index out of range!");

        if (index == 0) {
            pop_front();
            return;
        }

        Node* previous = head;
        for (std::size_t i = 0; i < index - 1; ++i) {
            previous = previous->next;
        }

        Node* forDeletion = previous->next;
        previous->next = forDeletion->next;

        if (forDeletion == tail) {
            tail = previous;
        }
        delete forDeletion;
        --count;
    }

    T front() const override {
        if (head == nullptr) throw std::out_of_range("List is empty!");
        return head->data;
    }

    T back() const override {
        if (tail == nullptr) throw std::out_of_range("List is empty!");
        return tail->data;
    }

    int search_by_element(T value) const override {
        Node* curr = head;
        int index = 0;
        while (curr != nullptr) {
            if (curr->data == value) return index;
            curr = curr->next;
            ++index;
        }
        return -1;
    }

    T search_by_index(std::size_t index) const override {
        if (index >= count) throw std::out_of_range("Index out of range!");
        Node* curr = head;
        for (std::size_t i = 0; i < index; ++i) {
            curr = curr->next;
        }
        return curr->data;
    }

    void show() const {
        Node* curr = head;
        std::cout << "[";
        while (curr != nullptr) {
            std::cout << curr->data;
            if (curr->next != nullptr) {
                std::cout << " -> ";
            }
            curr = curr->next;
        }
        std::cout << "]\n";
        std::cout << "Total size: " << size() << "\n";
    }

};
