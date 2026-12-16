#include "fixtures.hpp"
#include <gtest/gtest.h>
#include "../include/IDictionary.hpp"
#include "../include/BPlusTree.hpp"
#include <memory>

TEST_F(IDictionaryFixture, get) {
    EXPECT_EQ(dict->Get(2), 20);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем IDictionary::Get.\n";
        std::cerr << "Ожидалось 20, получено " << dict->Get(2) << "\n\n";
    }
}

TEST_F(IDictionaryFixture, get_missing) {
    EXPECT_THROW(dict->Get(99), LogicErrorException);
}

TEST_F(IDictionaryFixture, contains_key) {
    EXPECT_TRUE(dict->ContainsKey(1));
    EXPECT_TRUE(dict->ContainsKey(3));
    EXPECT_FALSE(dict->ContainsKey(4));
}

TEST_F(IDictionaryFixture, add) {
    dict->Add(4, 40);
    EXPECT_TRUE(dict->ContainsKey(4));
    EXPECT_EQ(dict->Get(4), 40);
    EXPECT_EQ(dict->GetCount(), 4);
}

TEST_F(IDictionaryFixture, add_duplicate) {
    EXPECT_THROW(dict->Add(1, 100), LogicErrorException);
}

TEST_F(IDictionaryFixture, remove) {
    dict->Remove(2);
    EXPECT_FALSE(dict->ContainsKey(2));
    EXPECT_EQ(dict->GetCount(), 2);
    EXPECT_TRUE(dict->ContainsKey(1));
    EXPECT_TRUE(dict->ContainsKey(3));
}

TEST_F(IDictionaryFixture, remove_missing) {
    EXPECT_THROW(dict->Remove(99), LogicErrorException);
}

TEST_F(IDictionaryFixture, get_count) {
    EXPECT_EQ(dict->GetCount(), 3);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем IDictionary::GetCount.\n";
        std::cerr << "Ожидалось 3, получено " << dict->GetCount() << "\n\n";
    }
}

TEST_F(IDictionaryFixture, get_capacity_throws) {
    EXPECT_THROW(dict->GetCapacity(), LogicErrorException);
}

TEST_F(IDictionaryFixture, unique_ptr_polymorphism) {
    std::unique_ptr<IDictionary<int, int>> ptr = std::make_unique<BPlusTree<int, int>>(2);
    ptr->Add(5, 50);
    EXPECT_EQ(ptr->Get(5), 50);
    EXPECT_EQ(ptr->GetCount(), 1);
    ptr->Remove(5);
    EXPECT_EQ(ptr->GetCount(), 0);
}
