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
    Tuple(Head v, Tail... tail);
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
typename TupleElement<Index, Tuple<Types...>>::type& get(Tuple<Types...>& tuple);

template <std::size_t Index, typename... Types>
const typename TupleElement<Index, Tuple<Types...>>::type& get(const Tuple<Types...>& tuple);

bool operator==(const Tuple<>&, const Tuple<>&);
bool operator<(const Tuple<>&, const Tuple<>&);

template <typename Head, typename... Tail>
bool operator==(const Tuple<Head, Tail...>& lhs, const Tuple<Head, Tail...>& rhs);

template <typename Head, typename... Tail>
bool operator<(const Tuple<Head, Tail...>& lhs, const Tuple<Head, Tail...>& rhs);

template <typename... Types>
bool operator!=(const Tuple<Types...>& lhs, const Tuple<Types...>& rhs);

template <typename... Types>
bool operator>(const Tuple<Types...>& lhs, const Tuple<Types...>& rhs);

template <typename... Types>
bool operator<=(const Tuple<Types...>& lhs, const Tuple<Types...>& rhs);

template <typename... Types>
bool operator>=(const Tuple<Types...>& lhs, const Tuple<Types...>& rhs);

void writeTupleItems(std::ostream&, const Tuple<>&);

template <typename Head, typename... Tail>
void writeTupleItems(std::ostream& os, const Tuple<Head, Tail...>& tuple);

std::ostream& operator<<(std::ostream& os, const Tuple<>&);

template <typename Head, typename... Tail>
std::ostream& operator<<(std::ostream& os, const Tuple<Head, Tail...>& tuple);

#include "Tuple.tpp"
