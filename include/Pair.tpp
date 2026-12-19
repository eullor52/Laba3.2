#pragma once

template <typename T1, typename T2>
Pair<T1, T2>::Pair(const T1& firstValue, const T2& secondValue) : first(firstValue), second(secondValue) {}

template <typename T1, typename T2>
Pair<T1, T2>::Pair(T1&& firstValue, T2&& secondValue) : first(std::move(firstValue)), second(std::move(secondValue)) {}

template <typename T1, typename T2>
bool Pair<T1, T2>::operator==(const Pair& other) const {
    return first == other.first && second == other.second;
}

template <typename T1, typename T2>
bool Pair<T1, T2>::operator!=(const Pair& other) const {
    return !(*this == other);
}
