#pragma once

#include "Sequence.hpp"
#include "LinkedList.hpp"
#include <memory>

template <typename T>
class ListSequence : public Sequence<T> {
private:
    LinkedList<T> list;
protected:
    virtual ListSequence<T>* EmptyClone() const = 0;
    virtual ListSequence<T>* Clone() const = 0;
    virtual ListSequence<T>* Instance() = 0;
    void AppendInternal(T item);
    void PrependInternal(T item);
    void InsertAtInternal(T item, size_t index);

    class ListSeqIterator : public Sequence<T>::IEnumerator {
    private:
        typename LinkedList<T>::Iterator current;
    public:
        ListSeqIterator(const typename LinkedList<T>::Iterator& other);
        T& operator*() const override;
        ListSeqIterator& operator++() override;
        bool equals(const typename Sequence<T>::IEnumerator& other) const override;
        std::unique_ptr<typename Sequence<T>::IEnumerator> clone() const override;
    };
public:
    ListSequence(T* items, size_t count);
    ListSequence();
    ListSequence(const LinkedList<T>& copy);
    ListSequence(const ListSequence<T>& copy);
    ~ListSequence() override = default;

    T GetFirst() const override;
    T GetLast() const override;
    T Get(size_t index) const override;
    size_t GetLength() const override;
    ListSequence<T>& operator=(const ListSequence<T>& other);
    ListSequence<T>* Append(T item) override;
    ListSequence<T>* Prepend(T item) override;
    ListSequence<T>* InsertAt(T item, size_t index) override;
    Sequence<T>* GetSubsequence(size_t startIndex, size_t endIndex) const override;
    Sequence<T>* Concat(const Sequence<T>& other) override;
    typename Sequence<T>::Iterator begin() const override;
    typename Sequence<T>::Iterator end() const override;
};

template <typename T>
class MutableListSequence : public ListSequence<T> {
protected:
    MutableListSequence<T>* EmptyClone() const override;
    MutableListSequence<T>* Clone() const override;
    MutableListSequence<T>* Instance() override;
public:
    using ListSequence<T>::ListSequence;
    using ListSequence<T>::operator=;
};

template <typename T>
class ImmutableListSequence : public ListSequence<T> {
protected:
    ImmutableListSequence<T>* EmptyClone() const override;
    ImmutableListSequence<T>* Clone() const override;
    ImmutableListSequence<T>* Instance() override;
public:
    using ListSequence<T>::ListSequence;
    using ListSequence<T>::operator=;
};

template <typename T, typename U>
std::unique_ptr<ListSequence<U>> Map(const ListSequence<T>& seq, U (*func)(T));

#include "ListSequence.tpp"
