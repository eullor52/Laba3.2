#include "fixtures.hpp"
#include <gtest/gtest.h>
#include "../include/BPlusTree.hpp"
#include "../include/ListSequence.hpp"
#include "../include/Tuple.hpp"
#include <memory>
#include <string>
#include <vector>

TEST_F(BPlusTreeFixture, constructor_default_t) {
    BPlusTree<int, int> t;
    EXPECT_EQ(t.GetCount(), 0);
    EXPECT_FALSE(t.ContainsKey(1));
}

TEST_F(BPlusTreeFixture, constructor_invalid_t) {
    EXPECT_THROW((BPlusTree<int, int>(1)), InvalidArgumentException);
    EXPECT_THROW((BPlusTree<int, int>(0)), InvalidArgumentException);
}

TEST_F(BPlusTreeFixture, get) {
    EXPECT_EQ(tree->Get(1), 10);
    EXPECT_EQ(tree->Get(20), 200);
    EXPECT_EQ(tree->Get(11), 110);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем BPlusTree::Get.\n";
        std::cerr << "Get(11) = " << tree->Get(11) << "\n\n";
    }
}

TEST_F(BPlusTreeFixture, get_missing) {
    EXPECT_THROW(tree->Get(21), LogicErrorException);
}

TEST_F(BPlusTreeFixture, get_empty) {
    BPlusTree<int, int> empty(2);
    EXPECT_THROW(empty.Get(1), LogicErrorException);
}

TEST_F(BPlusTreeFixture, contains_key) {
    EXPECT_TRUE(tree->ContainsKey(1));
    EXPECT_TRUE(tree->ContainsKey(20));
    EXPECT_FALSE(tree->ContainsKey(0));
    EXPECT_FALSE(tree->ContainsKey(21));
}

TEST_F(BPlusTreeFixture, contains_key_empty) {
    BPlusTree<int, int> empty(2);
    EXPECT_FALSE(empty.ContainsKey(1));
}

TEST_F(BPlusTreeFixture, add) {
    tree->Add(21, 210);
    EXPECT_TRUE(tree->ContainsKey(21));
    EXPECT_EQ(tree->Get(21), 210);
    EXPECT_EQ(tree->GetCount(), 21);
}

TEST_F(BPlusTreeFixture, add_duplicate) {
    EXPECT_THROW(tree->Add(5, 0), LogicErrorException);
    EXPECT_EQ(tree->GetCount(), 20);
}

TEST_F(BPlusTreeFixture, add_reverse_order) {
    BPlusTree<int, int> rev(3);
    for (int i = 30; i >= 1; --i) {
        rev.Add(i, i * 10);
    }
    EXPECT_EQ(rev.GetCount(), 30);
    EXPECT_EQ(rev.Get(1), 10);
    EXPECT_EQ(rev.Get(30), 300);
}

TEST_F(BPlusTreeFixture, remove) {
    tree->Remove(10);
    EXPECT_FALSE(tree->ContainsKey(10));
    EXPECT_EQ(tree->GetCount(), 19);
    EXPECT_TRUE(tree->ContainsKey(9));
    EXPECT_TRUE(tree->ContainsKey(11));
}

TEST_F(BPlusTreeFixture, remove_missing) {
    EXPECT_THROW(tree->Remove(99), LogicErrorException);
}

TEST_F(BPlusTreeFixture, remove_empty) {
    BPlusTree<int, int> empty(2);
    EXPECT_THROW(empty.Remove(1), LogicErrorException);
}

TEST_F(BPlusTreeFixture, remove_all) {
    for (int i = 1; i <= 20; ++i) {
        tree->Remove(i);
    }
    EXPECT_EQ(tree->GetCount(), 0);
    EXPECT_FALSE(tree->ContainsKey(1));
}

TEST_F(BPlusTreeFixture, remove_odds_then_evens) {
    for (int i = 1; i <= 20; i += 2) {
        tree->Remove(i);
    }
    EXPECT_EQ(tree->GetCount(), 10);
    for (int i = 2; i <= 20; i += 2) {
        EXPECT_TRUE(tree->ContainsKey(i));
        EXPECT_FALSE(tree->ContainsKey(i - 1));
    }
    for (int i = 20; i >= 2; i -= 2) {
        tree->Remove(i);
    }
    EXPECT_EQ(tree->GetCount(), 0);
}

TEST_F(BPlusTreeFixture, get_count) {
    EXPECT_EQ(tree->GetCount(), 20);
}

TEST_F(BPlusTreeFixture, get_capacity_throws) {
    EXPECT_THROW(tree->GetCapacity(), LogicErrorException);
}

TEST_F(BPlusTreeFixture, get_range) {
    std::unique_ptr<Sequence<int>> range = tree->GetRange(10, 15);
    ASSERT_NE(range, nullptr);
    EXPECT_NE(dynamic_cast<MutableListSequence<int>*>(range.get()), nullptr);
    EXPECT_EQ(range->GetLength(), 6);
    EXPECT_EQ(range->Get(0), 100);
    EXPECT_EQ(range->Get(5), 150);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем GetRange(10, 15).\n";
        std::cerr << "Длина = " << range->GetLength() << ", значения: ";
        for (size_t i = 0; i < range->GetLength(); ++i)
            std::cerr << range->Get(i) << " ";
        std::cerr << "\n\n";
    }
}

TEST_F(BPlusTreeFixture, get_range_single) {
    std::unique_ptr<Sequence<int>> range = tree->GetRange(7, 7);
    ASSERT_NE(range, nullptr);
    EXPECT_EQ(range->GetLength(), 1);
    EXPECT_EQ(range->Get(0), 70);
}

TEST_F(BPlusTreeFixture, get_range_inverted) {
    std::unique_ptr<Sequence<int>> range = tree->GetRange(15, 10);
    ASSERT_NE(range, nullptr);
    EXPECT_EQ(range->GetLength(), 0);
}

TEST_F(BPlusTreeFixture, get_range_empty_tree) {
    BPlusTree<int, int> empty(2);
    std::unique_ptr<Sequence<int>> range = empty.GetRange(1, 10);
    ASSERT_NE(range, nullptr);
    EXPECT_EQ(range->GetLength(), 0);
}

TEST_F(BPlusTreeFixture, get_range_outside) {
    std::unique_ptr<Sequence<int>> range = tree->GetRange(100, 200);
    ASSERT_NE(range, nullptr);
    EXPECT_EQ(range->GetLength(), 0);
}

TEST_F(BPlusTreeFixture, enumerator_walk) {
    int prev = -1;
    size_t walked = 0;
    for (auto it = tree->begin(); it != tree->end(); ++it) {
        EXPECT_GT(*it, prev);
        prev = *it;
        ++walked;
    }
    EXPECT_EQ(walked, 20);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем TreeEnumerator.\n";
        std::cerr << "Пройдено элементов: " << walked << "\n\n";
    }
}

TEST_F(BPlusTreeFixture, enumerator_empty) {
    BPlusTree<int, int> empty(2);
    EXPECT_FALSE(empty.begin() != empty.end());
}

TEST_F(BPlusTreeFixture, enumerator_star_end_throws) {
    auto it = tree->end();
    EXPECT_THROW(*it, LogicErrorException);
}

TEST_F(BPlusTreeFixture, tuple_keys) {
    BPlusTree<Tuple<std::string, int>, int> ct(2);
    ct.Add(Tuple<std::string, int>(std::string("Ann"), 2001), 1);
    ct.Add(Tuple<std::string, int>(std::string("Bob"), 1999), 2);
    ct.Add(Tuple<std::string, int>(std::string("Ann"), 1998), 3);
    EXPECT_EQ(ct.Get(Tuple<std::string, int>(std::string("Ann"), 2001)), 1);
    EXPECT_EQ(ct.GetCount(), 3);
    std::unique_ptr<Sequence<int>> range = ct.GetRange(
        Tuple<std::string, int>(std::string("Ann"), 0),
        Tuple<std::string, int>(std::string("Ann"), 3000));
    ASSERT_NE(range, nullptr);
    EXPECT_EQ(range->GetLength(), 2);
}

TEST_F(BPlusTreeFixture, person_values) {
    BPlusTree<unsigned, Person> people(2);
    people.Add(7u, Person("Ivan", "Ivanov", 2000, 7u, "Petrovich"));
    people.Add(3u, Person("Anna", "Petrova", 1999, 3u));
    EXPECT_EQ(people.Get(7u).getFIO(), "Ivanov I.P.");
    EXPECT_EQ(people.GetCount(), 2);
}

TEST_F(BPlusTreeFixture, complex_values) {
    BPlusTree<int, Complex> nums(2);
    nums.Add(1, Complex(1.0, 2.0));
    nums.Add(2, Complex(3.0, 4.0));
    EXPECT_TRUE(nums.Get(1) == Complex(1.0, 2.0));
}

TEST_F(BPlusTreeFixture, snapshot_empty) {
    BPlusTree<int, int> empty(2);
    BPlusTreeSnapshot shot = BPlusTreeSnapshotter<int, int>::Capture(empty);
    EXPECT_EQ(shot.count, 0u);
    EXPECT_EQ(shot.nodes.GetLength(), 0u);
    EXPECT_EQ(shot.root, -1);
}

TEST_F(BPlusTreeFixture, snapshot_after_split) {
    BPlusTree<unsigned, std::size_t> built(2);
    for (unsigned i = 1; i <= 10; ++i) {
        built.Add(i, i - 1);
    }
    BPlusTreeSnapshot shot = BPlusTreeSnapshotter<unsigned, std::size_t>::Capture(built);
    EXPECT_EQ(shot.count, 10u);
    EXPECT_GE(shot.nodes.GetLength(), 3u);
    EXPECT_EQ(shot.root, 0);
    const int n = static_cast<int>(shot.nodes.GetLength());
    int leaves = 0;
    for (int i = 0; i < n; ++i) {
        const BPlusNodeSnapshot node = shot.nodes.Get(static_cast<std::size_t>(i));
        for (std::size_t c = 0; c < node.children.GetLength(); ++c) {
            const int child = node.children.Get(c);
            EXPECT_GE(child, 0);
            EXPECT_LT(child, n);
        }
        EXPECT_TRUE(node.right == -1 || (node.right >= 0 && node.right < n));
        EXPECT_TRUE(node.left == -1 || (node.left >= 0 && node.left < n));
        if (node.leaf) {
            ++leaves;
            EXPECT_EQ(node.keys.GetLength(), node.values.GetLength());
        }
    }
    EXPECT_GE(leaves, 2);
}

TEST_F(BPlusTreeFixture, destructor_breaks_leaf_chain) {
    BPlusTree<int, int> big(2);
    for (int i = 0; i < 20000; ++i) {
        big.Add(i, i);
    }
    EXPECT_EQ(big.GetCount(), 20000u);
}
