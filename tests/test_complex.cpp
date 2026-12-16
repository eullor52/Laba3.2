#include "fixtures.hpp"
#include <gtest/gtest.h>
#include "../include/Complex.h"

TEST_F(ComplexFixture, default_constructor) {
    Complex z;
    EXPECT_DOUBLE_EQ(z.getReal(), 0.0);
    EXPECT_DOUBLE_EQ(z.getImaginary(), 0.0);
}

TEST_F(ComplexFixture, value_constructor) {
    EXPECT_DOUBLE_EQ(value->getReal(), 1.5);
    EXPECT_DOUBLE_EQ(value->getImaginary(), -2.0);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем Complex(real, imag).\n";
        std::cerr << "real = " << value->getReal()
                  << ", imag = " << value->getImaginary() << "\n\n";
    }
}

TEST_F(ComplexFixture, get_real) {
    EXPECT_DOUBLE_EQ(value->getReal(), 1.5);
}

TEST_F(ComplexFixture, get_imaginary) {
    EXPECT_DOUBLE_EQ(value->getImaginary(), -2.0);
}

TEST_F(ComplexFixture, equal) {
    Complex other(1.5, -2.0);
    EXPECT_TRUE(*value == other);
    EXPECT_FALSE(*value != other);
}

TEST_F(ComplexFixture, not_equal) {
    Complex other(0.0, -2.0);
    EXPECT_TRUE(*value != other);
    EXPECT_FALSE(*value == other);
}
