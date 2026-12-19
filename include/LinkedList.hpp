#pragma once

#include <stdexcept>
#include <memory>
#include "exceptions.h"
#include <utility>

template <typename T>
class LinkedList {
private:
    struct ListElem {
        std::weak_ptr<ListElem> prev;
        T value;
        std::shared_ptr<ListElem> next;
        
        ListElem(const T& val);
        ListElem(T&& val);
    };
    using elem = ListElem;
    std::shared_ptr<elem> head;
    std::shared_ptr<elem> tail;

public:
    class Iterator {
    private:
        std::shared_ptr<ListElem> current;
    public:
        Iterator(std::shared_ptr<ListElem> ptr);
        T& operator*() const;
        Iterator& operator++();
        bool operator!=(const Iterator& other) const;
        bool operator==(const Iterator& other) const;
    };
    
    LinkedList() = default;
    LinkedList(T* items, size_t count);
    LinkedList(const LinkedList<T>& list);
    ~LinkedList();
    
    LinkedList<T>& operator=(const LinkedList<T>& other);
    T GetFirst() const;
    T GetLast() const;
    T Get(size_t index) const;
    size_t GetLength() const;
    LinkedList<T> GetSubList(size_t startIndex, size_t endIndex) const;
    void Append(T item);
    void Prepend(T item);
    void InsertAt(T item, size_t index);
    void Clear();
    LinkedList<T> Concat(const LinkedList<T>* list) const;
    Iterator begin() const;
    Iterator end() const;
};

#include "LinkedList.tpp"
