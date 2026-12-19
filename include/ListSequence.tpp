#pragma once

template <typename T>
ListSequence<T>::ListSeqIterator::ListSeqIterator(const typename LinkedList<T>::Iterator& other)
    : current(other) {}

template <typename T>
T& ListSequence<T>::ListSeqIterator::operator*() const {
    return *current;
}

template <typename T>
typename ListSequence<T>::ListSeqIterator& ListSequence<T>::ListSeqIterator::operator++() {
    ++current;
    return *this;
}

template <typename T>
bool ListSequence<T>::ListSeqIterator::equals(const typename Sequence<T>::IEnumerator& other) const {
    const auto* o = dynamic_cast<const ListSeqIterator*>(&other);
    if (!o) return false;
    return current == o->current;
}

template <typename T>
std::unique_ptr<typename Sequence<T>::IEnumerator> ListSequence<T>::ListSeqIterator::clone() const {
    return std::make_unique<ListSeqIterator>(current);
}

template <typename T>
ListSequence<T>::ListSequence(T* items, size_t count)
    : list(items, count) {}

template <typename T>
ListSequence<T>::ListSequence()
    : list() {}

template <typename T>
ListSequence<T>::ListSequence(const LinkedList<T>& copy)
    : list(copy) {}

template <typename T>
ListSequence<T>::ListSequence(const ListSequence<T>& copy)
    : list(copy.list) {}

template <typename T>
T ListSequence<T>::GetFirst() const {
    return list.GetFirst();
}

template <typename T>
T ListSequence<T>::GetLast() const {
    return list.GetLast();
}

template <typename T>
T ListSequence<T>::Get(size_t index) const {
    return list.Get(index);
}

template <typename T>
size_t ListSequence<T>::GetLength() const {
    return list.GetLength();
}

template <typename T>
ListSequence<T>& ListSequence<T>::operator=(const ListSequence<T>& other) {
    if (this != &other) {
        list = other.list;
    }
    return *this;
}

template <typename T>
void ListSequence<T>::AppendInternal(T item) {
    list.Append(item);
}

template <typename T>
void ListSequence<T>::PrependInternal(T item) {
    list.Prepend(item);
}

template <typename T>
void ListSequence<T>::InsertAtInternal(T item, size_t index) {
    list.InsertAt(item, index);
}

template <typename T>
ListSequence<T>* ListSequence<T>::Append(T item) {
    ListSequence<T>* result = this->Instance();
    result->AppendInternal(item);
    return result;
}

template <typename T>
ListSequence<T>* ListSequence<T>::Prepend(T item) {
    ListSequence<T>* result = this->Instance();
    result->PrependInternal(item);
    return result;
}

template <typename T>
ListSequence<T>* ListSequence<T>::InsertAt(T item, size_t index) {
    ListSequence<T>* result = this->Instance();
    result->InsertAtInternal(item, index);
    return result;
}

template <typename T>
Sequence<T>* ListSequence<T>::GetSubsequence(size_t startIndex, size_t endIndex) const {
    size_t len = this->GetLength();
    if (startIndex > endIndex || startIndex >= len || endIndex >= len)
        throw OutOfRangeException("GetSubsequence: invalid indices");
    ListSequence<T>* result = this->EmptyClone();
    for (size_t i = startIndex; i <= endIndex; ++i)
        result->Append(this->Get(i));
    return result;
}

template <typename T>
Sequence<T>* ListSequence<T>::Concat(const Sequence<T>& other) {
    ListSequence<T>* result = this->EmptyClone();
    size_t myLen = this->GetLength();
    for (size_t i = 0; i < myLen; ++i)
        result->Append(this->Get(i));
    size_t otherLen = other.GetLength();
    for (size_t i = 0; i < otherLen; ++i)
        result->Append(other.Get(i));
    return result;
}

template <typename T>
typename Sequence<T>::Iterator ListSequence<T>::begin() const {
    return typename Sequence<T>::Iterator(std::make_unique<ListSeqIterator>(list.begin()));
}

template <typename T>
typename Sequence<T>::Iterator ListSequence<T>::end() const {
    return typename Sequence<T>::Iterator(std::make_unique<ListSeqIterator>(list.end()));
}

template <typename T>
MutableListSequence<T>* MutableListSequence<T>::EmptyClone() const {
    return new MutableListSequence<T>();
}

template <typename T>
MutableListSequence<T>* MutableListSequence<T>::Clone() const {
    return new MutableListSequence<T>(*this);
}

template <typename T>
MutableListSequence<T>* MutableListSequence<T>::Instance() {
    return this;
}

template <typename T>
ImmutableListSequence<T>* ImmutableListSequence<T>::EmptyClone() const {
    return new ImmutableListSequence<T>();
}

template <typename T>
ImmutableListSequence<T>* ImmutableListSequence<T>::Clone() const {
    return new ImmutableListSequence<T>(*this);
}

template <typename T>
ImmutableListSequence<T>* ImmutableListSequence<T>::Instance() {
    return this->Clone();
}

template <typename T, typename U>
std::unique_ptr<ListSequence<U>> Map(const ListSequence<T>& seq, U (*func)(T)) {
    auto result = std::make_unique<MutableListSequence<U>>();
    for (auto it = seq.begin(); it != seq.end(); ++it) {
        result->Append(func(*it));
    }
    return result;
}
