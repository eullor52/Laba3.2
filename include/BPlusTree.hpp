#pragma once
#include "ArraySequence.hpp"
#include "IDictionary.hpp"
#include "ListSequence.hpp"
#include "Stack.hpp"
#include "exceptions.h"
#include <memory>

template <typename TKey, typename TValue>
class BPlusTreeSnapshotter;

template <typename TKey, typename TValue>
class BPlusTree : public IDictionary<TKey, TValue> {
private:
    size_t t;

    struct Node {
        std::unique_ptr<Sequence<TKey>> keys;
        std::unique_ptr<Sequence<TValue>> values;
        std::unique_ptr<Sequence<std::shared_ptr<Node>>> children;

        std::shared_ptr<Node> rightBro;
        std::weak_ptr<Node> leftBro;

        Node();
        bool Leaf() const;
        void SetKeyAt(size_t keyIndex, const TKey& key);
        void RemoveKeyFromLeaf(const TKey& key);
        void ConcatLeaf(std::shared_ptr<Node> other);
        void InsertKey(const TKey& key, std::shared_ptr<Node> newChild);
        void InsertAtLeaf(const TKey& key, const TValue& value);
        void RemoveKeyAt(size_t keyIndex);
        void RemoveChildAt(size_t childIndex);
    };
    friend struct Node;
    friend class BPlusTreeSnapshotter<TKey, TValue>;

    std::shared_ptr<Node> root;
    size_t count = 0;

    void Link(std::shared_ptr<Node> newLeaf, const TKey& medianKey, Stack<std::shared_ptr<Node>>& path);
    void FixInternalNode(std::shared_ptr<Node> currentNode, Stack<std::shared_ptr<Node>>& path);
    std::shared_ptr<Node> LeftmostLeaf() const;
    std::shared_ptr<Node> SplitLeaf(std::shared_ptr<Node> node, const TKey& key, const TValue& value);
    std::shared_ptr<Node> SplitNode(std::shared_ptr<Node> node, const TKey& key, std::shared_ptr<Node> newChild, TKey& outMedian);

public:
    BPlusTree(size_t t_val = 2);
    ~BPlusTree();

    class TreeEnumerator {
    private:
        std::shared_ptr<Node> currentNode;
        size_t currentIndex;
    public:
        TreeEnumerator(std::shared_ptr<Node> startNode);
        TreeEnumerator& operator++();
        TValue operator*();
        bool operator!=(const TreeEnumerator& other) const;
    };

    TreeEnumerator begin() const;
    TreeEnumerator end() const;
    std::unique_ptr<Sequence<TValue>> GetRange(const TKey& keyMin, const TKey& keyMax) const;

    TValue Get(const TKey& key) const override;
    bool ContainsKey(const TKey& key) const override;
    void Add(const TKey& key, const TValue& value) override;

    void Remove(const TKey& key) override;
    size_t GetCount() const override;
    size_t GetCapacity() const override;
};

#include "BPlusTree.tpp"