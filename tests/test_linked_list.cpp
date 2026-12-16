#include "fixtures.hpp"
#include <gtest/gtest.h>
#include "../include/LinkedList.hpp"

TEST_F(LinkedListFixture, default_constructor) {
    LinkedList<int> list;
    EXPECT_EQ(list.GetLength(), 0);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем конструктор по умолчанию.\n";
        std::cerr << "Ожидаемая длина: 0\n";
        std::cerr << "Полученная длина: " << list.GetLength() << "\n\n";
    }
}

TEST_F(LinkedListFixture, array_constructor_valid) {
    LinkedList<int> list(list_data_int, 5);
    EXPECT_EQ(list.GetLength(), 5);
    for (size_t i = 0; i < 5; ++i) {
        EXPECT_EQ(list.Get(i), list_data_int[i]);
    }
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем конструктор от массива.\n";
        std::cerr << "Ожидаемая последовательность: ";
        for (int i = 0; i < 5; ++i) std::cerr << list_data_int[i] << " ";
        std::cerr << "\nПолученная: ";
        for (size_t i = 0; i < list.GetLength(); ++i) std::cerr << list.Get(i) << " ";
        std::cerr << "\n\n";
    }
}

TEST_F(LinkedListFixture, array_constructor_zero_count) {
    LinkedList<int> list(nullptr, 0);
    EXPECT_EQ(list.GetLength(), 0);
}

TEST_F(LinkedListFixture, array_constructor_null_throws) {
    EXPECT_THROW(LinkedList<int> list(nullptr, 5), InvalidArgumentException);
}

TEST_F(LinkedListFixture, copy_constructor) {
    LinkedList<int> copy(*linked_int);
    EXPECT_EQ(copy.GetLength(), linked_int->GetLength());
    for (size_t i = 0; i < copy.GetLength(); ++i) {
        EXPECT_EQ(copy.Get(i), linked_int->Get(i));
    }
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем конструктор копирования.\n";
        std::cerr << "Оригинал: ";
        for (size_t i = 0; i < linked_int->GetLength(); ++i)
            std::cerr << linked_int->Get(i) << " ";
        std::cerr << "\nКопия: ";
        for (size_t i = 0; i < copy.GetLength(); ++i)
            std::cerr << copy.Get(i) << " ";
        std::cerr << "\n\n";
    }
}

TEST_F(LinkedListFixture, assignment_operator) {
    LinkedList<int> copy;
    copy = *linked_int;
    EXPECT_EQ(copy.GetLength(), linked_int->GetLength());
    for (size_t i = 0; i < copy.GetLength(); ++i) {
        EXPECT_EQ(copy.Get(i), linked_int->Get(i));
    }
}

TEST_F(LinkedListFixture, self_assignment) {
    *linked_int = *linked_int;
    EXPECT_EQ(linked_int->GetLength(), 5);
    EXPECT_EQ(linked_int->GetFirst(), list_data_int[0]);
}

TEST_F(LinkedListFixture, get_first) {
    EXPECT_EQ(linked_int->GetFirst(), list_data_int[0]);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем GetFirst.\n";
        std::cerr << "Ожидалось " << list_data_int[0]
                  << ", получено " << linked_int->GetFirst() << "\n\n";
    }
}

TEST_F(LinkedListFixture, get_first_empty) {
    LinkedList<int> empty;
    EXPECT_THROW(empty.GetFirst(), OutOfRangeException);
}

TEST_F(LinkedListFixture, get_last) {
    EXPECT_EQ(linked_int->GetLast(), list_data_int[4]);
}

TEST_F(LinkedListFixture, get_last_empty) {
    LinkedList<int> empty;
    EXPECT_THROW(empty.GetLast(), OutOfRangeException);
}

TEST_F(LinkedListFixture, get_valid) {
    for (size_t i = 0; i < 5; ++i) {
        EXPECT_EQ(linked_int->Get(i), list_data_int[i]);
    }
}

TEST_F(LinkedListFixture, get_out_of_range) {
    EXPECT_THROW(linked_int->Get(5), OutOfRangeException);
}

TEST_F(LinkedListFixture, get_length) {
    EXPECT_EQ(linked_int->GetLength(), 5);
}

TEST_F(LinkedListFixture, append) {
    linked_int->Append(6);
    EXPECT_EQ(linked_int->GetLength(), 6);
    EXPECT_EQ(linked_int->GetLast(), 6);
}

TEST_F(LinkedListFixture, prepend) {
    linked_int->Prepend(0);
    EXPECT_EQ(linked_int->GetLength(), 6);
    EXPECT_EQ(linked_int->GetFirst(), 0);
    EXPECT_EQ(linked_int->Get(1), list_data_int[0]);
}

TEST_F(LinkedListFixture, insert_at_middle) {
    linked_int->InsertAt(99, 2);
    EXPECT_EQ(linked_int->Get(2), 99);
    EXPECT_EQ(linked_int->Get(1), list_data_int[1]);
    EXPECT_EQ(linked_int->Get(3), list_data_int[2]);
}

TEST_F(LinkedListFixture, insert_at_begin) {
    linked_int->InsertAt(0, 0);
    EXPECT_EQ(linked_int->GetFirst(), 0);
}

TEST_F(LinkedListFixture, insert_at_end) {
    linked_int->InsertAt(6, 5);
    EXPECT_EQ(linked_int->GetLast(), 6);
}

TEST_F(LinkedListFixture, insert_at_out_of_range) {
    EXPECT_THROW(linked_int->InsertAt(1, 10), OutOfRangeException);
}

TEST_F(LinkedListFixture, get_sub_list) {
    LinkedList<int> sub = linked_int->GetSubList(1, 3);
    EXPECT_EQ(sub.GetLength(), 3);
    EXPECT_EQ(sub.Get(0), list_data_int[1]);
    EXPECT_EQ(sub.Get(2), list_data_int[3]);
}

TEST_F(LinkedListFixture, get_sub_list_invalid) {
    EXPECT_THROW(linked_int->GetSubList(3, 1), OutOfRangeException);
    EXPECT_THROW(linked_int->GetSubList(0, 5), OutOfRangeException);
}

TEST_F(LinkedListFixture, get_sub_list_empty) {
    LinkedList<int> empty;
    LinkedList<int> sub = empty.GetSubList(0, 0);
    EXPECT_EQ(sub.GetLength(), 0);
    EXPECT_THROW(empty.GetSubList(0, 1), OutOfRangeException);
}

TEST_F(LinkedListFixture, concat) {
    LinkedList<int> other(list_data_int, 5);
    LinkedList<int> result = linked_int->Concat(&other);
    EXPECT_EQ(result.GetLength(), 10);
    EXPECT_EQ(result.Get(0), list_data_int[0]);
    EXPECT_EQ(result.Get(5), list_data_int[0]);
}

TEST_F(LinkedListFixture, concat_null) {
    LinkedList<int> result = linked_int->Concat(nullptr);
    EXPECT_EQ(result.GetLength(), 5);
}

TEST_F(LinkedListFixture, clear) {
    linked_int->Clear();
    EXPECT_EQ(linked_int->GetLength(), 0);
}

TEST_F(LinkedListFixture, iterator_begin_end) {
    size_t idx = 0;
    for (auto it = linked_int->begin(); it != linked_int->end(); ++it) {
        EXPECT_EQ(*it, list_data_int[idx]);
        ++idx;
    }
    EXPECT_EQ(idx, 5);
}

TEST_F(LinkedListFixture, iterator_empty) {
    LinkedList<int> empty;
    EXPECT_EQ(empty.begin(), empty.end());
}

TEST_F(LinkedListFixture, string_elements) {
    EXPECT_STREQ(linked_str->GetFirst(), list_data_str[0]);
    EXPECT_STREQ(linked_str->GetLast(), list_data_str[2]);
}
