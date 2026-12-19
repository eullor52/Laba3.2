#pragma once

template <typename T>
ArraySequence<T>::ArraySeqIterator::ArraySeqIterator(const typename DynamicArray<T>::Iterator& other)
    : current(other) {}

template <typename T>
T& ArraySequence<T>::ArraySeqIterator::operator*() const {
    return *current;
}

template <typename T>
typename ArraySequence<T>::ArraySeqIterator& ArraySequence<T>::ArraySeqIterator::operator++() {
    ++current;
    return *this;
}

template <typename T>
bool ArraySequence<T>::ArraySeqIterator::equals(const typename Sequence<T>::IEnumerator& other) const {
    const auto* o = dynamic_cast<const ArraySeqIterator*>(&other);
    if (!o) return false;
    return current == o->current;
}

template <typename T>
std::unique_ptr<typename Sequence<T>::IEnumerator> ArraySequence<T>::ArraySeqIterator::clone() const {
    return std::make_unique<ArraySeqIterator>(current);
}

template <typename T>
ArraySequence<T>::ArraySequence(T* items, size_t count) 
    : array(items, count) {}

template <typename T>
ArraySequence<T>::ArraySequence() 
    : array() {}

template <typename T>
ArraySequence<T>::ArraySequence(const LinkedList<T>& list) 
    : array(list.GetLength()) {
    for (size_t i = 0; i < list.GetLength(); ++i)
        array.Set(i, list.Get(i));
}

template <typename T>
ArraySequence<T>::ArraySequence(const ArraySequence<T>& copy) 
    : array(copy.array) {}

template <typename T>
T ArraySequence<T>::GetFirst() const {
    if (array.GetSize() == 0)
        throw OutOfRangeException("GetFirst on empty ArraySequence");
    return array.Get(0);
}

template <typename T>
T ArraySequence<T>::GetLast() const {
    if (array.GetSize() == 0)
        throw OutOfRangeException("GetLast on empty ArraySequence");
    return array.Get(array.GetSize() - 1);
}

template <typename T>
T ArraySequence<T>::Get(size_t index) const {
    if (index >= array.GetSize())
        throw OutOfRangeException("Index out of range in ArraySequence::Get");
    return array.Get(index);
}

template <typename T>
size_t ArraySequence<T>::GetLength() const {
    return array.GetSize();
}

template <typename T>
ArraySequence<T>& ArraySequence<T>::operator=(const ArraySequence<T>& other) {
    if (this != &other) {
        array = other.array;
    }
    return *this;
}

template <typename T>
void ArraySequence<T>::PrependInternal(T item) {
    size_t newSize = array.GetSize() + 1;
    array.Resize(newSize);
    for (size_t i = newSize - 1; i > 0; --i)
        array.Set(i, array.Get(i - 1));
    array.Set(0, item);
}

template <typename T>
void ArraySequence<T>::AppendInternal(T item) {
    size_t newSize = array.GetSize() + 1;
    array.Resize(newSize);
    array.Set(newSize - 1, item);
}

template <typename T>
void ArraySequence<T>::InsertAtInternal(T item, size_t index) {
    size_t len = array.GetSize();
    if (index > len)
        throw OutOfRangeException("InsertAtInternal: index out of range");
    size_t newSize = len + 1;
    array.Resize(newSize);
    for (size_t i = newSize - 1; i > index; --i)
        array.Set(i, array.Get(i - 1));
    array.Set(index, item);
}

template <typename T>
ArraySequence<T>* ArraySequence<T>::Append(T item) {
    ArraySequence<T>* result = this->Instance();
    result->AppendInternal(item);
    return result;
}

template <typename T>
ArraySequence<T>* ArraySequence<T>::Prepend(T item) {
    ArraySequence<T>* result = this->Instance();
    result->PrependInternal(item);
    return result;
}

template <typename T>
ArraySequence<T>* ArraySequence<T>::InsertAt(T item, size_t index) {
    ArraySequence<T>* result = this->Instance();
    result->InsertAtInternal(item, index);
    return result;
}

template <typename T>
Sequence<T>* ArraySequence<T>::GetSubsequence(size_t startIndex, size_t endIndex) const {
    size_t len = array.GetSize();
    if (startIndex > endIndex || startIndex >= len || endIndex >= len)
        throw OutOfRangeException("GetSubsequence: invalid indices");
    size_t newSize = endIndex - startIndex + 1;
    ArraySequence<T>* result = this->EmptyClone();
    result->array.Resize(newSize);
    for (size_t i = startIndex, p = 0; i <= endIndex; ++i, ++p)
        result->array.Set(p, array.Get(i));
    return result;
}

template <typename T>
Sequence<T>* ArraySequence<T>::Concat(const Sequence<T>& other) {
    ArraySequence<T>* result = this->EmptyClone();
    size_t newLen = GetLength() + other.GetLength();
    result->array.Resize(newLen);
    size_t pos = 0;
    for (size_t i = 0; i < GetLength(); ++i)
        result->array.Set(pos++, Get(i));
    for (size_t i = 0; i < other.GetLength(); ++i)
        result->array.Set(pos++, other.Get(i));
    return result;
}

template<typename T>
void ArraySequence<T>::Set(size_t index, T item) {
    array.Set(index, item);
}

template<typename T>
void ArraySequence<T>::Remove(size_t index) {
    array.Remove(index);
}

template<typename T>
void ArraySequence<T>::Clear() {
    array.Clear();
}

template <typename T>
typename Sequence<T>::Iterator ArraySequence<T>::begin() const {
    return typename Sequence<T>::Iterator(std::make_unique<ArraySeqIterator>(array.begin()));
}

template <typename T>
typename Sequence<T>::Iterator ArraySequence<T>::end() const {
    return typename Sequence<T>::Iterator(std::make_unique<ArraySeqIterator>(array.end()));
}

template <typename T>
MutableArraySequence<T>* MutableArraySequence<T>::EmptyClone() const {
    return new MutableArraySequence<T>();
}

template <typename T>
MutableArraySequence<T>* MutableArraySequence<T>::Clone() const {
    return new MutableArraySequence<T>(*this);
}

template <typename T>
MutableArraySequence<T>* MutableArraySequence<T>::Instance() {
    return this;
}

template <typename T>
ImmutableArraySequence<T>* ImmutableArraySequence<T>::EmptyClone() const {
    return new ImmutableArraySequence<T>();
}

template <typename T>
ImmutableArraySequence<T>* ImmutableArraySequence<T>::Clone() const {
    return new ImmutableArraySequence<T>(*this);
}

template <typename T>
ImmutableArraySequence<T>* ImmutableArraySequence<T>::Instance() {
    return this->Clone();
}

template <typename T, typename U>
std::unique_ptr<ArraySequence<U>> Map(const ArraySequence<T>& seq, U (*func)(T)) {
    auto result = std::make_unique<MutableArraySequence<U>>();
    for (auto it = seq.begin(); it != seq.end(); ++it) {
        result->Append(func(*it));
    }
    return result;
}
