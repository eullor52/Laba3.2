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

    Person(const std::string& fName, const std::string& lName, int year, unsigned i, const std::string& mName = "")
        : firstName(fName), lastName(lName), middleName(mName), birthYear(year), id(i) {}

    Person(const char* fName, const char* lName, int year, unsigned i, const char* mName = nullptr)
        : birthYear(year), id(i) {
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
            if (!mName) {
                middleName = "";
            } else {
                middleName = mName;
            }
        }

    const std::string& getFirstName() const {
        return firstName;
    }

    const std::string& getLastName() const {
        return lastName;
    }

    const std::string& getMiddleName() const {
        return middleName;
    }

    int getBirthYear() const {
        return birthYear;
    }

    unsigned getAge(int year) const {
        if (year < birthYear) return 0;
        return static_cast<unsigned>(year - birthYear);
    }

    unsigned getId() const {
        return id;
    }

    std::string getFullName() const {
        if (middleName.empty()) {
            return firstName + " " + lastName;
        }
        return firstName + " " + middleName + " " + lastName;
    }

    std::string getFIO() const {
        std::string fio = lastName;
        if (!firstName.empty()) {
            fio += " ";
            fio += firstName.front();
            fio += ".";
        }
        if (!middleName.empty()) {
            fio += middleName.front();
            fio += ".";
        }
        return fio;
    }
};