#pragma once 
#include <string>
#include <cstdint>

class Person {
private:
    std::string firstName;
    std::string lastName;
    uint8_t age;
    unsigned id;
public:
    Person(const std::string& fName, const std::string& lName, uint8_t a, unsigned i)
        : firstName(fName), lastName(lName), age(a), id(i) {}

    Person(const char* fName, const char* lName, uint8_t a, unsigned i)
        : age(a), id(i) {
            if (!fName) {
                firstName = "";
            } else {
                firstName = fName;
            }
            if (!lName) {
                lastName = "";
            } else {
                lastName = lName;
            }
        }

    const std::string& getFirstName() const {
        return firstName;
    }

    const std::string& getLastName() const {
        return lastName;
    }

    unsigned getAge() const {
        return age;
    }

    unsigned getId() const {
        return id;
    }

    std::string getFullName() const {
        return firstName + " " + lastName;
    }
};