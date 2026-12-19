#pragma once


template <typename TKey, typename TValue>
BPlusTree<TKey, TValue>::BPlusTree(size_t t_val) : t(t_val), root(nullptr), count(0) {
    if (t_val < 2) {
        throw InvalidArgumentException("t must be >= 2");
    }
}

template <typename TKey, typename TValue>
BPlusTree<TKey, TValue>::~BPlusTree() {
    std::shared_ptr<Node> leaf = LeftmostLeaf();
    while (leaf) {
        std::shared_ptr<Node> next = leaf->rightBro;
        leaf->rightBro.reset();
        leaf = next;
    }
    root.reset();
}


template <typename TKey, typename TValue>
BPlusTree<TKey, TValue>::Node::Node()
    : keys(std::make_unique<MutableListSequence<TKey>>()),
      values(std::make_unique<MutableListSequence<TValue>>()),
      children(std::make_unique<MutableListSequence<std::shared_ptr<Node>>>()) {}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Node::SetKeyAt(size_t keyIndex, const TKey& key) {
    size_t keyCount = keys->GetLength();
    if (keyIndex >= keyCount) {
        throw OutOfRangeException("SetKeyAt: index out of range");
    }
    std::unique_ptr<Sequence<TKey>> newKeys = std::make_unique<MutableListSequence<TKey>>();
    for (size_t i = 0; i < keyCount; ++i) {
        newKeys->Append(i == keyIndex ? key : keys->Get(i));
    }
    keys = std::move(newKeys);
}

template <typename TKey, typename TValue>
bool BPlusTree<TKey, TValue>::Node::Leaf() const {
    return children->GetLength() == 0;
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Node::RemoveKeyFromLeaf(const TKey& key) {
    size_t keyIndex = 0;
    size_t keysCount = keys->GetLength();
    while (keyIndex < keysCount && key != keys->Get(keyIndex)) {
        ++keyIndex;
    }

    if (keyIndex == keysCount) {
        return;
    }

    std::unique_ptr<Sequence<TKey>> newKeys = std::make_unique<MutableListSequence<TKey>>();
    std::unique_ptr<Sequence<TValue>> newValues = std::make_unique<MutableListSequence<TValue>>();

    for (size_t i = 0; i < keysCount; ++i) {
        if (i != keyIndex) {
            newKeys->Append(keys->Get(i));
            newValues->Append(values->Get(i));
        }
    }

    keys = std::move(newKeys);
    values = std::move(newValues);
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Node::ConcatLeaf(std::shared_ptr<Node> other) {
    keys.reset(keys->Concat(*other->keys));
    values.reset(values->Concat(*other->values));
    rightBro = other->rightBro;
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Node::InsertKey(const TKey& key, std::shared_ptr<Node> newChild) {
    size_t insertIndex = 0;
    size_t keysCount = keys->GetLength();
    while (insertIndex < keysCount && keys->Get(insertIndex) < key) {
        ++insertIndex;
    }
    keys->InsertAt(key, insertIndex);
    children->InsertAt(newChild, insertIndex + 1);
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Node::InsertAtLeaf(const TKey& key, const TValue& value) {
    size_t insertIndex = 0;
    size_t keysCount = keys->GetLength();
    while (insertIndex < keysCount && keys->Get(insertIndex) < key) {
        ++insertIndex;
    }
    keys->InsertAt(key, insertIndex);
    values->InsertAt(value, insertIndex);
}

template <typename TKey, typename TValue>
std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> BPlusTree<TKey, TValue>::SplitLeaf(std::shared_ptr<Node> node, const TKey& key, const TValue& value) {
    node->InsertAtLeaf(key, value);
    std::shared_ptr<Node> newNode = std::make_shared<Node>();

    size_t currentLen = node->keys->GetLength();
    for (size_t i = t; i < currentLen; ++i) {
        newNode->keys->Append(node->keys->Get(i));
        newNode->values->Append(node->values->Get(i));
    }

    newNode->rightBro = node->rightBro;
    if (node->rightBro) {
        node->rightBro->leftBro = newNode;
    }
    node->rightBro = newNode;
    newNode->leftBro = node;

    node->keys.reset(node->keys->GetSubsequence(0, t - 1));

    node->values.reset(node->values->GetSubsequence(0, t - 1));

    return newNode;
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Node::RemoveKeyAt(size_t keyIndex) {
    size_t keyCount = keys->GetLength();
    if (keyIndex >= keyCount) return;
    std::unique_ptr<Sequence<TKey>> newKeys = std::make_unique<MutableListSequence<TKey>>();
    auto it = keys->begin();
    for (size_t i = 0; i < keyCount; ++i) {
        if (i != keyIndex) {
            newKeys->Append(*it);
        }
        ++it;
    }
    keys = std::move(newKeys);
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Node::RemoveChildAt(size_t childIndex) {
    size_t childrenCount = children->GetLength();
    if (childIndex >= childrenCount) return;
    std::unique_ptr<Sequence<std::shared_ptr<Node>>> newChildren = std::make_unique<MutableListSequence<std::shared_ptr<Node>>>();
    auto it = children->begin();
    for (size_t i = 0; i < childrenCount; ++i) {
        if (i != childIndex) {
            newChildren->Append(*it);
        }
        ++it;
    }
    children = std::move(newChildren);
}

template <typename TKey, typename TValue>
std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> BPlusTree<TKey, TValue>::SplitNode(std::shared_ptr<Node> node, const TKey& key, std::shared_ptr<Node> newChild, TKey& outMedian) {
    node->InsertKey(key, newChild);
    outMedian = node->keys->Get(t);

    std::shared_ptr<Node> newNode = std::make_shared<Node>();

    size_t currentLen = node->keys->GetLength();
    for (size_t i = t + 1; i < currentLen; ++i) {
        newNode->keys->Append(node->keys->Get(i));
    }
    size_t childrenLen = node->children->GetLength();
    for (size_t i = t + 1; i < childrenLen; ++i) {
        newNode->children->Append(node->children->Get(i));
    }

    node->keys.reset(node->keys->GetSubsequence(0, t - 1));

    node->children.reset(node->children->GetSubsequence(0, t));

    return newNode;
}

// Internal BPlusTree methods (Link and FixInternalNode)
template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Link(std::shared_ptr<Node> newLeaf, const TKey& medianKey, Stack<std::shared_ptr<Node>>& path) {
    std::shared_ptr<Node> newNode = newLeaf;
    TKey currentKey = medianKey;

    while (true) {
        if (path.isEmpty()) {
            std::shared_ptr<Node> newRoot = std::make_shared<Node>();
            newRoot->keys->Append(currentKey);
            newRoot->children->Append(root);
            newRoot->children->Append(newNode);
            root = newRoot;
            return;
        }
        std::shared_ptr<Node> parent = path.peek();
        path.pop();

        if (parent->keys->GetLength() < 2 * t - 1) {
            parent->InsertKey(currentKey, newNode);
            return;
        }

        TKey nextMedian;
        std::shared_ptr<Node> rightNode = SplitNode(parent, currentKey, newNode, nextMedian);

        currentKey = nextMedian;
        newNode = rightNode;

        if (parent == root) {
            std::shared_ptr<Node> newRoot = std::make_shared<Node>();
            newRoot->keys->Append(currentKey);
            newRoot->children->Append(root);
            newRoot->children->Append(newNode);
            root = newRoot;
            return;
        }
    }
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::FixInternalNode(std::shared_ptr<Node> currentNode, Stack<std::shared_ptr<Node>>& path) {
    if (path.isEmpty()) {
        if (currentNode->children->GetLength() == 1 && currentNode->keys->GetLength() == 0) {
            root = currentNode->children->Get(0);
        }
        return;
    }
    std::shared_ptr<Node> father = path.peek();
    path.pop();

    size_t currentNodeIndex = 0;
    size_t childrenCount = father->children->GetLength();
    while (currentNodeIndex < childrenCount && father->children->Get(currentNodeIndex) != currentNode) {
        ++currentNodeIndex;
    }
    if (currentNodeIndex >= childrenCount) {
        throw LogicErrorException("Node not found in parent");
    }
    if (currentNodeIndex > 0) {
        std::shared_ptr<Node> smallBro = father->children->Get(currentNodeIndex - 1);
        size_t smallBroSize = smallBro->keys->GetLength();

        //transfer key if possible
        if (smallBroSize > t - 1) {
            currentNode->keys->Prepend(father->keys->Get(currentNodeIndex - 1));
            father->SetKeyAt(currentNodeIndex - 1, smallBro->keys->Get(smallBroSize - 1));
            smallBro->keys.reset(smallBro->keys->GetSubsequence(0, smallBroSize - 2));
            currentNode->children->Prepend(smallBro->children->Get(smallBroSize));
            smallBro->children.reset(smallBro->children->GetSubsequence(0, smallBroSize - 1));
            return;
        }
    }
    if (currentNodeIndex < childrenCount - 1) {
        std::shared_ptr<Node> bigBro = father->children->Get(currentNodeIndex + 1);
        size_t bigBroSize = bigBro->keys->GetLength();

        //transfer key if possible
        if (bigBroSize > t - 1) {
            currentNode->keys->Append(father->keys->Get(currentNodeIndex));
            father->SetKeyAt(currentNodeIndex, bigBro->keys->Get(0));
            bigBro->keys.reset(bigBro->keys->GetSubsequence(1, bigBroSize - 1));
            currentNode->children->Append(bigBro->children->Get(0));
            bigBro->children.reset(bigBro->children->GetSubsequence(1, bigBroSize));
            return;
        }
    }

    //merge
    if (currentNodeIndex > 0) {
        std::shared_ptr<Node> smallBro = father->children->Get(currentNodeIndex - 1);
        currentNode->keys->Prepend(father->keys->Get(currentNodeIndex - 1));
        smallBro->keys.reset(smallBro->keys->Concat(*currentNode->keys));
        smallBro->children.reset(smallBro->children->Concat(*currentNode->children));

        father->RemoveKeyAt(currentNodeIndex - 1);
        father->RemoveChildAt(currentNodeIndex);

    } else if (currentNodeIndex < childrenCount - 1) {
        std::shared_ptr<Node> bigBro = father->children->Get(currentNodeIndex + 1);
        currentNode->keys->Append(father->keys->Get(currentNodeIndex));
        currentNode->keys.reset(currentNode->keys->Concat(*bigBro->keys));
        currentNode->children.reset(currentNode->children->Concat(*bigBro->children));

        father->RemoveKeyAt(currentNodeIndex);
        father->RemoveChildAt(currentNodeIndex + 1);
    }
    if (father->keys->GetLength() < t - 1) {
        FixInternalNode(father, path);
    }
}

template <typename TKey, typename TValue>
BPlusTree<TKey, TValue>::TreeEnumerator::TreeEnumerator(std::shared_ptr<Node> startNode) : currentNode(startNode), currentIndex(0) {}

template <typename TKey, typename TValue>
typename BPlusTree<TKey, TValue>::TreeEnumerator& BPlusTree<TKey, TValue>::TreeEnumerator::operator++() {
    ++currentIndex;
    if (currentNode && currentIndex >= currentNode->values->GetLength()) {
        currentNode = currentNode->rightBro;
        currentIndex = 0;
    }
    return *this;
}

template <typename TKey, typename TValue>
TValue BPlusTree<TKey, TValue>::TreeEnumerator::operator*() {
    if (!currentNode) throw LogicErrorException("Iterator out of range");
    return currentNode->values->Get(currentIndex);
}

template <typename TKey, typename TValue>
bool BPlusTree<TKey, TValue>::TreeEnumerator::operator!=(const TreeEnumerator& other) const {
    return currentNode != other.currentNode || currentIndex != other.currentIndex;
}

// Public interface methods
template <typename TKey, typename TValue>
TValue BPlusTree<TKey, TValue>::Get(const TKey& key) const {
    if (!root) throw LogicErrorException("Tree is empty");

    std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> currentNode = root;
    while (!currentNode->Leaf()) {
        size_t childIndex = 0;
        while (childIndex < currentNode->keys->GetLength() && currentNode->keys->Get(childIndex) <= key) {
            ++childIndex;
        }
        currentNode = currentNode->children->Get(childIndex);
    }

    size_t valueIndex = 0;
    while (valueIndex < currentNode->keys->GetLength() && currentNode->keys->Get(valueIndex) < key) {
        ++valueIndex;
    }

    if (valueIndex < currentNode->keys->GetLength() && currentNode->keys->Get(valueIndex) == key) {
        return currentNode->values->Get(valueIndex);
    } else {
        throw LogicErrorException("Key is not in the tree");
    }
}

template <typename TKey, typename TValue>
bool BPlusTree<TKey, TValue>::ContainsKey(const TKey& key) const {
    if (!root) return false;

    std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> currentNode = root;
    while (!currentNode->Leaf()) {
        size_t childIndex = 0;
        while (childIndex < currentNode->keys->GetLength() && currentNode->keys->Get(childIndex) <= key) {
            ++childIndex;
        }
        currentNode = currentNode->children->Get(childIndex);
    }

    for (size_t i = 0; i < currentNode->keys->GetLength(); ++i) {
        if (currentNode->keys->Get(i) == key) {
            return true;
        } else if (currentNode->keys->Get(i) > key) {
            return false;
        }
    }
    return false;
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Add(const TKey& key, const TValue& value) {
    if (!root) {
        root = std::make_shared<typename BPlusTree<TKey, TValue>::Node>();
        root->keys->Append(key);
        root->values->Append(value);
        ++count;
        return;
    }

    std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> currentNode = root;
    Stack<std::shared_ptr<typename BPlusTree<TKey, TValue>::Node>> path;

    while (!currentNode->Leaf()) {
        path.push(currentNode);
        size_t childIndex = 0;
        while (childIndex < currentNode->keys->GetLength() && currentNode->keys->Get(childIndex) <= key) {
            ++childIndex;
        }
        currentNode = currentNode->children->Get(childIndex);
    }

    for (size_t i = 0; i < currentNode->keys->GetLength(); ++i) {
        if (currentNode->keys->Get(i) == key) {
            throw LogicErrorException("Key already exists in the tree");
        }
    }

    if (currentNode->keys->GetLength() >= 2 * t - 1) {
        std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> newNode = SplitLeaf(currentNode, key, value);
        TKey median = newNode->keys->Get(0);
        Link(newNode, median, path);
    } else {
        currentNode->InsertAtLeaf(key, value);
    }
    ++count;
}

template <typename TKey, typename TValue>
void BPlusTree<TKey, TValue>::Remove(const TKey& key) {
    if (!root) {
        throw LogicErrorException("Key not found");
    }

    Stack<std::shared_ptr<typename BPlusTree<TKey, TValue>::Node>> path;
    std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> currentNode = root;
    while (!currentNode->Leaf()) {
        path.push(currentNode);
        size_t childIndex = 0;
        while (childIndex < currentNode->keys->GetLength() && currentNode->keys->Get(childIndex) <= key) {
            ++childIndex;
        }
        currentNode = currentNode->children->Get(childIndex);
    }

    size_t keyIndex = 0;
    size_t leafSize = currentNode->keys->GetLength();
    while (keyIndex < leafSize && currentNode->keys->Get(keyIndex) < key) {
        ++keyIndex;
    }

    if (keyIndex >= leafSize || currentNode->keys->Get(keyIndex) != key) {
        throw LogicErrorException("Key not found");
    }

    currentNode->RemoveKeyFromLeaf(key);
    --count;

    if (currentNode == root) {
        if (root->keys->GetLength() == 0) {
            root = nullptr;
        }
        return;
    }

    if (currentNode->keys->GetLength() >= t - 1) {
        return;
    }

    std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> father = path.peek();
    size_t currentChildIndex = 0;
    size_t fatherChildrenCount = father->children->GetLength();
    while (currentChildIndex < fatherChildrenCount && father->children->Get(currentChildIndex) != currentNode) {
        ++currentChildIndex;
    }

    if (currentChildIndex > 0) {
        std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> leftBro = father->children->Get(currentChildIndex - 1);
        if (leftBro->keys->GetLength() > t - 1) {
            size_t leftBroSize = leftBro->keys->GetLength();
            currentNode->keys->Prepend(leftBro->keys->Get(leftBroSize - 1));
            currentNode->values->Prepend(leftBro->values->Get(leftBroSize - 1));
            leftBro->keys.reset(leftBro->keys->GetSubsequence(0, leftBroSize - 2));
            leftBro->values.reset(leftBro->values->GetSubsequence(0, leftBroSize - 2));
            father->SetKeyAt(currentChildIndex - 1, currentNode->keys->Get(0));
            return;
        }
    }

    if (currentChildIndex < fatherChildrenCount - 1) {
        std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> rightBro = father->children->Get(currentChildIndex + 1);
        if (rightBro->keys->GetLength() > t - 1) {
            size_t rightBroSize = rightBro->keys->GetLength();
            currentNode->keys->Append(rightBro->keys->Get(0));
            currentNode->values->Append(rightBro->values->Get(0));
            rightBro->keys.reset(rightBro->keys->GetSubsequence(1, rightBroSize - 1));
            rightBro->values.reset(rightBro->values->GetSubsequence(1, rightBroSize - 1));
            father->SetKeyAt(currentChildIndex, rightBro->keys->Get(0));
            return;
        }
    }

    if (currentChildIndex < fatherChildrenCount - 1) {
        std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> rightBro = father->children->Get(currentChildIndex + 1);
        for (size_t i = 0; i < rightBro->keys->GetLength(); ++i) {
            currentNode->keys->Append(rightBro->keys->Get(i));
            currentNode->values->Append(rightBro->values->Get(i));
        }
        currentNode->rightBro = rightBro->rightBro;
        if (currentNode->rightBro) currentNode->rightBro->leftBro = currentNode;

        father->RemoveKeyAt(currentChildIndex);
        father->RemoveChildAt(currentChildIndex + 1);
    } else if (currentChildIndex > 0) {
        std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> leftBro = father->children->Get(currentChildIndex - 1);
        for (size_t i = 0; i < currentNode->keys->GetLength(); ++i) {
            leftBro->keys->Append(currentNode->keys->Get(i));
            leftBro->values->Append(currentNode->values->Get(i));
        }
        leftBro->rightBro = currentNode->rightBro;
        if (leftBro->rightBro) leftBro->rightBro->leftBro = leftBro;

        father->RemoveKeyAt(currentChildIndex - 1);
        father->RemoveChildAt(currentChildIndex);
    }

    if (father->keys->GetLength() < t - 1) {
        path.pop();
        FixInternalNode(father, path);
    }
}

template <typename TKey, typename TValue>
std::shared_ptr<typename BPlusTree<TKey, TValue>::Node> BPlusTree<TKey, TValue>::LeftmostLeaf() const {
    if (!root) return nullptr;
    std::shared_ptr<Node> currentNode = root;
    while (!currentNode->Leaf()) {
        currentNode = currentNode->children->Get(0);
    }
    return currentNode;
}

template <typename TKey, typename TValue>
typename BPlusTree<TKey, TValue>::TreeEnumerator BPlusTree<TKey, TValue>::begin() const {
    return TreeEnumerator(LeftmostLeaf());
}

template <typename TKey, typename TValue>
typename BPlusTree<TKey, TValue>::TreeEnumerator BPlusTree<TKey, TValue>::end() const {
    return TreeEnumerator(nullptr);
}

template <typename TKey, typename TValue>
std::unique_ptr<Sequence<TValue>> BPlusTree<TKey, TValue>::GetRange(const TKey& keyMin, const TKey& keyMax) const {
    auto result = std::make_unique<MutableListSequence<TValue>>();
    if (!root || keyMax < keyMin) {
        return result;
    }

    std::shared_ptr<Node> currentNode = root;
    while (!currentNode->Leaf()) {
        size_t childIndex = 0;
        while (childIndex < currentNode->keys->GetLength() && currentNode->keys->Get(childIndex) <= keyMin) {
            ++childIndex;
        }
        currentNode = currentNode->children->Get(childIndex);
    }

    size_t i = 0;
    while (i < currentNode->keys->GetLength() && currentNode->keys->Get(i) < keyMin) {
        ++i;
    }

    while (currentNode) {
        while (i < currentNode->keys->GetLength()) {
            if (keyMax < currentNode->keys->Get(i)) {
                return result;
            }
            result->Append(currentNode->values->Get(i));
            ++i;
        }
        currentNode = currentNode->rightBro;
        i = 0;
    }
    return result;
}

template <typename TKey, typename TValue>
size_t BPlusTree<TKey, TValue>::GetCapacity() const {
    throw LogicErrorException("no capacity in BPlusTree");
}

template <typename TKey, typename TValue>
size_t BPlusTree<TKey, TValue>::GetCount() const {
    return count;
}
