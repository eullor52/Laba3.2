#pragma once
#include "ArraySequence.hpp"
#include "IDictionary.hpp"
#include <exceptions.h>
#include "Stack.hpp"

template <typename TKey, typename TValue>
class BPlusTree : public IDictionary<TKey, TValue> {
private:
    size_t t;

    struct Node {
        MutableArraySequence<TKey> keys;
        MutableArraySequence<TValue> values;
        MutableArraySequence<std::shared_ptr<Node>> children;
        std::shared_ptr<Node> rightBro;
        std::weak_ptr<Node> leftBro;

        bool Leaf() const {
            return children->GetLength() == 0;
        }

        void InsertKey(const TKey& key, std::shared_ptr<Node> newChild) {
            size_t insertIndex = 0;
            size_t keysCount = keys.GetLength();
            while (keys.Get(insertIndex) < key && insertIndex < keysCount) {
                ++insertIndex;
            }
            keys.InsertAt(insertIndex, key);
            children.InsertAt(insertIndex + 1, newChild);
        }

        void InsertAtLeaf(const TKey& key, const TValue& value) {
            size_t insertIndex = 0;
            size_t keysCount = keys.GetLength();
            while (keys.Get(insertIndex) < key && insertIndex < keysCount) {
                ++insertIndex;
            }
            keys.InsertAt(insertIndex, key);
            values.InsertAt(insertIndex, value);
        }

        std::shared_ptr<Node> SplitLeaf(const TKey& key, const TValue& value) {
            InsertAtLeaf(key, value);
            std::shared_ptr<Node> newNode = std::make_shared<Node>();
            for (size_t i = 0; i < t; ++i) {
                newNode->keys.Append(keys.Get(i));
                newNode->values.Append(values.Get(i));
                newNode->leftBro = leftBro;
                newNode->rightBro = std::shared_ptr<Node>(this);
                leftBro = static_cast<std::weak_ptr<Node>>(newNode);
            }
            Sequence<TKey>* tmpKeys = keys.GetSubsequence(t, 2*t);
            keys = *tmpKeys;
            delete tmpKeys;

            Sequence<TValue>* tmpValues = values.GetSubsequence(t, 2*t);
            values = *tmpValues;
            delete tmpValues;
            return newNode;
        }

        std::shared_ptr<Node> SplitNode(const TKey& key, std::shared_ptr<Node> newChild) {
            
        }
    };

    std::shared_ptr<Node> root;

    void Link(std::shared_ptr<Node> newLeaf, const TKey& key, Stack<std::shared_ptr<Node>> path) {
        std::shared_ptr<Node> newNode = newLeaf;
        TKey newKey = key;
        while (path.peek()->keys.GetLength() >= 2*t - 1) {
            std::shared_ptr<Node> currentNode = path.peek();
            if (currentNode == root) {
                std::shared_ptr<Node> newRoot = std::make_shared<Node>();
                path.push(newRoot);
                root = newRoot;
            }
            currentNode->InsertKey(newKey, newNode);
            std::shared_ptr<Node> rightNode = std::make_shared();
            for (size_t i = t + 1; i < 2*t; ++i) {
                rightNode->keys.Append(keys.Get(i));
                rightNode->children.Append(keys.Get(i));
            }
            rightNode->children.Append(children.Get(2*t));
            keys.GetSubsequence(0, t);
            children.GetSubsequence(0, t + 1);
            path.pop();
            newKey = rightNode.get(0);
            newNode = rightNode;
        }
        path.peek()->InsertKey(newKey, newNode);
    }

public:
    BPlusTree() = default;
    ~BPlusTree() = default;

    class TreeEnumerator {
        private:
            auto listIter;
            Node* currentNode;
        public:
            TreeEnumerator& operator++() {
                ++listIter;
                if (listIter == currentNode->values.end()) {
                    currentNode = currentNode->rightBro;
                    listIter = currentNode->values.begin();
                }
                return *this;
            }

            
    };

    const TValue& Get(const TKey& key) const override;
    bool ContainsKey(const TKey& key) const override;

    void Add(const TKey& key, const TValue& value) override;
    void Remove(const TKey& key) override;

    size_t GetCount() const override;
    size_t GetCapacity() const override;
};

template <typename TKey, typename TValue>
const TValue& BPlusTree<TKey, TValue>::Get(const TKey& key) const {
    std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> currentNode = root;
    while (!currentNode->Leaf()) {
        size_t childIndex = 0;
        while (childIndex < currentNode->keys.GetLength() && currentNode->keys.Get(childIndex) <= key) {
            ++childIndex;
        }
        currentNode = currentNode->children.Get(childIndex);
    }
    size_t valueIndex = 0;
    while (key > currentNode->keys.Get(valueIndex)) {
        ++valueIndex;
    }
    if (key == currentNode->keys.Get(valueIndex)) {
        return currentNode->values.Get(valueIndex);
    } else {
        throw LogicErrorException("Ключа нет в дереве.");
    }
}

template <typename TKey, typename TValue>
bool BPlusTree<TKey, TValue>::ContainsKey(const TKey& key) const {
    std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> currentNode = root;
    while (!currentNode->Leaf()) {
        size_t childIndex = 0;
        while (currentNode->keys.Get(childIndex) <= key) {
            ++childIndex;
            if (currentNode->keys.Get(childIndex) == key) {
                return true;
            }
        }
        currentNode = currentNode->children.Get(childIndex);
    }
    for (auto it : *currentNode->keys) {
        if (it == key) {
            return true;
        } else if (it > key) {
            return false;
        }
    }
    return false;
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Add(const TKey& key, const TValue& value) {
    std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> currentNode = root;
    Stack<std::shared_ptr<typename BPlusTree<Tkey, TValue>::Node>> path;
    while (!currentNode->Leaf()) {
        path.push(currentNode);
        size_t childIndex = 0;
        while (currentNode->keys.Get(childIndex) < key) {
            ++childIndex;
        }
        if (key == currentNode->keys.Get(childIndex)) {
            throw LogicErrorException("Добавляемый ключ уже есть в дереве");
        }
        currentNode = currentNode->keys.Get(childIndex);
    }
    if (currentNode->keys.GetLength() == 2*t - 1) {
        std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> newNode = currentNode->SplitLeaf(key, value);
        TKey median = currentNode->keys.Get(0);
        Link(newNode, currentNode, median, path);
    } else {
        currentNode->InsertAtLeaf(key, value);
    }
}