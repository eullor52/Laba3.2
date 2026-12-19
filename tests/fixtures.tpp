#pragma once

inline void DynamicArrayFixture::SetUp() {
    array_int = new DynamicArray<int>(data_int, 6);
    array_str = new DynamicArray<const char*>(data_str, 6);
}

inline void DynamicArrayFixture::TearDown() {
    delete array_int;
    delete array_str;
}

inline void LinkedListFixture::SetUp() {
    linked_int = new LinkedList<int>(list_data_int, 5);
    linked_str = new LinkedList<const char*>(list_data_str, 3);
}

inline void LinkedListFixture::TearDown() {
    delete linked_int;
    delete linked_str;
}

inline void ArraySeqFixture::SetUp() {
    seq_int = new MutableArraySequence<int>(data, 4);
    seq_str = new MutableArraySequence<const char*>(str_data, 2);
}

inline void ArraySeqFixture::TearDown() {
    delete seq_int;
    delete seq_str;
}

inline void ListSequenceFixture::SetUp() {
    linked_int = new LinkedList<int>(list_data_int, 6);
    list_seq_int = new MutableListSequence<int>(*linked_int);
    list_seq_str = new MutableListSequence<const char*>(list_data_str, 4);
}

inline void ListSequenceFixture::TearDown() {
    delete linked_int;
    delete list_seq_int;
    delete list_seq_str;
}

inline void SequenceFixture::SetUp() {
    array_seq = new MutableArraySequence<int>(data, 4);
    list_seq = new MutableListSequence<int>(data, 4);
}

inline void SequenceFixture::TearDown() {
    delete array_seq;
    delete list_seq;
}

inline void StackFixture::SetUp() {
    stack_int = new Stack<int>();
    stack_int->push(1);
    stack_int->push(2);
    stack_int->push(3);
}

inline void StackFixture::TearDown() {
    delete stack_int;
}

inline void PairFixture::SetUp() {
    pair = new Pair<int, std::string>(7, std::string("seven"));
}

inline void PairFixture::TearDown() {
    delete pair;
}

inline void TupleFixture::SetUp() {
    triple = new Tuple<int, std::string, double>(1, std::string("a"), 2.5);
}

inline void TupleFixture::TearDown() {
    delete triple;
}

inline void PersonFixture::SetUp() {
    person = new Person("Ivan", "Ivanov", 2000, 7u, "Petrovich");
}

inline void PersonFixture::TearDown() {
    delete person;
}

inline void ComplexFixture::SetUp() {
    value = new Complex(1.5, -2.0);
}

inline void ComplexFixture::TearDown() {
    delete value;
}

inline void BPlusTreeFixture::SetUp() {
    tree = new BPlusTree<int, int>(2);
    for (int i = 1; i <= 20; ++i) {
        tree->Add(i, i * 10);
    }
}

inline void BPlusTreeFixture::TearDown() {
    delete tree;
}

inline void IDictionaryFixture::SetUp() {
    dict = new BPlusTree<int, int>(2);
    dict->Add(1, 10);
    dict->Add(2, 20);
    dict->Add(3, 30);
}

inline void IDictionaryFixture::TearDown() {
    delete dict;
}
