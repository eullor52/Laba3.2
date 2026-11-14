#pragma once

#include "exceptions.h"
#include "DynamicArray.hpp"
#include <memory>

template <typename T>
class Stack {
private:
    struct Node {
        T data;
        std::shared_ptr<Node> nextNode;
        Node() : nextNode(nullptr) {}
        Node(const T& dataItem, std::shared_ptr<Node> next = nullptr) 
            : data(dataItem), nextNode(std::move(next)) {}
        Node(T&& dataItem, std::shared_ptr<Node> next = nullptr) 
            : data(std::move(dataItem)), nextNode(std::move(next)) {}
    };

    std::shared_ptr<Node> head = nullptr;

public:
    Stack() = default;

    Stack(const Stack& other) {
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
        
    ~Stack() {
        while (head) {
            head = std::move(head->nextNode);
        }
    }

    void push(const T& element) {
        std::shared_ptr<Node> newNode = std::make_shared<Node>(element, head);
        head = std::move(newNode);
    }

    void push(T&& element) {
        std::shared_ptr<Node> newNode = std::make_shared<Node>(std::move(element), head);
        head = std::move(newNode);
    }

    void pop() {
        if (!head) throw LogicErrorException("Стек пуст");
        head = std::move(head->nextNode);
    }

    size_t getSize() const {
        size_t sizeCount = 0;
        std::shared_ptr<Node> currentNode = head;
        while (currentNode) {
            ++sizeCount;
            currentNode = currentNode->nextNode;
        }
        return sizeCount;
    }

    T peek() const {
        if (!head) {
            throw OutOfRangeException("Стек пуст.");
        }
        return head->data;
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    Stack& operator=(const Stack& other) {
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
};