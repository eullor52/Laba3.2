#include "fixtures.hpp"
#include <gtest/gtest.h>
#include "../include/exceptions.h"
#include <string>

TEST(ExceptionTest, ctor_from_cstr) {
    Exception e("boom");
    EXPECT_STREQ(e.what(), "boom");
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем Exception(const char*).\n";
        std::cerr << "Ожидалось boom, получено " << e.what() << "\n\n";
    }
}

TEST(ExceptionTest, ctor_from_null) {
    Exception e(static_cast<const char*>(nullptr));
    EXPECT_STREQ(e.what(), "");
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем Exception(nullptr).\n";
        std::cerr << "what() = \"" << e.what() << "\"\n\n";
    }
}

TEST(ExceptionTest, ctor_from_string) {
    Exception e(std::string("error"));
    EXPECT_STREQ(e.what(), "error");
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем Exception(std::string).\n";
        std::cerr << "Ожидалось error, получено " << e.what() << "\n\n";
    }
}

TEST(ExceptionTest, out_of_range) {
    OutOfRangeException e("idx");
    EXPECT_STREQ(e.what(), "idx");
    EXPECT_THROW(throw OutOfRangeException(std::string("range")), OutOfRangeException);
}

TEST(ExceptionTest, invalid_argument) {
    InvalidArgumentException e("bad");
    EXPECT_STREQ(e.what(), "bad");
    EXPECT_THROW(throw InvalidArgumentException(std::string("arg")), InvalidArgumentException);
}

TEST(ExceptionTest, length_error) {
    LengthErrorException e("len");
    EXPECT_STREQ(e.what(), "len");
    EXPECT_THROW(throw LengthErrorException(std::string("length")), LengthErrorException);
}

TEST(ExceptionTest, logic_error) {
    LogicErrorException e("logic");
    EXPECT_STREQ(e.what(), "logic");
    EXPECT_THROW(throw LogicErrorException(std::string("logic")), LogicErrorException);
}

TEST(ExceptionTest, dereference_null) {
    DereferenceNullException e("null");
    EXPECT_STREQ(e.what(), "null");
    EXPECT_THROW(throw DereferenceNullException(std::string("deref")), DereferenceNullException);
}

TEST(ExceptionTest, catch_as_base) {
    try {
        throw OutOfRangeException("base");
    } catch (const Exception& e) {
        EXPECT_STREQ(e.what(), "base");
    }
}
