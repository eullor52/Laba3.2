#pragma once
#include <ctype.h>

template <typename ...Types>
struct Tuple;

template <>
struct Tuple<> {};

template <typename Head, typename ...Tail>
struct Tuple<Head, Tail...> {
    Head value;

    Tuple(Head v, Tail ... tail) : Tuple<Tail...>(tail...), value(v) {};
};

template <size_t Index, typename T>
struct TupleElement;

template <typename Head, typename ...Tail>
struct TupleElement<0, Tuple<Head, Tail...>> {
    using type = Head;
    using TupleBase = Tuple<Head, Tail...>;
};

template <size_t Index, typename Head, typename ...Types>
struct TupleElement<Index, Tuple<Head, Types...>> {
    using type = typename TupleElement<Index - 1, Tail...>::type;
    using TupleBase = typename TupleElement<Index - 1, Tail...>::type;
};

template <size_t Index, typename ...Types>
typename TupleElement<Index, Tuple<Types ...>>::type& get(Tuple<Types ... >& tuple) {
    using TargetBase = typename TupleElement<Index, Tuple<Types...>>::TupleBase;
    return static_cast<TargetBase&>(tuple).value; 
}

inline bool operator==(const Tuple<>& lhs, const Tuple<>& rhs) {
    return true;
}

inline bool operator<(const Tuple<>& lhs, const Tuple<>& rhs) {
    return false;
}

template <typename Head, typename ...Tail>
inline bool operator==(const Tuple<Head, Tail...>& lhs, const Tuple<Head, Tail...>& rhs) {
    if (lhs.value != rhs.value) {
        return false;
    }

    return static_cast<const Tuple<Tail...>&>(lhs) == static_cast<const Tuple<Tail...>&>(rhs);
}

template <typename Head, typename ...Tail>
inline bool operator<(const Tuple<Head, Tail...>& lhs, const Tuple<Head, Tail...>& rhs) {
    if (!(lhs < rhs)) {
        return false;
    }

    return static_cast<const Tuple<Tail...>&>(lhs) < static_cast<const Tuple<Tail...>&>(rhs);
}

template <typename ...Types>
inline bool operator!=(const Tuple<Types...>& lhs, const Tuple<Types...>& rhs) {
    return !(lhs == rhs);
}

template <typename ...Types>
inline bool operator>(const Tuple<Types...>& lhs, const Tuple<Types...>& rhs) {
    return rhs < lhs;
}