#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "List.h"

template<typename T>
class DynamicArray : public List<T> {
private:
    T* elements = nullptr;
    std::size_t currentSize = 0;
    std::size_t capacity = 0;

    void ensure_capacity_for_one_more() {
        if (currentSize < capacity) {
            return;
        }

        const std::size_t newCapacity = (capacity == 0) ? 1 : capacity * 2;
        T* newElements = new T[newCapacity];
        for (std::size_t i = 0; i < currentSize; ++i) {
            newElements[i] = elements[i];
        }

        delete[] elements;
        elements = newElements;
        capacity = newCapacity;
    }

public:
    DynamicArray() = default;
    ~DynamicArray() override {
        delete[] elements;
    }

    bool empty() const override {
        return currentSize == 0;
    }

    std::size_t size() const override {
        return currentSize;
    }

    std::size_t get_capacity() const {
        return capacity;
    }

    void clear() override {
        delete[] elements;
        elements = nullptr;
        currentSize = 0;
        capacity = 0;
    }

    void push_front(T value) override {
        ensure_capacity_for_one_more();
        for (std::size_t i = currentSize; i > 0; --i) {
            elements[i] = elements[i - 1];
        }
        elements[0] = value;
        ++currentSize;
    }

    void push_back(T value) override {
        ensure_capacity_for_one_more();
        elements[currentSize] = value;
        ++currentSize;
    }

    void insert_by_index(std::size_t index, T value) override {
        if (index > currentSize) {
            throw std::out_of_range("Index out of range!");
        }

        ensure_capacity_for_one_more();
        for (std::size_t i = currentSize; i > index; --i) {
            elements[i] = elements[i - 1];
        }
        elements[index] = value;
        ++currentSize;
    }

    void pop_front() override {
        if (currentSize == 0) {
            return;
        }

        for (std::size_t i = 0; i + 1 < currentSize; ++i) {
            elements[i] = elements[i + 1];
        }
        --currentSize;
    }

    void pop_back() override {
        if (currentSize == 0) {
            return;
        }
        --currentSize;
    }

    void remove_by_index(std::size_t index) override {
        if (index >= currentSize) {
            throw std::out_of_range("Index out of range!");
        }

        for (std::size_t i = index; i + 1 < currentSize; ++i) {
            elements[i] = elements[i + 1];
        }
        --currentSize;
    }

    T front() const override {
        if (currentSize == 0) {
            throw std::out_of_range("List is empty!");
        }
        return elements[0];
    }

    T back() const override {
        if (currentSize == 0) {
            throw std::out_of_range("List is empty!");
        }
        return elements[currentSize - 1];
    }

    int search_by_element(T value) const override {
        for (std::size_t i = 0; i < currentSize; ++i) {
            if (elements[i] == value) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    T search_by_index(std::size_t index) const override {
        if (index >= currentSize) {
            throw std::out_of_range("Index out of range!");
        }
        return elements[index];
    }

    void show() const {
        std::cout << "[";
        for (std::size_t i = 0; i < currentSize; ++i) {
            std::cout << elements[i];
            if (i + 1 < currentSize) {
                std::cout << ", ";
            }
        }
        std::cout << "]\n";
        std::cout << "Total size: " << size() << "\n";
    }
};
