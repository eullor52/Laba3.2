#pragma once
#include "ArraySequence.hpp"
#include "IDictionary.hpp"
#include "Stack.hpp"
#include "exceptions.h"
#include <memory>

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

        bool Leaf() const;
        void RemoveKeyFromLeaf(const TKey& key);
        void ConcatLeaf(std::shared_ptr<Node> other);
        void InsertKey(const TKey& key, std::shared_ptr<Node> newChild);
        void InsertAtLeaf(const TKey& key, const TValue& value);
        std::shared_ptr<Node> SplitLeaf(const TKey& key, const TValue& value, std::shared_ptr<Node> self);
        void RemoveKeyAt(size_t keyIndex);
        void RemoveChildAt(size_t childIndex);
        std::shared_ptr<Node> SplitNode(const TKey& key, std::shared_ptr<Node> newChild, TKey& outMedian);
    };

    std::shared_ptr<Node> root;

    void Link(std::shared_ptr<Node> newLeaf, const TKey& medianKey, Stack<std::shared_ptr<Node>>& path);
    void FixInternalNode(std::shared_ptr<Node> currentNode, Stack<std::shared_ptr<Node>>& path);

public:
    BPlusTree(size_t t_val = 2);
    ~BPlusTree() = default;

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

    TValue Get(const TKey& key) const override;
    bool ContainsKey(const TKey& key) const override;
    void Add(const TKey& key, const TValue& value) override;
    
    void Remove(const TKey& key) override;
    size_t GetCount() const override;
    size_t GetCapacity() const override;
};

// --- ИМПЛЕМЕНТАЦИЯ ---

// Конструктор BPlusTree
template <typename TKey, typename TValue>
BPlusTree<TKey, TValue>::BPlusTree(size_t t_val) : t(t_val), root(nullptr) {}

// Методы структуры Node
template <typename TKey, typename TValue>
bool BPlusTree<TKey, TValue>::Node::Leaf() const {
    return children.GetLength() == 0;
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Node::RemoveKeyFromLeaf(const TKey& key) {
    size_t keyIndex = 0;
    size_t keysCount = keys.GetLength();
    while (keyIndex < keysCount && key != keys.Get(keyIndex)) {
        ++keyIndex;
    }

    if (keyIndex == keysCount) {
        return;
    }

    MutableArraySequence<TKey> newKeys;
    MutableArraySequence<TValue> newValues;

    auto itKey = keys.begin();
    auto itValue = values.begin();

    for (size_t i = 0; i < keys; ++i) {
        if (i != keyIndex) {
            newKeys.Append(*itKey);
            newKeys.Append(*itValue);
        }
        ++itKey;
        ++itValue;
    }

    keys = newKeys;
    values = newValues;
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Node::ConcatLeaf(std::shared_ptr<Node> other) {
    MutableArraySequence<TKey>* newKeys = keys.Concat(other->keys);
    keys = *newKeys;
    delete newKeys;
    MutableArraySequence<TValue>* newValues = values.Concat(other->values);
    values = *newValues;
    delete newValues;
    rightBro = other->rightBro;
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Node::InsertKey(const TKey& key, std::shared_ptr<Node> newChild) {
    size_t insertIndex = 0;
    size_t keysCount = keys.GetLength();
    while (insertIndex < keysCount && keys.Get(insertIndex) < key) {
        ++insertIndex;
    }
    keys.InsertAt(key, insertIndex);
    children.InsertAt(newChild, insertIndex + 1);
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Node::InsertAtLeaf(const TKey& key, const TValue& value) {
    size_t insertIndex = 0;
    size_t keysCount = keys.GetLength();
    while (insertIndex < keysCount && keys.Get(insertIndex) < key) {
        ++insertIndex;
    }
    keys.InsertAt(key, insertIndex);
    values.InsertAt(value, insertIndex);
}

template <typename TKey, typename TValue>
std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> BPlusTree<TKey, TValue>::Node::SplitLeaf(const TKey& key, const TValue& value, std::shared_ptr<Node> self) {
    InsertAtLeaf(key, value);
    std::shared_ptr<Node> newNode = std::make_shared<Node>();
    
    size_t currentLen = keys.GetLength();
    for (size_t i = t; i < currentLen; ++i) {
        newNode->keys.Append(keys.Get(i));
        newNode->values.Append(values.Get(i));
    }
    
    newNode->rightBro = self->rightBro;
    if (self->rightBro) {
        self->rightBro->leftBro = newNode;
    }
    self->rightBro = newNode;
    newNode->leftBro = self;
    
    auto* tmpKeys = static_cast<MutableArraySequence<TKey>*>(keys.GetSubsequence(0, t - 1));
    keys = *tmpKeys;
    delete tmpKeys;
    
    auto* tmpValues = static_cast<MutableArraySequence<TValue>*>(values.GetSubsequence(0, t - 1));
    values = *tmpValues;
    delete tmpValues;
    
    return newNode;
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Node::RemoveKeyAt(size_t keyIndex) {
    MutableArraySequence<TKey> newKeys;
    size_t keyCount = keys.GetLength();
    if (keyIndex >= keyCount) return;
    auto it = keys.begin();
    for (size_t i = 0; i < keyCount; ++i) {
        if (i != keyIndex) {
            newKeys.Append(*it);
        }
        ++it;
    }
    keys = newKeys;
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Node::RemoveChildAt(size_t childIndex) {
    MutableArraySequence<std::shared_ptr<Node>> newChildren;
    size_t childrenCount = children.GetLength();
    if (childIndex >= childrenCount) return;
    auto it = children.begin();
    for (size_t i = 0; i < childrenCount; ++i) {
        if (i != childIndex) {
            newChildren.Append(*it);
        }
        ++it;
    }
    children = newChildren;
}

template <typename TKey, typename TValue>
std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> BPlusTree<TKey, TValue>::Node::SplitNode(const TKey& key, std::shared_ptr<Node> newChild, TKey& outMedian) {
    InsertKey(key, newChild);
    outMedian = keys.Get(t);
    
    std::shared_ptr<Node> newNode = std::make_shared<Node>();
    
    size_t currentLen = keys.GetLength();
    for (size_t i = t + 1; i < currentLen; ++i) {
        newNode->keys.Append(keys.Get(i));
    }
    size_t childrenLen = children.GetLength();
    for (size_t i = t + 1; i < childrenLen; ++i) {
        newNode->children.Append(children.Get(i));
    }
    
    auto* tmpKeys = static_cast<MutableArraySequence<TKey>*>(keys.GetSubsequence(0, t - 1));
    keys = *tmpKeys;
    delete tmpKeys;
    
    auto* tmpChildren = static_cast<MutableArraySequence<std::shared_ptr<Node>>*>(children.GetSubsequence(0, t));
    children = *tmpChildren;
    delete tmpChildren;
    
    return newNode;
}

// Внутренние методы BPlusTree (Link и FixInternalNode)
template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Link(std::shared_ptr<Node> newLeaf, const TKey& medianKey, Stack<std::shared_ptr<Node>>& path) {
    std::shared_ptr<Node> newNode = newLeaf;
    TKey currentKey = medianKey;
    
    while (true) {
        std::shared_ptr<Node> parent;
        try {
            parent = path.peek();
            path.pop();
        } catch (...) {
            std::shared_ptr<Node> newRoot = std::make_shared<Node>();
            newRoot->keys.Append(currentKey);
            newRoot->children.Append(root);
            newRoot->children.Append(newNode);
            root = newRoot;
            return;
        }

        if (parent->keys.GetLength() < 2 * t - 1) {
            parent->InsertKey(currentKey, newNode);
            return;
        }

        TKey nextMedian;
        std::shared_ptr<Node> rightNode = parent->SplitNode(currentKey, newNode, nextMedian);
        
        currentKey = nextMedian;
        newNode = rightNode;
        
        if (parent == root) {
            std::shared_ptr<Node> newRoot = std::make_shared<Node>();
            newRoot->keys.Append(currentKey);
            newRoot->children.Append(root);
            newRoot->children.Append(newNode);
            root = newRoot;
            return;
        }
    }
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::FixInternalNode(std::shared_ptr<Node> currentNode, Stack<std::shared_ptr<Node>>& path) {
    std::shared_ptr<Node> father;
    try {
        father = path.peek();
        path.pop();
    } catch (...) {
        if (currentNode->children.GetLength() == 1 && currentNode->keys.GetLength() == 0) {
            root = currentNode->children.Get(0);
        }
        return;
    }

    auto it = father->children.begin();
    size_t currentNodeIndex = 0;
    size_t childrenCount  = father->children.GetLength();
    while (*it != currentNode && currentNodeIndex < childrenCount) {
        ++currentNodeIndex;
        ++it;
    }
    if (currentNodeIndex > 0) {
        std::shared_ptr<Node> smallBro = father->children.Get(currentNodeIndex - 1);
        size_t smallBroSize = smallBro->keys.GetLength();
        
        //transfer key if possible
        if (smallBroSize > t - 1) {
            currentNode->keys.Prepend(father->keys.Get(currentNodeIndex - 1));
            father->keys.Set(currentNodeIndex - 1, smallBro->keys.Get(smallBroSize - 1));
            MutableArraySequence<TKey>* newKeys = static_cast<MutableArraySequence<TKey>*>(smallBro->keys.GetSubsequence(0, smallBroSize - 2));
            smallBro->keys = *newKeys;
            delete newKeys;
            currentNode->children.Prepend(smallBro->children.Get(smallBroSize));
            MutableArraySequence<std::shared_ptr<Node>>* newChildren = static_cast<MutableArraySequence<std::shared_ptr<Node>>*>(smallBro->children.GetSubsequence(0, smallBroSize - 1));
            smallBro->children = *newChildren;
            delete newChildren;
            return;
        }
    }
    if (currentNodeIndex < childrenCount - 1) {
        std::shared_ptr<Node> bigBro = father->children.Get(currentNodeIndex + 1);
        size_t bigBroSize = bigBro->keys.GetLength();
        
        //transfer key if possible
        if (bigBroSize > t - 1) {
            currentNode->keys.Append(father->keys.Get(currentNodeIndex));
            father->keys.Set(currentNodeIndex, bigBro->keys.Get(0));
            MutableArraySequence<TKey>* newKeys = static_cast<MutableArraySequence<TKey>*>(bigBro->keys.GetSubsequence(1, bigBroSize - 1));
            bigBro->keys = *newKeys;
            delete newKeys;
            currentNode->children.Append(bigBro->children.Get(0));
            MutableArraySequence<std::shared_ptr<Node>>* newChildren = static_cast<MutableArraySequence<std::shared_ptr<Node>>*>(bigBro->children.GetSubsequence(1, bigBroSize));
            bigBro->children = *newChildren;
            delete newChildren;
            return;
        }
    }
    
    //merge
    if (currentNodeIndex > 0) {
        std::shared_ptr<Node> smallBro = father->children.Get(currentNodeIndex - 1);
        currentNode->keys.Prepend(father->keys.Get(currentNodeIndex - 1));
        MutableArraySequence<TKey>* newKeys = static_cast<MutableArraySequence<TKey>*>(smallBro->keys.Concat(currentNode->keys));
        smallBro->keys = *newKeys;
        delete newKeys;
        MutableArraySequence<std::shared_ptr<Node>>* newChildren = static_cast<MutableArraySequence<std::shared_ptr<Node>>*>(smallBro->children.Concat(currentNode->children));
        smallBro->children = *newChildren;
        delete newChildren;

        father->RemoveKeyAt(currentNodeIndex - 1);
        father->RemoveChildAt(currentNodeIndex);

    } else if (currentNodeIndex < childrenCount - 1) {
        std::shared_ptr<Node> bigBro = father->children.Get(currentNodeIndex + 1);
        currentNode->keys.Append(father->keys.Get(currentNodeIndex));
        MutableArraySequence<TKey>* newKeys = static_cast<MutableArraySequence<TKey>*>(currentNode->keys.Concat(bigBro->keys));
        currentNode->keys = *newKeys;
        delete newKeys;
        MutableArraySequence<std::shared_ptr<Node>>* newChildren = static_cast<MutableArraySequence<std::shared_ptr<Node>>*>(currentNode->children.Concat(bigBro->children));
        currentNode->children = *newChildren;
        delete newChildren;

        father->RemoveKeyAt(currentNodeIndex);
        father->RemoveChildAt(currentNodeIndex + 1);
    }
    if (father->keys.GetLength() < t - 1) {
        FixInternalNode(father, path);
    }
}

// Методы TreeEnumerator
template <typename TKey, typename TValue>
BPlusTree<TKey, TValue>::TreeEnumerator::TreeEnumerator(std::shared_ptr<Node> startNode) : currentNode(startNode), currentIndex(0) {}

template <typename TKey, typename TValue>
typename BPlusTree<TKey, TValue>::TreeEnumerator& BPlusTree<TKey, TValue>::TreeEnumerator::operator++() {
    ++currentIndex;
    if (currentNode && currentIndex >= currentNode->values.GetLength()) {
        currentNode = currentNode->rightBro;
        currentIndex = 0;
    }
    return *this;
}

template <typename TKey, typename TValue>
TValue BPlusTree<TKey, TValue>::TreeEnumerator::operator*() {
    if (!currentNode) throw LogicErrorException("Итератор вне границ");
    return currentNode->values.Get(currentIndex);
}

template <typename TKey, typename TValue>
bool BPlusTree<TKey, TValue>::TreeEnumerator::operator!=(const TreeEnumerator& other) const {
    return currentNode != other.currentNode || currentIndex != other.currentIndex;
}

// Публичные методы интерфейса
template <typename TKey, typename TValue>
TValue BPlusTree<TKey, TValue>::Get(const TKey& key) const {
    if (!root) throw LogicErrorException("Дерево пусто");
    
    std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> currentNode = root;
    while (!currentNode->Leaf()) {
        size_t childIndex = 0;
        while (childIndex < currentNode->keys.GetLength() && currentNode->keys.Get(childIndex) <= key) {
            ++childIndex;
        }
        currentNode = currentNode->children.Get(childIndex);
    }
    
    size_t valueIndex = 0;
    while (valueIndex < currentNode->keys.GetLength() && currentNode->keys.Get(valueIndex) < key) {
        ++valueIndex;
    }
    
    if (valueIndex < currentNode->keys.GetLength() && currentNode->keys.Get(valueIndex) == key) {
        return currentNode->values.Get(valueIndex);
    } else {
        throw LogicErrorException("Ключа нет в дереве.");
    }
}

template <typename TKey, typename TValue>
bool BPlusTree<TKey, TValue>::ContainsKey(const TKey& key) const {
    if (!root) return false;
    
    std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> currentNode = root;
    while (!currentNode->Leaf()) {
        size_t childIndex = 0;
        while (childIndex < currentNode->keys.GetLength() && currentNode->keys.Get(childIndex) <= key) {
            ++childIndex;
        }
        currentNode = currentNode->children.Get(childIndex);
    }
    
    for (size_t i = 0; i < currentNode->keys.GetLength(); ++i) {
        if (currentNode->keys.Get(i) == key) {
            return true;
        } else if (currentNode->keys.Get(i) > key) {
            return false;
        }
    }
    return false;
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Add(const TKey& key, const TValue& value) {
    if (!root) {
        root = std::make_shared<typename BPlusTree<TKey, TValue>::Node>();
        root->keys.Append(key);
        root->values.Append(value);
        return;
    }

    std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> currentNode = root;
    Stack<std::shared_ptr<typename BPlusTree<TKey, TValue>::Node>> path;
    
    while (!currentNode->Leaf()) {
        path.push(currentNode);
        size_t childIndex = 0;
        while (childIndex < currentNode->keys.GetLength() && currentNode->keys.Get(childIndex) <= key) {
            ++childIndex;
        }
        currentNode = currentNode->children.Get(childIndex);
    }
    
    for (size_t i = 0; i < currentNode->keys.GetLength(); ++i) {
        if (currentNode->keys.Get(i) == key) {
            throw LogicErrorException("Добавляемый ключ уже есть в дереве");
        }
    }
    
    if (currentNode->keys.GetLength() >= 2 * t - 1) {
        std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> newNode = currentNode->SplitLeaf(key, value, currentNode);
        TKey median = newNode->keys.Get(0);
        Link(newNode, median, path);
    } else {
        currentNode->InsertAtLeaf(key, value);
    }
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Remove(const TKey& key) {
    Stack<std::shared_ptr<typename BPlusTree<TKey, TValue>::Node>> path;
    std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> currentNode = root;
    while (!currentNode->Leaf()) {
        path.push(currentNode);
        size_t childIndex = 0;
        while (childIndex < currentNode->keys.GetLength() && currentNode->keys.Get(childIndex) <= key) {
            ++childIndex;
        }
        currentNode = currentNode->children.Get(childIndex);
    }

    size_t keyIndex = 0;
    size_t leafSize = currentNode->keys.GetLength();
    while (keyIndex < leafSize && currentNode->keys.Get(keyIndex) < key) {
        ++keyIndex;
    }

    if (keyIndex >= leafSize || currentNode->keys.Get(keyIndex) != key) {
        throw LogicErrorException("Ключ не найден");
    }
    
    if (currentNode->keys.GetLength() >= t || currentNode == root) {
        currentNode->RemoveKeyFromLeaf(key);
    } else if (currentNode->rightBro && currentNode->rightBro->keys.GetLength() > t - 1) {
        currentNode->RemoveKeyFromLeaf(key);

        size_t rightBroSize = currentNode->rightBro->keys.GetLength();

        currentNode->keys.Append(currentNode->rightBro->keys.Get(0));
        Sequence<TKey>* tmpKeys = currentNode->rightBro->keys.GetSubsequence(1, rightBroSize - 1);
        currentNode->rightBro->keys = *static_cast<MutableArraySequence<TKey>*>(tmpKeys);
        delete tmpKeys;

        currentNode->values.Append(currentNode->rightBro->values.Get(0));
        Sequence<TValue>* tmpValues = currentNode->rightBro->values.GetSubsequence(1, rightBroSize - 1);
        currentNode->rightBro->values = *static_cast<MutableArraySequence<TValue>*>(tmpValues);
        delete tmpValues;

        std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> father = path.peek();
        size_t separateKeyIndex = 0;
        while (separateKeyIndex < father->keys.GetLength() && father->children.Get(separateKeyIndex) != currentNode) {
            ++separateKeyIndex;
        }
        father->keys.Set(separateKeyIndex, currentNode->rightBro->keys.Get(0));

    } else if (currentNode->leftBro.lock() && currentNode->leftBro.lock()->keys.GetLength() > t - 1) {
        currentNode->RemoveKeyFromLeaf(key);

        auto leftBro = currentNode->leftBro.lock();
        size_t leftBroSize = leftBro->keys.GetLength();

        currentNode->keys.Prepend(leftBro->keys.Get(leftBroSize - 1));
        Sequence<TKey>* tmpKeys = leftBro->keys.GetSubsequence(0, leftBroSize - 2);
        leftBro->keys = *static_cast<MutableArraySequence<TKey>*>(tmpKeys);
        delete tmpKeys;

        currentNode->values.Prepend(leftBro->values.Get(leftBroSize - 1));
        Sequence<TValue>* tmpValues = leftBro->values.GetSubsequence(0, leftBroSize - 2);
        leftBro->values = *static_cast<MutableArraySequence<TValue>*>(tmpValues);
        delete tmpValues;

        std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> father = path.peek();
        size_t separateKeyIndex = 0;
        while (separateKeyIndex < father->keys.GetLength() && father->children.Get(separateKeyIndex) != leftBro) {
            ++separateKeyIndex;
        }
        father->keys.Set(separateKeyIndex, currentNode->keys.Get(0));

    } else {
        std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> father = path.peek();
        
        size_t currentChildIndex = 0;
        size_t fatherChildrenCount = father->children.GetLength();
        while (currentChildIndex < fatherChildrenCount && father->children.Get(currentChildIndex) != currentNode) {
            ++currentChildIndex;
        }

        if (currentChildIndex < fatherChildrenCount - 1) { 
            std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> rightBro = father->children.Get(currentChildIndex + 1);
            for (size_t i = 0; i < rightBro->keys.GetLength(); ++i) {
                currentNode->keys.Append(rightBro->keys.Get(i));
                currentNode->values.Append(rightBro->values.Get(i));
            }
            currentNode->rightBro = rightBro->rightBro;
            if (currentNode->rightBro) currentNode->rightBro->leftBro = currentNode;
            
            father->RemoveKeyAt(currentChildIndex);
            father->RemoveChildAt(currentChildIndex + 1);
            
        } else if (currentChildIndex > 0) { 
            std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> leftBro = father->children.Get(currentChildIndex - 1);
            for (size_t i = 0; i < currentNode->keys.GetLength(); ++i) {
                leftBro->keys.Append(currentNode->keys.Get(i));
                leftBro->values.Append(currentNode->values.Get(i));
            }
            leftBro->rightBro = currentNode->rightBro;
            if (leftBro->rightBro) leftBro->rightBro->leftBro = leftBro;

            father->RemoveKeyAt(currentChildIndex - 1);
            father->RemoveChildAt(currentChildIndex);
        }

        if (father->keys.GetLength() < t - 1) {
            path.pop();
            FixInternalNode(father, path);
        }
    }
}

template <typename TKey, typename TValue>
size_t BPlusTree<TKey, TValue>::GetCapacity() const {
    throw LogicErrorException("no capacity in BPlusTree");
}

template <typename TKey, typename TValue>
size_t BPlusTree<TKey, TValue>::GetCount() const {
    throw LogicErrorException("no size in BPlusTree");
}