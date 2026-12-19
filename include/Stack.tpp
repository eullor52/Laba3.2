#pragma once

template <typename T>
Stack<T>::Node::Node() : nextNode(nullptr) {}

template <typename T>
Stack<T>::Node::Node(const T& dataItem, std::shared_ptr<Node> next)
    : data(dataItem), nextNode(std::move(next)) {}

template <typename T>
Stack<T>::Node::Node(T&& dataItem, std::shared_ptr<Node> next)
    : data(std::move(dataItem)), nextNode(std::move(next)) {}

template <typename T>
Stack<T>::Stack(const Stack& other) {
    if (!other.head) {
        head = nullptr;
        return;
    }

    head = std::make_shared<Node>(other.head->data);
    
    std::shared_ptr<Node> currentOld = other.head->nextNode;
    std::shared_ptr<Node> tail = head;

    while (currentOld) {
        tail->nextNode = std::make_shared<Node>(currentOld->data);
        tail = tail->nextNode;
        currentOld = currentOld->nextNode;
    }
}

template <typename T>
Stack<T>::~Stack() {
    while (head) {
        head = std::move(head->nextNode);
    }
}

template <typename T>
void Stack<T>::push(const T& element) {
    std::shared_ptr<Node> newNode = std::make_shared<Node>(element, head);
    head = std::move(newNode);
}

template <typename T>
void Stack<T>::push(T&& element) {
    std::shared_ptr<Node> newNode = std::make_shared<Node>(std::move(element), head);
    head = std::move(newNode);
}

template <typename T>
void Stack<T>::pop() {
    if (!head) throw LogicErrorException("Стек пуст");
    head = std::move(head->nextNode);
}

template <typename T>
size_t Stack<T>::getSize() const {
    size_t sizeCount = 0;
    std::shared_ptr<Node> currentNode = head;
    while (currentNode) {
        ++sizeCount;
        currentNode = currentNode->nextNode;
    }
    return sizeCount;
}

template <typename T>
T Stack<T>::peek() const {
    if (!head) {
        throw OutOfRangeException("Стек пуст.");
    }
    return head->data;
}

template <typename T>
bool Stack<T>::isEmpty() const {
    return head == nullptr;
}

template <typename T>
Stack<T>& Stack<T>::operator=(const Stack& other) {
    if (this == &other) {
        return *this;
    }

    while (head) {
        head = std::move(head->nextNode);
    }

    if (!other.head) {
        return *this;
    }

    head = std::make_shared<Node>(other.head->data);
    
    std::shared_ptr<Node> currentOld = other.head->nextNode;
    std::shared_ptr<Node> tail = head;

    while (currentOld) {
        tail->nextNode = std::make_shared<Node>(currentOld->data);
        tail = tail->nextNode;
        currentOld = currentOld->nextNode;
    }

    return *this;
}
