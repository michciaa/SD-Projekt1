#pragma once

#include <cstddef>

template<typename T>
class List {

public:
    virtual ~List() = default;

    virtual bool empty() const = 0;
    virtual std::size_t size() const = 0;

    virtual void clear() = 0;

    virtual void push_front(T value) = 0;
    virtual void push_back(T value) = 0;

    virtual void insert_by_index(std::size_t index, T value) = 0;

    virtual void pop_front() = 0;
    virtual void pop_back() = 0;

    virtual void remove_by_index(std::size_t index) = 0;

    virtual T front() const = 0;
    virtual T back() const = 0;

    virtual int search_by_element(T value) const = 0;
    virtual T search_by_index(std::size_t index) const = 0;

};
