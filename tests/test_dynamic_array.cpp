#include "fixtures.hpp"
#include <gtest/gtest.h>
#include "../include/DynamicArray.hpp"

TEST_F(DynamicArrayFixture, default_constructor) {
    DynamicArray<int> arr;
    EXPECT_EQ(arr.GetSize(), 0);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем конструктор по умолчанию.\n";
        std::cerr << "Ожидаемый размер: 0\n";
        std::cerr << "Полученный размер: " << arr.GetSize() << "\n\n";
    }
}

TEST_F(DynamicArrayFixture, array_constructor_valid) {
    DynamicArray<int> arr(data_int, 6);
    ASSERT_EQ(arr.GetSize(), 6);
    for (size_t i = 0; i < 6; ++i) {
        EXPECT_EQ(arr.Get(i), data_int[i]);
    }
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем конструктор от массива.\n";
        std::cerr << "Ожидаемая последовательность: ";
        for (int j = 0; j < 6; ++j) std::cerr << data_int[j] << " ";
        std::cerr << "\nПолученная: ";
        for (size_t i = 0; i < arr.GetSize(); ++i) std::cerr << arr.Get(i) << " ";
        std::cerr << "\n\n";
    }
}

TEST_F(DynamicArrayFixture, array_constructor_zero_count) {
    DynamicArray<int> arr(nullptr, 0);
    EXPECT_EQ(arr.GetSize(), 0);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем конструктор от массива с count=0.\n";
        std::cerr << "Размер = " << arr.GetSize() << "\n\n";
    }
}

TEST_F(DynamicArrayFixture, array_constructor_null_throws) {
    EXPECT_THROW(DynamicArray<int> arr(nullptr, 5), InvalidArgumentException);
}

TEST_F(DynamicArrayFixture, size_constructor) {
    DynamicArray<int> arr(3);
    EXPECT_EQ(arr.GetSize(), 3);
    EXPECT_EQ(arr.Get(0), 0);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем конструктор от размера.\n";
        std::cerr << "Размер = " << arr.GetSize() << "\n\n";
    }
}

TEST_F(DynamicArrayFixture, copy_constructor_copy) {
    DynamicArray<int> copy(*array_int);
    ASSERT_EQ(copy.GetSize(), array_int->GetSize());
    for (size_t i = 0; i < copy.GetSize(); ++i) {
        EXPECT_EQ(copy.Get(i), array_int->Get(i));
    }
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем конструктор копирования.\n";
        std::cerr << "Оригинал: ";
        for (size_t i = 0; i < array_int->GetSize(); ++i)
            std::cerr << array_int->Get(i) << " ";
        std::cerr << "\nКопия: ";
        for (size_t i = 0; i < copy.GetSize(); ++i)
            std::cerr << copy.Get(i) << " ";
        std::cerr << "\n\n";
    }
}

TEST_F(DynamicArrayFixture, copy_constructor_independence) {
    DynamicArray<int> copy(*array_int);
    copy.Set(0, 999);
    EXPECT_NE(copy.Get(0), array_int->Get(0));
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем независимость копии.\n";
        std::cerr << "Оригинал[0] = " << array_int->Get(0)
                  << ", копия[0] = " << copy.Get(0) << "\n\n";
    }
}

TEST_F(DynamicArrayFixture, get_valid) {
    for (size_t i = 0; i < 6; ++i) {
        EXPECT_EQ(array_int->Get(i), data_int[i]);
    }
}

TEST_F(DynamicArrayFixture, get_out_of_range) {
    EXPECT_THROW(array_int->Get(6), OutOfRangeException);
    EXPECT_THROW(array_int->Get(100), OutOfRangeException);
}

TEST_F(DynamicArrayFixture, get_size) {
    EXPECT_EQ(array_int->GetSize(), 6);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем GetSize.\n";
        std::cerr << "Ожидалось 6, получено " << array_int->GetSize() << "\n\n";
    }
}

TEST_F(DynamicArrayFixture, set_valid) {
    array_int->Set(2, 555);
    EXPECT_EQ(array_int->Get(2), 555);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем Set.\n";
        std::cerr << "Ожидалось 555, получено " << array_int->Get(2) << "\n\n";
    }
}

TEST_F(DynamicArrayFixture, set_out_of_range) {
    EXPECT_THROW(array_int->Set(6, 1), OutOfRangeException);
}

TEST_F(DynamicArrayFixture, resize_grow) {
    array_int->Resize(8);
    EXPECT_EQ(array_int->GetSize(), 8);
    EXPECT_EQ(array_int->Get(0), data_int[0]);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем Resize (увеличение).\n";
        std::cerr << "Размер = " << array_int->GetSize() << "\n\n";
    }
}

TEST_F(DynamicArrayFixture, resize_shrink) {
    array_int->Resize(2);
    EXPECT_EQ(array_int->GetSize(), 2);
    EXPECT_EQ(array_int->Get(0), data_int[0]);
    EXPECT_EQ(array_int->Get(1), data_int[1]);
}

TEST_F(DynamicArrayFixture, resize_zero) {
    array_int->Resize(0);
    EXPECT_EQ(array_int->GetSize(), 0);
}

TEST_F(DynamicArrayFixture, remove_middle) {
    array_int->Remove(2);
    EXPECT_EQ(array_int->GetSize(), 5);
    EXPECT_EQ(array_int->Get(2), data_int[3]);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем Remove.\n";
        std::cerr << "Размер = " << array_int->GetSize()
                  << ", элемент[2] = " << array_int->Get(2) << "\n\n";
    }
}

TEST_F(DynamicArrayFixture, remove_first) {
    array_int->Remove(0);
    EXPECT_EQ(array_int->Get(0), data_int[1]);
    EXPECT_EQ(array_int->GetSize(), 5);
}

TEST_F(DynamicArrayFixture, remove_last) {
    array_int->Remove(5);
    EXPECT_EQ(array_int->GetSize(), 5);
    EXPECT_EQ(array_int->Get(4), data_int[4]);
}

TEST_F(DynamicArrayFixture, remove_out_of_range) {
    EXPECT_THROW(array_int->Remove(6), OutOfRangeException);
}

TEST_F(DynamicArrayFixture, clear) {
    array_int->Clear();
    EXPECT_EQ(array_int->GetSize(), 0);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем Clear.\n";
        std::cerr << "Размер = " << array_int->GetSize() << "\n\n";
    }
}

TEST_F(DynamicArrayFixture, clear_empty) {
    DynamicArray<int> empty;
    empty.Clear();
    EXPECT_EQ(empty.GetSize(), 0);
}

TEST_F(DynamicArrayFixture, assignment_operator) {
    DynamicArray<int> copy;
    copy = *array_int;
    EXPECT_EQ(copy.GetSize(), array_int->GetSize());
    for (size_t i = 0; i < copy.GetSize(); ++i) {
        EXPECT_EQ(copy.Get(i), array_int->Get(i));
    }
}

TEST_F(DynamicArrayFixture, self_assignment) {
    *array_int = *array_int;
    EXPECT_EQ(array_int->GetSize(), 6);
    EXPECT_EQ(array_int->Get(0), data_int[0]);
}

TEST_F(DynamicArrayFixture, iterator_begin_end) {
    size_t idx = 0;
    for (auto it = array_int->begin(); it != array_int->end(); ++it) {
        EXPECT_EQ(*it, data_int[idx]);
        ++idx;
    }
    EXPECT_EQ(idx, 6);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем итератор DynamicArray.\n";
        std::cerr << "Пройдено элементов: " << idx << "\n\n";
    }
}

TEST_F(DynamicArrayFixture, iterator_empty) {
    DynamicArray<int> empty;
    EXPECT_EQ(empty.begin(), empty.end());
}

TEST_F(DynamicArrayFixture, string_elements) {
    EXPECT_STREQ(array_str->Get(0), data_str[0]);
    EXPECT_EQ(array_str->GetSize(), 6);
}
