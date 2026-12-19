#pragma once

#include "ArraySequence.hpp"
#include <sstream>
#include <string>
#include <type_traits>

template <typename TKey, typename TValue>
class BPlusTree;

struct BPlusNodeSnapshot {
    bool leaf = false;
    int level = 0;
    MutableArraySequence<std::string> keys;
    MutableArraySequence<std::string> values;
    MutableArraySequence<int> children;
    int left = -1;
    int right = -1;
};

struct BPlusTreeSnapshot {
    std::size_t t = 0;
    std::size_t count = 0;
    int root = -1;
    MutableArraySequence<BPlusNodeSnapshot> nodes;
};

template <typename T>
std::string FormatSnapshotValue(const T& value);

template <typename TKey, typename TValue>
class BPlusTreeSnapshotter {
public:
    static BPlusTreeSnapshot Capture(const BPlusTree<TKey, TValue>& tree);
};

#include "BPlusTreeSnapshot.tpp"
