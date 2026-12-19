#pragma once

inline Complex::Complex() : realPart(0), imaginaryPart(0) {}

inline Complex::Complex(double real, double imaginary) : realPart(real), imaginaryPart(imaginary) {}

inline double Complex::getReal() const {
    return realPart;
}

inline double Complex::getImaginary() const {
    return imaginaryPart;
}

inline bool Complex::operator==(const Complex& other) const {
    return realPart == other.realPart && imaginaryPart == other.imaginaryPart;
}

inline bool Complex::operator!=(const Complex& other) const {
    return !(*this == other);
}
