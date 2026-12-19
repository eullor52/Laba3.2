#pragma once

#include <gtest/gtest.h>
#include "../include/DynamicArray.hpp"
#include "../include/LinkedList.hpp"
#include "../include/ArraySequence.hpp"
#include "../include/ListSequence.hpp"
#include "../include/Sequence.hpp"
#include "../include/Stack.hpp"
#include "../include/Pair.hpp"
#include "../include/Tuple.hpp"
#include "../include/Person.hpp"
#include "../include/Complex.h"
#include "../include/exceptions.h"
#include "../include/IDictionary.hpp"
#include "../include/BPlusTree.hpp"
#include <string>

class DynamicArrayFixture : public testing::Test {
protected:
    int data_int[6] = {112, -2, 322, 23, -32, 7};
    const char* data_str[6] = {"petrichor", "Afterglow", "Dragonfly", "Cardigan", "Agile", "Bombinate"};
    DynamicArray<int>* array_int;
    DynamicArray<const char*>* array_str;
    void SetUp() override;
    void TearDown() override;
};

class LinkedListFixture : public testing::Test {
protected:
    int list_data_int[5] = {1, 2, 3, 4, 5};
    const char* list_data_str[3] = {"One", "Two", "Three"};
    LinkedList<int>* linked_int;
    LinkedList<const char*>* linked_str;
    void SetUp() override;
    void TearDown() override;
};

class ArraySeqFixture : public testing::Test {
protected:
    int data[4] = {10, 20, 30, 40};
    const char* str_data[2] = {"Hello", "World"};
    MutableArraySequence<int>* seq_int;
    MutableArraySequence<const char*>* seq_str;
    void SetUp() override;
    void TearDown() override;
};

class ListSequenceFixture : public testing::Test {
protected:
    int list_data_int[6] = {10, 2023, 23, 4340, 50, 60};
    const char* list_data_str[4] = {"Alpha", "Beta", "Gamma", "Delta"};
    LinkedList<int>* linked_int;
    MutableListSequence<int>* list_seq_int;
    MutableListSequence<const char*>* list_seq_str;
    void SetUp() override;
    void TearDown() override;
};

class SequenceFixture : public testing::Test {
protected:
    int data[4] = {10, 20, 30, 40};
    MutableArraySequence<int>* array_seq;
    MutableListSequence<int>* list_seq;
    void SetUp() override;
    void TearDown() override;
};

class StackFixture : public testing::Test {
protected:
    Stack<int>* stack_int;
    void SetUp() override;
    void TearDown() override;
};

class PairFixture : public testing::Test {
protected:
    Pair<int, std::string>* pair;
    void SetUp() override;
    void TearDown() override;
};

class TupleFixture : public testing::Test {
protected:
    Tuple<int, std::string, double>* triple;
    void SetUp() override;
    void TearDown() override;
};

class PersonFixture : public testing::Test {
protected:
    Person* person;
    void SetUp() override;
    void TearDown() override;
};

class ComplexFixture : public testing::Test {
protected:
    Complex* value;
    void SetUp() override;
    void TearDown() override;
};

class BPlusTreeFixture : public testing::Test {
protected:
    BPlusTree<int, int>* tree;
    void SetUp() override;
    void TearDown() override;
};

class IDictionaryFixture : public testing::Test {
protected:
    IDictionary<int, int>* dict;
    void SetUp() override;
    void TearDown() override;
};

#include "fixtures.tpp"
