#include "fixtures.hpp"
#include <gtest/gtest.h>
#include "../include/Pair.hpp"
#include <string>
#include <utility>

TEST_F(PairFixture, default_constructor) {
    Pair<std::string, std::string> p;
    EXPECT_EQ(p.first, "");
    EXPECT_EQ(p.second, "");
}

TEST_F(PairFixture, value_constructor) {
    EXPECT_EQ(pair->first, 7);
    EXPECT_EQ(pair->second, "seven");
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем Pair(const T1&, const T2&).\n";
        std::cerr << "first = " << pair->first
                  << ", second = " << pair->second << "\n\n";
    }
}

TEST_F(PairFixture, move_constructor_values) {
    std::string a = "x";
    std::string b = "y";
    Pair<std::string, std::string> p(std::move(a), std::move(b));
    EXPECT_EQ(p.first, "x");
    EXPECT_EQ(p.second, "y");
}

TEST_F(PairFixture, copy_constructor) {
    Pair<int, std::string> copy(*pair);
    EXPECT_EQ(copy.first, pair->first);
    EXPECT_EQ(copy.second, pair->second);
}

TEST_F(PairFixture, copy_assignment) {
    Pair<int, std::string> copy;
    copy = *pair;
    EXPECT_EQ(copy.first, 7);
    EXPECT_EQ(copy.second, "seven");
}

TEST_F(PairFixture, move_constructor) {
    Pair<int, std::string> src(3, std::string("three"));
    Pair<int, std::string> dst(std::move(src));
    EXPECT_EQ(dst.first, 3);
    EXPECT_EQ(dst.second, "three");
}

TEST_F(PairFixture, move_assignment) {
    Pair<int, std::string> src(4, std::string("four"));
    Pair<int, std::string> dst;
    dst = std::move(src);
    EXPECT_EQ(dst.first, 4);
    EXPECT_EQ(dst.second, "four");
}

TEST_F(PairFixture, equal) {
    Pair<int, std::string> other(7, std::string("seven"));
    EXPECT_TRUE(*pair == other);
    EXPECT_FALSE(*pair != other);
}

TEST_F(PairFixture, not_equal) {
    Pair<int, std::string> other(8, std::string("seven"));
    EXPECT_TRUE(*pair != other);
    EXPECT_FALSE(*pair == other);
}
