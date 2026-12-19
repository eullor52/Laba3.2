#pragma once

inline Exception::Exception(const char* message) {
    if (!message)
        errorMessage = "";
    else
        errorMessage = message;
}

inline Exception::Exception(const std::string& message)
    : errorMessage(message) {}

inline const char* Exception::what() const {
        return errorMessage.c_str();
}

inline OutOfRangeException::OutOfRangeException(const char* message) : Exception(message) {}
inline OutOfRangeException::OutOfRangeException(const std::string& message)
    : Exception(message) {}

inline InvalidArgumentException::InvalidArgumentException(const char* message) : Exception(message) {}
inline InvalidArgumentException::InvalidArgumentException(const std::string& message)
    : Exception(message) {}

inline LengthErrorException::LengthErrorException(const char* message) : Exception(message) {}
inline LengthErrorException::LengthErrorException(const std::string& message)
    : Exception(message) {}

inline LogicErrorException::LogicErrorException(const char* message) : Exception(message) {}
inline LogicErrorException::LogicErrorException(const std::string& message)
    : Exception(message) {}

inline DereferenceNullException::DereferenceNullException(const char* message) : Exception(message) {}
inline DereferenceNullException::DereferenceNullException(const std::string& message)
    : Exception(message) {}
