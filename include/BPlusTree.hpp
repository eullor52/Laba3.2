#pragma once
#include "ArraySequence.hpp"
#include "IDictionary.hpp"
#include "Stack.hpp"
#include <exceptions.h>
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

        bool Leaf() const {
            return children.GetLength() == 0;
        }

        void RemoveKey(const TKey& key) {
            size_t keyIndex = 0;
            size_t keysLength = keys.GetLength();
            while (keyIndex < keysLength && key != keys.Get(keyIndex)) {
                ++keyIndex;
            }
            MutableArraySequence<TKey> newKeys;
            auto it = keys.begin();
            for (size_t i = 0; i < keyIndex; ++i) {
                newKeys.Append(*it);
                ++it;
            }
            ++it;
            for (size_t i = keyIndex + 1; i < keysLength; ++i) {
                newKeys.Append(*it);
                ++it;
            }
            keys = newKeys;
        }

        void InsertKey(const TKey& key, std::shared_ptr<Node> newChild) {
            size_t insertIndex = 0;
            size_t keysCount = keys.GetLength();
            while (insertIndex < keysCount && keys.Get(insertIndex) < key) {
                ++insertIndex;
            }
            keys.InsertAt(key, insertIndex);
            children.InsertAt(newChild, insertIndex + 1);
        }

        void InsertAtLeaf(const TKey& key, const TValue& value) {
            size_t insertIndex = 0;
            size_t keysCount = keys.GetLength();
            while (insertIndex < keysCount && keys.Get(insertIndex) < key) {
                ++insertIndex;
            }
            keys.InsertAt(key, insertIndex);
            values.InsertAt(value, insertIndex);
        }

        std::shared_ptr<Node> SplitLeaf(const TKey& key, const TValue& value, std::shared_ptr<Node> self) {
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

        std::shared_ptr<Node> SplitNode(const TKey& key, std::shared_ptr<Node> newChild, TKey& outMedian) {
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
    };

    std::shared_ptr<Node> root;

    void Link(std::shared_ptr<Node> newLeaf, const TKey& medianKey, Stack<std::shared_ptr<Node>>& path) {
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

public:
    explicit BPlusTree(size_t t_val = 2) : t(t_val), root(nullptr) {}
    ~BPlusTree() = default;

    class TreeEnumerator {
    private:
        std::shared_ptr<Node> currentNode;
        size_t currentIndex;
    public:
        TreeEnumerator(std::shared_ptr<Node> startNode) : currentNode(startNode), currentIndex(0) {}
        
        TreeEnumerator& operator++() {
            ++currentIndex;
            if (currentNode && currentIndex >= currentNode->values.GetLength()) {
                currentNode = currentNode->rightBro;
                currentIndex = 0;
            }
            return *this;
        }
        
        TValue operator*() {
            if (!currentNode) throw LogicErrorException("Итератор вне границ");
            return currentNode->values.Get(currentIndex);
        }
        
        bool operator!=(const TreeEnumerator& other) const {
            return currentNode != other.currentNode || currentIndex != other.currentIndex;
        }
    };

    TValue Get(const TKey& key) const override;
    bool ContainsKey(const TKey& key) const override;
    void Add(const TKey& key, const TValue& value) override;
    
    void Remove(const TKey& key) override;
    size_t GetCount() const override;
    size_t GetCapacity() const override;
};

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
    //serching leaf contains key and creating path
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

    //searching key in leaf
    size_t keyIndex = 0;
    size_t leafSize = currentNode->keys.GetLength();
    while (keyIndex < leafSize && currentNode->keys.Get(keyIndex) < key) {
        ++keyIndex;
    }

    if (keyIndex >= leafSize || currentNode->keys.Get(keyIndex) != key) {
    throw LogicErrorException("Ключ не найден");
    }
    
    //removing key from leaf
    if (currentNode->keys.GetLength() >= t || currentNode == root) {
        currentNode->RemoveKey(key);
    } else if (currentNode->rightBro && currentNode->rightBro->keys.GetLength() > t - 1) {
        currentNode->RemoveKey(key);

        size_t rightBroSize = currentNode->rightBro->keys.GetLength();

        //key transfer
        currentNode->keys.Append(currentNode->rightBro->keys.Get(0));
        Sequence<TKey>* tmpKeys = currentNode->rightBro->keys.GetSubSequence(1, rightBroSize - 1);
        currentNode->rightBro->keys = *tmpKeys;
        delete tmpKeys;

        //value transfer
        currentNode->values.Append(currentNode->rightBro->values.Get(0));
        Sequence<TValue>* tmpValues = currentNode->rightBro->values.GetSubSequence(1, rightBroSize - 1);
        currentNode->rightBro->values = *tmpValues;
        delete tmpValues;

        //fathers keys fix
        std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> father = path.peek();
        size_t separateKeyIndex = 0;
        while (separateKeyIndex < father->keys.GetLength() && father->children.Get(separateKeyIndex) != currentNode) {
            ++separateKeyIndex;
        }
        father->keys.Set(separateKeyIndex, currentNode->rightBro->keys.Get(0));
    } else if (currentNode->leftBro && currentNode->leftBro->keys.GetLength() > t - 1) {
        currentNode->RemoveKey(key);

        size_t leftBroSize = currentNode->leftBro->keys.GetLength();

        //key transfer
        currentNode->keys.Prepend(currentNode->leftBro->keys.Get(leftBroSize - 1));
        Sequence<TKey>* tmpKeys = currentNode->leftBro->keys.GetSubSequence(0, leftBroSize - 2);
        currentNode->leftBro->keys = *tmpKeys;
        delete tmpKeys;

        //value transfer
        currentNode->values.Prepend(currentNode->leftBro->values.Get(leftBroSize - 1));
        Sequence<TValue>* tmpValues = currentNode->leftBro->values.GetSubSequence(0, leftBroSize - 2);
        currentNode->leftBro->values = *tmpValues;
        delete tmpValues;

        //father keys fix
        std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> father = path.peek();
        size_t separateKeyIndex = 0;
        while (separateKeyIndex < father->keys.GetLength() && father->children.Get(separateKeyIndex) != currentNode->leftBro) {
            ++separateKeyIndex;
        }
        father->keys.Set(separateKeyIndex, currentNode->keys.Get(0));
    }
}