#pragma once

class Complex {
private:
    double realPart;
    double imaginaryPart;
public:
    Complex() : realPart(0), imaginaryPart(0) {}
    Complex(double real, double imaginary) : realPart(real), imaginaryPart(imaginary) {}

    double getReal() const { return realPart; }
    double getImaginary() const { return imaginaryPart; }

    bool operator==(const Complex& other) const {
        return realPart == other.realPart && imaginaryPart == other.imaginaryPart;
    }
    bool operator!=(const Complex& other) const {
        return !(*this == other);
    }
};