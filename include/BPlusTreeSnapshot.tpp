#pragma once

template <typename T>
std::string FormatSnapshotValue(const T& value) {
    if constexpr (std::is_same_v<T, std::string>) {
        return value;
    } else if constexpr (std::is_arithmetic_v<T>) {
        return std::to_string(value);
    } else {
        std::ostringstream out;
        out << value;
        return out.str();
    }
}

#include "BPlusTreeSnapshot.hpp"
#include <map>
#include <vector>

template <typename TKey, typename TValue>
BPlusTreeSnapshot BPlusTreeSnapshotter<TKey, TValue>::Capture(const BPlusTree<TKey, TValue>& tree) {
    BPlusTreeSnapshot shot;
    shot.t = tree.t;
    shot.count = tree.count;
    if (!tree.root) {
        return shot;
    }

    using Node = typename BPlusTree<TKey, TValue>::Node;
    std::vector<std::shared_ptr<Node>> order;
    std::vector<int> levels;
    std::map<const Node*, int> ids;

    order.push_back(tree.root);
    levels.push_back(0);
    ids[tree.root.get()] = 0;

    for (std::size_t i = 0; i < order.size(); ++i) {
        std::shared_ptr<Node> node = order[i];
        if (!node || node->Leaf()) {
            continue;
        }
        const std::size_t childCount = node->children->GetLength();
        for (std::size_t c = 0; c < childCount; ++c) {
            auto child = node->children->Get(c);
            if (!child || ids.find(child.get()) != ids.end()) {
                continue;
            }
            ids[child.get()] = static_cast<int>(order.size());
            order.push_back(child);
            levels.push_back(levels[i] + 1);
        }
    }

    auto nodeId = [&](const std::shared_ptr<Node>& node) -> int {
        if (!node) {
            return -1;
        }
        auto it = ids.find(node.get());
        if (it == ids.end()) {
            return -1;
        }
        return it->second;
    };

    shot.root = 0;
    for (std::size_t i = 0; i < order.size(); ++i) {
        std::shared_ptr<Node> node = order[i];
        BPlusNodeSnapshot item;
        item.leaf = node->Leaf();
        item.level = levels[i];
        for (std::size_t k = 0; k < node->keys->GetLength(); ++k) {
            item.keys.Append(FormatSnapshotValue(node->keys->Get(k)));
        }
        if (item.leaf) {
            for (std::size_t v = 0; v < node->values->GetLength(); ++v) {
                item.values.Append(FormatSnapshotValue(node->values->Get(v)));
            }
        }
        for (std::size_t c = 0; c < node->children->GetLength(); ++c) {
            item.children.Append(nodeId(node->children->Get(c)));
        }
        item.right = nodeId(node->rightBro);
        item.left = nodeId(node->leftBro.lock());
        shot.nodes.Append(item);
    }
    return shot;
}
