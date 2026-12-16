#pragma once

#include <any>
#include <cstddef>
#include <sstream>
#include <stdexcept>

#include "../include/exceptions.h"

template <typename T>
TypedDataManager<T>::TypedDataManager(const LinkedList<KeyBlock<T>> &d,
    const std::function<std::string(T)> &f, const std::function<T()> &g)
    : dict(d), data(std::make_unique<MutableArraySequence<T>>()), formatter(f), generator(g) {
    if (dict.GetLength() == 0) {
        throw InvalidArgumentException("Список ключей пуст");
    }
    if (!formatter) {
        throw InvalidArgumentException("Не задан форматтер");
    }
    if (!generator) {
        throw InvalidArgumentException("Не задан генератор");
    }
}

template <typename T>
KeyBlock<T> TypedDataManager<T>::ActiveKey() const {
    return dict.Get(active);
}

template <typename T>
MutableArraySequence<T>& TypedDataManager<T>::Data() {
    return static_cast<MutableArraySequence<T>&>(*data);
}

template <typename T>
const MutableArraySequence<T>& TypedDataManager<T>::Data() const {
    return static_cast<const MutableArraySequence<T>&>(*data);
}

template <typename T>
void TypedDataManager<T>::BuildIndex(std::size_t t) {
    auto key = ActiveKey();
    if (!key.makeIndex || !key.extractKey) {
        throw LogicErrorException("Ключ не задан");
    }
    lastT = t;
    index = key.makeIndex(t);
    for (std::size_t i = 0; i < data->GetLength(); ++i) {
        index->Insert(key.extractKey(data->Get(i)), i);
    }
}

template <typename T>
void TypedDataManager<T>::Add(const std::any &value) {
    T item;
    try {
        item = std::any_cast<T>(value);
    } catch (const std::bad_any_cast&) {
        throw LogicErrorException("Неверный тип значения");
    }

    Data().Append(item);
    if (index) {
        try {
            index->Insert(ActiveKey().extractKey(item), data->GetLength() - 1);
        } catch (...) {
            Data().Remove(data->GetLength() - 1);
            throw;
        }
    }
}

template <typename T>
std::size_t TypedDataManager<T>::FindPosition(const std::any &key) const {
    if (index) {
        return index->GetIndex(key);
    }

    auto matcher = ActiveKey().matchesKey;
    if (!matcher) {
        throw LogicErrorException("Ключ не задан");
    }
    for (std::size_t i = 0; i < data->GetLength(); ++i) {
        if (matcher(data->Get(i), key)) {
            return i;
        }
    }
    throw LogicErrorException("Ключ не найден");
}

template <typename T>
void TypedDataManager<T>::Remove(const std::any &key) {
    const std::size_t position = FindPosition(key);
    Data().Remove(position);
    if (index) {
        BuildIndex(lastT);
    }
}

template <typename T>
std::string TypedDataManager<T>::GetFormatted(const std::any &key) const {
    const std::size_t position = FindPosition(key);
    return formatter(data->Get(position));
}

template <typename T>
std::string TypedDataManager<T>::GetFormattedRange(const std::any &start, const std::any &end) const {
    std::ostringstream out;
    bool any = false;

    if (index) {
        const auto indices = index->GetRange(start, end);
        for (std::size_t i = 0; i < indices.GetLength(); ++i) {
            if (any) {
                out << '\n';
            }
            out << formatter(data->Get(indices.Get(i)));
            any = true;
        }
    } else {
        auto inRange = ActiveKey().inRange;
        if (!inRange) {
            throw LogicErrorException("Ключ не задан");
        }
        for (std::size_t i = 0; i < data->GetLength(); ++i) {
            const T item = data->Get(i);
            if (!inRange(item, start, end)) {
                continue;
            }
            if (any) {
                out << '\n';
            }
            out << formatter(item);
            any = true;
        }
    }

    if (!any) {
        return "(пусто)";
    }
    return out.str();
}

template <typename T>
std::string TypedDataManager<T>::FormatArray() const {
    if (data->GetLength() == 0) {
        return "(пусто)";
    }
    std::ostringstream out;
    for (std::size_t i = 0; i < data->GetLength(); ++i) {
        if (i != 0) {
            out << '\n';
        }
        out << '[' << i << "] " << formatter(data->Get(i));
    }
    return out.str();
}

template <typename T>
std::size_t TypedDataManager<T>::GetCount() const {
    return data->GetLength();
}

template <typename T>
bool TypedDataManager<T>::IsIndexBuilt() const {
    return index != nullptr;
}

template <typename T>
void TypedDataManager<T>::Generate(std::size_t count) {
    Clean();
    for (std::size_t i = 0; i < count; ++i) {
        Data().Append(generator());
    }
}

template <typename T>
void TypedDataManager<T>::Clean() {
    Data().Clear();
    index.reset();
}

template <typename T>
void TypedDataManager<T>::SetActiveKey(std::size_t keyIndex) {
    if (keyIndex >= dict.GetLength()) {
        throw OutOfRangeException("Неверный индекс ключа");
    }
    active = keyIndex;
    index.reset();
}

template <typename T>
BPlusTreeSnapshot TypedDataManager<T>::GetIndexSnapshot() const {
    if (!index) {
        return {};
    }
    return index->GetSnapshot();
}
