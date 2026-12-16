#include "fixtures.hpp"
#include <gtest/gtest.h>
#include "../include/Tuple.hpp"
#include <string>

TEST_F(TupleFixture, default_constructor) {
    Tuple<int, int> t;
    EXPECT_EQ(get<0>(t), 0);
    EXPECT_EQ(get<1>(t), 0);
}

TEST_F(TupleFixture, value_constructor) {
    EXPECT_EQ(get<0>(*triple), 1);
    EXPECT_EQ(get<1>(*triple), "a");
    EXPECT_DOUBLE_EQ(get<2>(*triple), 2.5);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем конструктор Tuple.\n";
        std::cerr << get<0>(*triple) << " " << get<1>(*triple)
                  << " " << get<2>(*triple) << "\n\n";
    }
}

TEST_F(TupleFixture, get_mutable) {
    get<0>(*triple) = 9;
    EXPECT_EQ(get<0>(*triple), 9);
}

TEST_F(TupleFixture, get_const) {
    const Tuple<int, std::string, double>& ref = *triple;
    EXPECT_EQ(get<0>(ref), 1);
    EXPECT_EQ(get<1>(ref), "a");
}

TEST_F(TupleFixture, empty_tuple_equal) {
    Tuple<> a;
    Tuple<> b;
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_FALSE(a < b);
}

TEST_F(TupleFixture, equal) {
    Tuple<int, std::string, double> other(1, std::string("a"), 2.5);
    EXPECT_TRUE(*triple == other);
    EXPECT_FALSE(*triple != other);
}

TEST_F(TupleFixture, not_equal) {
    Tuple<int, std::string, double> other(2, std::string("a"), 2.5);
    EXPECT_TRUE(*triple != other);
}

TEST_F(TupleFixture, less) {
    Tuple<int, std::string> a(1, std::string("a"));
    Tuple<int, std::string> b(1, std::string("b"));
    Tuple<int, std::string> c(2, std::string("a"));
    EXPECT_TRUE(a < b);
    EXPECT_TRUE(a < c);
    EXPECT_FALSE(c < a);
}

TEST_F(TupleFixture, greater) {
    Tuple<int, std::string> a(1, std::string("a"));
    Tuple<int, std::string> b(2, std::string("a"));
    EXPECT_TRUE(b > a);
    EXPECT_FALSE(a > b);
}

TEST_F(TupleFixture, less_equal_greater_equal) {
    Tuple<int> a(1);
    Tuple<int> b(1);
    Tuple<int> c(2);
    EXPECT_TRUE(a <= b);
    EXPECT_TRUE(a >= b);
    EXPECT_TRUE(a <= c);
    EXPECT_TRUE(c >= a);
}

TEST_F(TupleFixture, lexicographic_composite_key) {
    Tuple<std::string, int> ann1998(std::string("Ann"), 1998);
    Tuple<std::string, int> ann2001(std::string("Ann"), 2001);
    Tuple<std::string, int> bob1999(std::string("Bob"), 1999);
    EXPECT_TRUE(ann1998 < ann2001);
    EXPECT_TRUE(ann2001 < bob1999);
}
