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
    void SetUp() override {
        array_int = new DynamicArray<int>(data_int, 6);
        array_str = new DynamicArray<const char*>(data_str, 6);
    }
    void TearDown() override {
        delete array_int;
        delete array_str;
    }
};

class LinkedListFixture : public testing::Test {
protected:
    int list_data_int[5] = {1, 2, 3, 4, 5};
    const char* list_data_str[3] = {"One", "Two", "Three"};
    LinkedList<int>* linked_int;
    LinkedList<const char*>* linked_str;
    void SetUp() override {
        linked_int = new LinkedList<int>(list_data_int, 5);
        linked_str = new LinkedList<const char*>(list_data_str, 3);
    }
    void TearDown() override {
        delete linked_int;
        delete linked_str;
    }
};

class ArraySeqFixture : public testing::Test {
protected:
    int data[4] = {10, 20, 30, 40};
    const char* str_data[2] = {"Hello", "World"};
    MutableArraySequence<int>* seq_int;
    MutableArraySequence<const char*>* seq_str;
    void SetUp() override {
        seq_int = new MutableArraySequence<int>(data, 4);
        seq_str = new MutableArraySequence<const char*>(str_data, 2);
    }
    void TearDown() override {
        delete seq_int;
        delete seq_str;
    }
};

class ListSequenceFixture : public testing::Test {
protected:
    int list_data_int[6] = {10, 2023, 23, 4340, 50, 60};
    const char* list_data_str[4] = {"Alpha", "Beta", "Gamma", "Delta"};
    LinkedList<int>* linked_int;
    MutableListSequence<int>* list_seq_int;
    MutableListSequence<const char*>* list_seq_str;
    void SetUp() override {
        linked_int = new LinkedList<int>(list_data_int, 6);
        list_seq_int = new MutableListSequence<int>(*linked_int);
        list_seq_str = new MutableListSequence<const char*>(list_data_str, 4);
    }
    void TearDown() override {
        delete linked_int;
        delete list_seq_int;
        delete list_seq_str;
    }
};

class SequenceFixture : public testing::Test {
protected:
    int data[4] = {10, 20, 30, 40};
    MutableArraySequence<int>* array_seq;
    MutableListSequence<int>* list_seq;
    void SetUp() override {
        array_seq = new MutableArraySequence<int>(data, 4);
        list_seq = new MutableListSequence<int>(data, 4);
    }
    void TearDown() override {
        delete array_seq;
        delete list_seq;
    }
};

class StackFixture : public testing::Test {
protected:
    Stack<int>* stack_int;
    void SetUp() override {
        stack_int = new Stack<int>();
        stack_int->push(1);
        stack_int->push(2);
        stack_int->push(3);
    }
    void TearDown() override {
        delete stack_int;
    }
};

class PairFixture : public testing::Test {
protected:
    Pair<int, std::string>* pair;
    void SetUp() override {
        pair = new Pair<int, std::string>(7, std::string("seven"));
    }
    void TearDown() override {
        delete pair;
    }
};

class TupleFixture : public testing::Test {
protected:
    Tuple<int, std::string, double>* triple;
    void SetUp() override {
        triple = new Tuple<int, std::string, double>(1, std::string("a"), 2.5);
    }
    void TearDown() override {
        delete triple;
    }
};

class PersonFixture : public testing::Test {
protected:
    Person* person;
    void SetUp() override {
        person = new Person("Ivan", "Ivanov", 2000, 7u, "Petrovich");
    }
    void TearDown() override {
        delete person;
    }
};

class ComplexFixture : public testing::Test {
protected:
    Complex* value;
    void SetUp() override {
        value = new Complex(1.5, -2.0);
    }
    void TearDown() override {
        delete value;
    }
};

class BPlusTreeFixture : public testing::Test {
protected:
    BPlusTree<int, int>* tree;
    void SetUp() override {
        tree = new BPlusTree<int, int>(2);
        for (int i = 1; i <= 20; ++i) {
            tree->Add(i, i * 10);
        }
    }
    void TearDown() override {
        delete tree;
    }
};

class IDictionaryFixture : public testing::Test {
protected:
    IDictionary<int, int>* dict;
    void SetUp() override {
        dict = new BPlusTree<int, int>(2);
        dict->Add(1, 10);
        dict->Add(2, 20);
        dict->Add(3, 30);
    }
    void TearDown() override {
        delete dict;
    }
};
