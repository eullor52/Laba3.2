#pragma once

#include <any>
#include <stdexcept>

#include "../include/exceptions.h"

template <typename T>
TypedIndexController<T>::TypedIndexController(std::size_t t)
    : dictionary(std::make_unique<BPlusTree<T, std::size_t>>(t)) {}

template <typename T>
std::size_t TypedIndexController<T>::GetIndex(const std::any &key) const {
    try {
        return dictionary->Get(std::any_cast<T>(key));
    } catch (const std::bad_any_cast&) {
        throw LogicErrorException("Неверный тип ключа");
    }
}

template <typename T>
std::unique_ptr<Sequence<std::size_t>> TypedIndexController<T>::GetRange(const std::any &start, const std::any &end) const {
    try {
        return dictionary->GetRange(std::any_cast<T>(start), std::any_cast<T>(end));
    } catch (const std::bad_any_cast&) {
        throw LogicErrorException("Неверный тип ключа");
    }
}

template <typename T>
void TypedIndexController<T>::Insert(const std::any &key, std::size_t index) {
    try {
        dictionary->Add(std::any_cast<T>(key), index);
    } catch (const std::bad_any_cast&) {
        throw LogicErrorException("Неверный тип ключа");
    }
}

template <typename T>
void TypedIndexController<T>::Remove(const std::any &key) {
    try {
        dictionary->Remove(std::any_cast<T>(key));
    } catch (const std::bad_any_cast&) {
        throw LogicErrorException("Неверный тип ключа");
    }
}

template <typename T>
BPlusTreeSnapshot TypedIndexController<T>::GetSnapshot() const {
    return BPlusTreeSnapshotter<T, std::size_t>::Capture(*dictionary);
}
