#include "fixtures.hpp"
#include <gtest/gtest.h>
#include "../include/ListSequence.hpp"

int TripleInt(int x) { return x * 3; }

TEST_F(ListSequenceFixture, default_constructor) {
    MutableListSequence<int> seq;
    EXPECT_EQ(seq.GetLength(), 0);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем конструктор по умолчанию.\n";
        std::cerr << "Ожидаемый размер: 0\n";
        std::cerr << "Полученный размер: " << seq.GetLength() << "\n\n";
    }
}

TEST_F(ListSequenceFixture, array_constructor) {
    MutableListSequence<int> seq(list_data_int, 6);
    EXPECT_EQ(seq.GetLength(), 6);
    for (size_t i = 0; i < 6; ++i) {
        EXPECT_EQ(seq.Get(i), list_data_int[i]);
    }
}

TEST_F(ListSequenceFixture, linked_list_constructor) {
    EXPECT_EQ(list_seq_int->GetLength(), 6);
    for (size_t i = 0; i < 6; ++i) {
        EXPECT_EQ(list_seq_int->Get(i), list_data_int[i]);
    }
}

TEST_F(ListSequenceFixture, copy_constructor) {
    MutableListSequence<int> copy(*list_seq_int);
    EXPECT_EQ(copy.GetLength(), list_seq_int->GetLength());
    for (size_t i = 0; i < copy.GetLength(); ++i) {
        EXPECT_EQ(copy.Get(i), list_seq_int->Get(i));
    }
}

TEST_F(ListSequenceFixture, assignment_operator) {
    MutableListSequence<int> copy;
    copy = *list_seq_int;
    EXPECT_EQ(copy.GetLength(), 6);
    EXPECT_EQ(copy.Get(0), list_data_int[0]);
}

TEST_F(ListSequenceFixture, get_first) {
    EXPECT_EQ(list_seq_int->GetFirst(), list_data_int[0]);
}

TEST_F(ListSequenceFixture, get_first_empty) {
    MutableListSequence<int> empty;
    EXPECT_THROW(empty.GetFirst(), OutOfRangeException);
}

TEST_F(ListSequenceFixture, get_last) {
    EXPECT_EQ(list_seq_int->GetLast(), list_data_int[5]);
}

TEST_F(ListSequenceFixture, get_last_empty) {
    MutableListSequence<int> empty;
    EXPECT_THROW(empty.GetLast(), OutOfRangeException);
}

TEST_F(ListSequenceFixture, get_valid) {
    for (size_t i = 0; i < 6; ++i) {
        EXPECT_EQ(list_seq_int->Get(i), list_data_int[i]);
    }
}

TEST_F(ListSequenceFixture, get_out_of_range) {
    EXPECT_THROW(list_seq_int->Get(6), OutOfRangeException);
}

TEST_F(ListSequenceFixture, get_length) {
    EXPECT_EQ(list_seq_int->GetLength(), 6);
}

TEST_F(ListSequenceFixture, append) {
    list_seq_int->Append(70);
    EXPECT_EQ(list_seq_int->GetLength(), 7);
    EXPECT_EQ(list_seq_int->GetLast(), 70);
}

TEST_F(ListSequenceFixture, prepend) {
    list_seq_int->Prepend(1);
    EXPECT_EQ(list_seq_int->GetFirst(), 1);
    EXPECT_EQ(list_seq_int->Get(1), list_data_int[0]);
}

TEST_F(ListSequenceFixture, insert_at) {
    list_seq_int->InsertAt(99, 2);
    EXPECT_EQ(list_seq_int->Get(2), 99);
    EXPECT_EQ(list_seq_int->Get(3), list_data_int[2]);
}

TEST_F(ListSequenceFixture, insert_at_out_of_range) {
    EXPECT_THROW(list_seq_int->InsertAt(1, 20), OutOfRangeException);
}

TEST_F(ListSequenceFixture, get_subsequence) {
    Sequence<int>* sub = list_seq_int->GetSubsequence(1, 3);
    EXPECT_EQ(sub->GetLength(), 3);
    EXPECT_EQ(sub->Get(0), list_data_int[1]);
    EXPECT_EQ(sub->Get(2), list_data_int[3]);
    delete sub;
}

TEST_F(ListSequenceFixture, get_subsequence_invalid) {
    EXPECT_THROW(list_seq_int->GetSubsequence(3, 1), OutOfRangeException);
    EXPECT_THROW(list_seq_int->GetSubsequence(0, 6), OutOfRangeException);
}

TEST_F(ListSequenceFixture, concat) {
    MutableListSequence<int> other(list_data_int, 6);
    Sequence<int>* concat = list_seq_int->Concat(other);
    EXPECT_EQ(concat->GetLength(), 12);
    EXPECT_EQ(concat->Get(0), list_data_int[0]);
    EXPECT_EQ(concat->Get(6), list_data_int[0]);
    delete concat;
}

TEST_F(ListSequenceFixture, get_count) {
    EXPECT_EQ(list_seq_int->GetCount(), 6);
}

TEST_F(ListSequenceFixture, operator_brackets) {
    EXPECT_EQ((*list_seq_int)[2], list_data_int[2]);
    EXPECT_THROW((*list_seq_int)[10], OutOfRangeException);
}

TEST_F(ListSequenceFixture, iterator_begin_end) {
    size_t idx = 0;
    for (auto it = list_seq_int->begin(); it != list_seq_int->end(); ++it) {
        EXPECT_EQ(*it, list_data_int[idx]);
        ++idx;
    }
    EXPECT_EQ(idx, 6);
}

TEST_F(ListSequenceFixture, iterator_empty) {
    MutableListSequence<int> empty;
    EXPECT_EQ(empty.begin(), empty.end());
}

TEST_F(ListSequenceFixture, map) {
    auto mapped = Map(*list_seq_int, TripleInt);
    EXPECT_EQ(mapped->GetLength(), 6);
    EXPECT_EQ(mapped->Get(0), list_data_int[0] * 3);
}

TEST_F(ListSequenceFixture, immutable_append) {
    ImmutableListSequence<int> immut(list_data_int, 6);
    Sequence<int>* newSeq = immut.Append(1);
    EXPECT_EQ(immut.GetLength(), 6);
    EXPECT_EQ(newSeq->GetLength(), 7);
    EXPECT_EQ(newSeq->GetLast(), 1);
    delete newSeq;
}

TEST_F(ListSequenceFixture, immutable_prepend) {
    ImmutableListSequence<int> immut(list_data_int, 6);
    Sequence<int>* newSeq = immut.Prepend(0);
    EXPECT_EQ(immut.GetLength(), 6);
    EXPECT_EQ(newSeq->GetFirst(), 0);
    delete newSeq;
}

TEST_F(ListSequenceFixture, immutable_insert_at) {
    ImmutableListSequence<int> immut(list_data_int, 6);
    Sequence<int>* newSeq = immut.InsertAt(99, 1);
    EXPECT_EQ(immut.GetLength(), 6);
    EXPECT_EQ(newSeq->Get(1), 99);
    delete newSeq;
}

TEST_F(ListSequenceFixture, string_sequence) {
    EXPECT_STREQ(list_seq_str->GetFirst(), list_data_str[0]);
    EXPECT_STREQ(list_seq_str->GetLast(), list_data_str[3]);
}
