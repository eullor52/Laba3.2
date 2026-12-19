#pragma once

#include <string>
#include <iostream>

class Exception {
    private:
        std::string errorMessage;
    public:
        Exception(const char* message);
        Exception(const std::string& message);
        const char* what() const;
};

class OutOfRangeException : public Exception {
    public:
        OutOfRangeException(const char* message);
        OutOfRangeException(const std::string& message);
};

class InvalidArgumentException : public Exception {
    public:
        InvalidArgumentException(const char* message);
        InvalidArgumentException(const std::string& message);
};

class LengthErrorException : public Exception {
    public:
        LengthErrorException(const char* message);
        LengthErrorException(const std::string& message);
};

class LogicErrorException : public Exception {
    public:
        LogicErrorException(const char* message);
        LogicErrorException(const std::string& message);
};

class DereferenceNullException : public Exception {
    public:
        DereferenceNullException(const char* message);
        DereferenceNullException(const std::string& message);
};

#include "exceptions.tpp"
