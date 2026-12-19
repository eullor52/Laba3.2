#pragma once 
#include <string>

class Person {
private:
    std::string firstName;
    std::string lastName;
    std::string middleName;
    int birthYear = 0;
    unsigned id = 0;
public:
    Person() = default;

    Person(const std::string& fName, const std::string& lName, int year, unsigned i, const std::string& mName = "");
    Person(const char* fName, const char* lName, int year, unsigned i, const char* mName = nullptr);

    const std::string& getFirstName() const;
    const std::string& getLastName() const;
    const std::string& getMiddleName() const;
    int getBirthYear() const;
    unsigned getAge(int year) const;
    unsigned getId() const;
    std::string getFullName() const;
    std::string getFIO() const;
};

#include "Person.tpp"
