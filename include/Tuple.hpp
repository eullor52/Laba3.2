#pragma once
#include <cstddef>
#include <ostream>

template <typename... Types>
struct Tuple;

template <>
struct Tuple<> {};

template <typename Head, typename... Tail>
struct Tuple<Head, Tail...> : Tuple<Tail...> {
    Head value{};

    Tuple() = default;
    Tuple(Head v, Tail... tail) : Tuple<Tail...>(tail...), value(v) {}
};

template <std::size_t Index, typename T>
struct TupleElement;

template <typename Head, typename... Tail>
struct TupleElement<0, Tuple<Head, Tail...>> {
    using type = Head;
    using TupleBase = Tuple<Head, Tail...>;
};

template <std::size_t Index, typename Head, typename... Tail>
struct TupleElement<Index, Tuple<Head, Tail...>> {
    using type = typename TupleElement<Index - 1, Tuple<Tail...>>::type;
    using TupleBase = typename TupleElement<Index - 1, Tuple<Tail...>>::TupleBase;
};

template <std::size_t Index, typename... Types>
typename TupleElement<Index, Tuple<Types...>>::type& get(Tuple<Types...>& tuple) {
    using TargetBase = typename TupleElement<Index, Tuple<Types...>>::TupleBase;
    return static_cast<TargetBase&>(tuple).value;
}

template <std::size_t Index, typename... Types>
const typename TupleElement<Index, Tuple<Types...>>::type& get(const Tuple<Types...>& tuple) {
    using TargetBase = typename TupleElement<Index, Tuple<Types...>>::TupleBase;
    return static_cast<const TargetBase&>(tuple).value;
}

inline bool operator==(const Tuple<>&, const Tuple<>&) { return true; }
inline bool operator<(const Tuple<>&, const Tuple<>&) { return false; }

template <typename Head, typename... Tail>
bool operator==(const Tuple<Head, Tail...>& lhs, const Tuple<Head, Tail...>& rhs) {
    if (!(lhs.value == rhs.value)) return false;
    return static_cast<const Tuple<Tail...>&>(lhs) == static_cast<const Tuple<Tail...>&>(rhs);
}

template <typename Head, typename... Tail>
bool operator<(const Tuple<Head, Tail...>& lhs, const Tuple<Head, Tail...>& rhs) {
    if (lhs.value < rhs.value) return true;
    if (rhs.value < lhs.value) return false;
    return static_cast<const Tuple<Tail...>&>(lhs) < static_cast<const Tuple<Tail...>&>(rhs);
}

template <typename... Types>
bool operator!=(const Tuple<Types...>& lhs, const Tuple<Types...>& rhs) { return !(lhs == rhs); }

template <typename... Types>
bool operator>(const Tuple<Types...>& lhs, const Tuple<Types...>& rhs) { return rhs < lhs; }

template <typename... Types>
bool operator<=(const Tuple<Types...>& lhs, const Tuple<Types...>& rhs) { return !(rhs < lhs); }

template <typename... Types>
bool operator>=(const Tuple<Types...>& lhs, const Tuple<Types...>& rhs) { return !(lhs < rhs); }

inline void writeTupleItems(std::ostream&, const Tuple<>&) {}

template <typename Head, typename... Tail>
void writeTupleItems(std::ostream& os, const Tuple<Head, Tail...>& tuple) {
    os << tuple.value;
    if constexpr (sizeof...(Tail) > 0) {
        os << ", ";
        writeTupleItems(os, static_cast<const Tuple<Tail...>&>(tuple));
    }
}

inline std::ostream& operator<<(std::ostream& os, const Tuple<>&) {
    return os << "()";
}

template <typename Head, typename... Tail>
std::ostream& operator<<(std::ostream& os, const Tuple<Head, Tail...>& tuple) {
    os << '(';
    writeTupleItems(os, tuple);
    os << ')';
    return os;
}