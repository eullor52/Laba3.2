#pragma once

#include <stdexcept>
#include <utility>
#include <memory>
#include "exceptions.h"

template <typename T>
class DynamicArray {
private:
    std::unique_ptr<T[]> data;
    size_t length = 0;
public:
    class Iterator {
    private:
        T* current;
    public:
        Iterator(T* ptr = nullptr);
        T& operator*() const;
        Iterator& operator++();
        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;
    };
    
    DynamicArray() = default;
    DynamicArray(T* items, size_t count);
    DynamicArray(size_t size);
    DynamicArray(const DynamicArray<T>& dynamicArray);
    ~DynamicArray() = default;

    T Get(size_t index) const;
    size_t GetSize() const;
    void Set(size_t index, T value);
    void Resize(size_t newSize);
    void Remove(size_t index);
    void Clear();
    DynamicArray<T>& operator=(const DynamicArray<T>& other);
    Iterator begin() const;
    Iterator end() const;
};

#include "DynamicArray.tpp"
