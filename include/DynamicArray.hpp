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
        Iterator(T* ptr = nullptr) : current(ptr) {};
        T& operator*() const {
            return *current;
        }
        Iterator& operator++() {
            ++current;
            return *this;
        }
        bool operator==(const Iterator& other) const {
            return current == other.current;
        }
        bool operator!=(const Iterator& other) const {
            return !(*this == other);
        }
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

template <typename T>
DynamicArray<T>::DynamicArray(T* items, size_t count) {
    if (count > 0 && !items) {
        throw InvalidArgumentException("Invalid initialization parameters.");
    }
    if (count > 0) {
        data = std::make_unique<T[]>(count);
        for (size_t i = 0; i < count; ++i) {
            data[i] = items[i];
        }
        length = count;
    }
}

template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray<T>& dynamicArray) {
    if (dynamicArray.length > 0) {
        data = std::make_unique<T[]>(dynamicArray.length);
        for (size_t i = 0; i < dynamicArray.length; ++i) {
            data[i] = dynamicArray.data[i];
        }
        length = dynamicArray.length;
    }
}

template <typename T>
DynamicArray<T>::DynamicArray(size_t size) {
    if (size > 0) {
        data = std::make_unique<T[]>(size);
        length = size;
    }
}

template <typename T>
size_t DynamicArray<T>::GetSize() const {
    return length;
}

template <typename T>
T DynamicArray<T>::Get(size_t index) const {
    if (index >= length) {
        throw OutOfRangeException("Index out of range.");
    }
    return data[index];
}

template <typename T>
void DynamicArray<T>::Set(size_t index, T value) {
    if (index >= length) {
        throw OutOfRangeException("Index out of range.");
    }
    data[index] = value;
}

template <typename T>
void DynamicArray<T>::Resize(size_t newSize) {
    if (newSize == 0) {
        data.reset();
        length = 0;
        return;
    }
    auto tmp = std::make_unique<T[]>(newSize);
    size_t copyCount = (newSize < length) ? newSize : length;
    for (size_t i = 0; i < copyCount; ++i) {
        tmp[i] = std::move(data[i]);
    }
    data = std::move(tmp);
    length = newSize;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(const DynamicArray<T>& other) {
    if (this != &other) {
        DynamicArray<T> temp(other);
        std::swap(data, temp.data);
        std::swap(length, temp.length);
    }
    return *this;
}

template <typename T>
typename DynamicArray<T>::Iterator DynamicArray<T>::begin() const {
    return Iterator(data.get());
}

template <typename T>
typename DynamicArray<T>::Iterator DynamicArray<T>::end() const {
    return Iterator(data.get() + length);
}

template <typename T>
void DynamicArray<T>::Remove(size_t index) {
    if (index >= length) {
        throw OutOfRangeException("Index out of range.");
    }
    if (length == 1) {
        data.reset();
        length = 0;
        return;
    }
    auto tmp = std::make_unique<T[]>(length - 1);
    for (size_t i = 0; i < index; ++i) {
        tmp[i] = std::move(data[i]);
    }
    for (size_t i = index + 1; i < length; ++i) {
        tmp[i - 1] = std::move(data[i]);
    }
    data = std::move(tmp);
    --length;
}

template<typename T>
void DynamicArray<T>::Clear() {
    data.reset();
    length = 0;
}
