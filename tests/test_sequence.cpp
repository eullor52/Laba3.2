#include "fixtures.hpp"
#include <gtest/gtest.h>
#include "../include/Sequence.hpp"
#include "../include/ArraySequence.hpp"
#include "../include/ListSequence.hpp"

TEST_F(SequenceFixture, get_count_matches_length) {
    Sequence<int>* seq = array_seq;
    EXPECT_EQ(seq->GetCount(), seq->GetLength());
    EXPECT_EQ(seq->GetCount(), 4);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем ICollection::GetCount.\n";
        std::cerr << "GetCount = " << seq->GetCount()
                  << ", GetLength = " << seq->GetLength() << "\n\n";
    }
}

TEST_F(SequenceFixture, get_via_interface) {
    Sequence<int>* seq = array_seq;
    EXPECT_EQ(seq->Get(0), data[0]);
    EXPECT_EQ(seq->Get(3), data[3]);
}

TEST_F(SequenceFixture, get_first_last) {
    Sequence<int>* seq = array_seq;
    EXPECT_EQ(seq->GetFirst(), data[0]);
    EXPECT_EQ(seq->GetLast(), data[3]);
}

TEST_F(SequenceFixture, operator_brackets) {
    Sequence<int>* seq = array_seq;
    EXPECT_EQ((*seq)[1], data[1]);
    EXPECT_THROW((*seq)[10], OutOfRangeException);
}

TEST_F(SequenceFixture, append_prepend_insert) {
    Sequence<int>* seq = array_seq;
    seq->Append(50);
    seq->Prepend(5);
    seq->InsertAt(25, 2);
    EXPECT_EQ(seq->GetFirst(), 5);
    EXPECT_EQ(seq->GetLast(), 50);
    EXPECT_EQ(seq->GetLength(), 7);
}

TEST_F(SequenceFixture, get_subsequence) {
    Sequence<int>* seq = array_seq;
    Sequence<int>* sub = seq->GetSubsequence(1, 2);
    EXPECT_EQ(sub->GetLength(), 2);
    EXPECT_EQ(sub->Get(0), data[1]);
    EXPECT_EQ(sub->Get(1), data[2]);
    delete sub;
}

TEST_F(SequenceFixture, concat) {
    Sequence<int>* seq = array_seq;
    Sequence<int>* concat = seq->Concat(*list_seq);
    EXPECT_EQ(concat->GetLength(), 8);
    EXPECT_EQ(concat->Get(0), data[0]);
    EXPECT_EQ(concat->Get(4), data[0]);
    delete concat;
}

TEST_F(SequenceFixture, iterator) {
    Sequence<int>* seq = array_seq;
    size_t idx = 0;
    for (auto it = seq->begin(); it != seq->end(); ++it) {
        EXPECT_EQ(*it, data[idx]);
        ++idx;
    }
    EXPECT_EQ(idx, 4);
}

TEST_F(SequenceFixture, list_sequence_as_sequence) {
    Sequence<int>* seq = list_seq;
    EXPECT_EQ(seq->GetCount(), 4);
    EXPECT_EQ(seq->GetFirst(), data[0]);
    seq->Append(99);
    EXPECT_EQ(seq->GetLast(), 99);
}

TEST_F(SequenceFixture, empty_clone) {
    Sequence<int>* seq = array_seq;
    Sequence<int>* empty = seq->EmptyClone();
    EXPECT_EQ(empty->GetLength(), 0);
    delete empty;
}
