#pragma once

inline Person::Person(const std::string& fName, const std::string& lName, int year, unsigned i, const std::string& mName)
    : firstName(fName), lastName(lName), middleName(mName), birthYear(year), id(i) {}

inline Person::Person(const char* fName, const char* lName, int year, unsigned i, const char* mName)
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

inline const std::string& Person::getFirstName() const {
    return firstName;
}

inline const std::string& Person::getLastName() const {
    return lastName;
}

inline const std::string& Person::getMiddleName() const {
    return middleName;
}

inline int Person::getBirthYear() const {
    return birthYear;
}

inline unsigned Person::getAge(int year) const {
    if (year < birthYear) return 0;
    return static_cast<unsigned>(year - birthYear);
}

inline unsigned Person::getId() const {
    return id;
}

inline std::string Person::getFullName() const {
    if (middleName.empty()) {
        return firstName + " " + lastName;
    }
    return firstName + " " + middleName + " " + lastName;
}

inline std::string Person::getFIO() const {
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
