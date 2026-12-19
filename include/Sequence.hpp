#pragma once

#include <memory>
#include <stdexcept>

template <typename T>
class ICollection {
public:
    virtual ~ICollection() = default;
    virtual T Get(size_t index) const = 0;
    virtual size_t GetCount() const = 0;
};

template <typename T>
class Sequence : public ICollection<T> {
public:
    class IEnumerator {
    public:
        virtual ~IEnumerator() = default;
        virtual T& operator*() const = 0;
        virtual IEnumerator& operator++() = 0;
        virtual bool equals(const IEnumerator& other) const = 0;
        virtual std::unique_ptr<IEnumerator> clone() const = 0;
    };

    class Iterator {
    private:
        std::unique_ptr<IEnumerator> impl;
    public:
        Iterator() = default;
        explicit Iterator(std::unique_ptr<IEnumerator> p);
        Iterator(const Iterator& other);
        Iterator& operator=(const Iterator& other);
        T& operator*() const;
        Iterator& operator++();

        bool operator!=(const Iterator& other) const;
        bool operator==(const Iterator& other) const;
    };

    virtual Iterator begin() const = 0;
    virtual Iterator end() const = 0;
    virtual Sequence<T>* EmptyClone() const = 0;
    virtual ~Sequence() = default;
    virtual T GetFirst() const = 0;
    virtual T GetLast() const = 0;
    virtual T Get(size_t index) const = 0;
    virtual size_t GetLength() const = 0;
    virtual Sequence<T>* Append(T item) = 0;
    virtual Sequence<T>* Prepend(T item) = 0;
    virtual Sequence<T>* InsertAt(T item, size_t index) = 0;
    virtual Sequence<T>* GetSubsequence(size_t startIndex, size_t endIndex) const = 0;
    virtual Sequence<T>* Concat(const Sequence<T>& other) = 0;

    size_t GetCount() const override;
    T operator[](size_t index) const;
};

#include "Sequence.tpp"
