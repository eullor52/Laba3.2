#pragma once

#include "DynamicArray.hpp"
#include "exceptions.h"
#include "Sequence.hpp"
#include "LinkedList.hpp" 
#include <memory>

template <typename T>
class ArraySequence : public Sequence<T> {
private:
    DynamicArray<T> array;
protected:
    virtual ArraySequence<T>* EmptyClone() const = 0;
    virtual ArraySequence<T>* Clone() const = 0;
    virtual ArraySequence<T>* Instance() = 0;
    void AppendInternal(T item);
    void PrependInternal(T item);
    void InsertAtInternal(T item, size_t index);

    class ArraySeqIterator : public Sequence<T>::IEnumerator {
    private:
        typename DynamicArray<T>::Iterator current;
    public:
        ArraySeqIterator(const typename DynamicArray<T>::Iterator& other);
        T& operator*() const override;
        ArraySeqIterator& operator++() override;
        bool equals(const typename Sequence<T>::IEnumerator& other) const override;
        std::unique_ptr<typename Sequence<T>::IEnumerator> clone() const override;
    };
public:
    ArraySequence(T* items, size_t count);
    ArraySequence();
    ArraySequence(const LinkedList<T>& list);
    ArraySequence(const ArraySequence<T>& copy);
    ~ArraySequence() override = default;
    
    T GetFirst() const override;
    T GetLast() const override;
    T Get(size_t index) const override;
    size_t GetLength() const override;
    ArraySequence<T>& operator=(const ArraySequence<T>& other);
    ArraySequence<T>* Append(T item) override;
    ArraySequence<T>* Prepend(T item) override;
    ArraySequence<T>* InsertAt(T item, size_t index) override;
    Sequence<T>* GetSubsequence(size_t startIndex, size_t endIndex) const override;
    Sequence<T>* Concat(const Sequence<T>& other) override;
    void Set(size_t index, T item);
    void Remove(size_t index);
    void Clear();
    typename Sequence<T>::Iterator begin() const override;
    typename Sequence<T>::Iterator end() const override;
};

template <typename T>
class MutableArraySequence : public ArraySequence<T> {
protected:
    MutableArraySequence<T>* EmptyClone() const override;
    MutableArraySequence<T>* Clone() const override;
    MutableArraySequence<T>* Instance() override;
public:
    using ArraySequence<T>::ArraySequence;
    using ArraySequence<T>::operator=;
};

template <typename T>
class ImmutableArraySequence : public ArraySequence<T> {
protected:
    ImmutableArraySequence<T>* EmptyClone() const override;
    ImmutableArraySequence<T>* Clone() const override;
    ImmutableArraySequence<T>* Instance() override;
public:
    using ArraySequence<T>::ArraySequence;
    using ArraySequence<T>::operator=;
};

template <typename T, typename U>
std::unique_ptr<ArraySequence<U>> Map(const ArraySequence<T>& seq, U (*func)(T));

#include "ArraySequence.tpp"
