#pragma once

template <typename T>
Sequence<T>::Iterator::Iterator(std::unique_ptr<IEnumerator> p) : impl(std::move(p)) {}

template <typename T>
Sequence<T>::Iterator::Iterator(const Iterator& other)
    : impl(other.impl ? other.impl->clone() : nullptr) {}

template <typename T>
typename Sequence<T>::Iterator& Sequence<T>::Iterator::operator=(const Iterator& other) {
    if (this != &other) {
        impl = other.impl ? other.impl->clone() : nullptr;
    }
    return *this;
}

template <typename T>
T& Sequence<T>::Iterator::operator*() const {
    return **impl;
}

template <typename T>
typename Sequence<T>::Iterator& Sequence<T>::Iterator::operator++() {
    ++(*impl);
    return *this;
}

template <typename T>
bool Sequence<T>::Iterator::operator!=(const Iterator& other) const {
    if (!impl && !other.impl) return false;
    if (!impl || !other.impl) return true;
    return !impl->equals(*other.impl);
}

template <typename T>
bool Sequence<T>::Iterator::operator==(const Iterator& other) const {
    return !(*this != other);
}

template <typename T>
size_t Sequence<T>::GetCount() const {
    return GetLength();
}

template <typename T>
T Sequence<T>::operator[](size_t index) const {
    return Get(index);
}
