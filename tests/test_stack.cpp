#include "fixtures.hpp"
#include <gtest/gtest.h>
#include "../include/Stack.hpp"

TEST_F(StackFixture, default_constructor) {
    Stack<int> empty;
    EXPECT_TRUE(empty.isEmpty());
    EXPECT_EQ(empty.getSize(), 0);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем конструктор по умолчанию.\n";
        std::cerr << "isEmpty = " << empty.isEmpty()
                  << ", size = " << empty.getSize() << "\n\n";
    }
}

TEST_F(StackFixture, push_const) {
    Stack<int> s;
    const int value = 11;
    s.push(value);
    EXPECT_EQ(s.peek(), 11);
    EXPECT_EQ(s.getSize(), 1);
}

TEST_F(StackFixture, push_move) {
    Stack<std::string> s;
    std::string value = "hi";
    s.push(std::move(value));
    EXPECT_EQ(s.peek(), "hi");
}

TEST_F(StackFixture, peek) {
    EXPECT_EQ(stack_int->peek(), 3);
    EXPECT_EQ(stack_int->getSize(), 3);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем peek.\n";
        std::cerr << "Ожидалось 3, получено " << stack_int->peek() << "\n\n";
    }
}

TEST_F(StackFixture, peek_empty) {
    Stack<int> empty;
    EXPECT_THROW(empty.peek(), OutOfRangeException);
}

TEST_F(StackFixture, pop) {
    stack_int->pop();
    EXPECT_EQ(stack_int->peek(), 2);
    EXPECT_EQ(stack_int->getSize(), 2);
}

TEST_F(StackFixture, pop_empty) {
    Stack<int> empty;
    EXPECT_THROW(empty.pop(), LogicErrorException);
}

TEST_F(StackFixture, get_size) {
    EXPECT_EQ(stack_int->getSize(), 3);
}

TEST_F(StackFixture, is_empty) {
    EXPECT_FALSE(stack_int->isEmpty());
    stack_int->pop();
    stack_int->pop();
    stack_int->pop();
    EXPECT_TRUE(stack_int->isEmpty());
}

TEST_F(StackFixture, copy_constructor) {
    Stack<int> copy(*stack_int);
    EXPECT_EQ(copy.getSize(), stack_int->getSize());
    EXPECT_EQ(copy.peek(), stack_int->peek());
    copy.pop();
    EXPECT_EQ(stack_int->getSize(), 3);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем копирование стека.\n";
        std::cerr << "Оригинал size = " << stack_int->getSize()
                  << ", копия size = " << copy.getSize() << "\n\n";
    }
}

TEST_F(StackFixture, assignment_operator) {
    Stack<int> copy;
    copy = *stack_int;
    EXPECT_EQ(copy.peek(), 3);
    EXPECT_EQ(copy.getSize(), 3);
}

TEST_F(StackFixture, self_assignment) {
    *stack_int = *stack_int;
    EXPECT_EQ(stack_int->peek(), 3);
    EXPECT_EQ(stack_int->getSize(), 3);
}

TEST_F(StackFixture, lifo_order) {
    Stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);
    EXPECT_EQ(s.peek(), 3);
    s.pop();
    EXPECT_EQ(s.peek(), 2);
    s.pop();
    EXPECT_EQ(s.peek(), 1);
}
