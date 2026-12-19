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
        Node();
        Node(const T& dataItem, std::shared_ptr<Node> next = nullptr);
        Node(T&& dataItem, std::shared_ptr<Node> next = nullptr);
    };

    std::shared_ptr<Node> head = nullptr;

public:
    Stack() = default;
    Stack(const Stack& other);
    ~Stack();

    void push(const T& element);
    void push(T&& element);
    void pop();
    size_t getSize() const;
    T peek() const;
    bool isEmpty() const;
    Stack& operator=(const Stack& other);
};

#include "Stack.tpp"
