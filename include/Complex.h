#pragma once

class Complex {
private:
    double realPart;
    double imaginaryPart;
public:
    Complex();
    Complex(double real, double imaginary);

    double getReal() const;
    double getImaginary() const;

    bool operator==(const Complex& other) const;
    bool operator!=(const Complex& other) const;
};

#include "Complex.tpp"
