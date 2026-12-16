#include "fixtures.hpp"
#include <gtest/gtest.h>
#include "../include/Person.hpp"

TEST_F(PersonFixture, default_constructor) {
    Person p;
    EXPECT_EQ(p.getFirstName(), "");
    EXPECT_EQ(p.getLastName(), "");
    EXPECT_EQ(p.getMiddleName(), "");
    EXPECT_EQ(p.getBirthYear(), 0);
    EXPECT_EQ(p.getId(), 0u);
}

TEST_F(PersonFixture, string_constructor) {
    EXPECT_EQ(person->getFirstName(), "Ivan");
    EXPECT_EQ(person->getLastName(), "Ivanov");
    EXPECT_EQ(person->getMiddleName(), "Petrovich");
    EXPECT_EQ(person->getBirthYear(), 2000);
    EXPECT_EQ(person->getId(), 7u);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем конструктор Person.\n";
        std::cerr << person->getFullName() << ", id=" << person->getId() << "\n\n";
    }
}

TEST_F(PersonFixture, string_constructor_without_middle) {
    Person p(std::string("Anna"), std::string("Petrova"), 1999, 3u);
    EXPECT_EQ(p.getMiddleName(), "");
    EXPECT_EQ(p.getFullName(), "Anna Petrova");
}

TEST_F(PersonFixture, cstr_constructor) {
    Person p("Petr", "Sidorov", 1980, 11u, "Ivanovich");
    EXPECT_EQ(p.getFirstName(), "Petr");
    EXPECT_EQ(p.getLastName(), "Sidorov");
    EXPECT_EQ(p.getMiddleName(), "Ivanovich");
}

TEST_F(PersonFixture, cstr_constructor_nulls) {
    Person p(static_cast<const char*>(nullptr), static_cast<const char*>(nullptr), 1970, 1u);
    EXPECT_EQ(p.getFirstName(), "");
    EXPECT_EQ(p.getLastName(), "");
    EXPECT_EQ(p.getMiddleName(), "");
}

TEST_F(PersonFixture, get_age) {
    EXPECT_EQ(person->getAge(2026), 26u);
    EXPECT_EQ(person->getAge(2000), 0u);
    EXPECT_EQ(person->getAge(1990), 0u);
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем getAge.\n";
        std::cerr << "getAge(2026) = " << person->getAge(2026) << "\n\n";
    }
}

TEST_F(PersonFixture, get_full_name) {
    EXPECT_EQ(person->getFullName(), "Ivan Petrovich Ivanov");
}

TEST_F(PersonFixture, get_fio) {
    EXPECT_EQ(person->getFIO(), "Ivanov I.P.");
    if (testing::Test::HasFailure()) {
        std::cerr << "\nТестируем getFIO.\n";
        std::cerr << "Ожидалось Ivanov I.P., получено " << person->getFIO() << "\n\n";
    }
}

TEST_F(PersonFixture, get_fio_without_middle) {
    Person p("Anna", "Petrova", 1999, 3u);
    EXPECT_EQ(p.getFIO(), "Petrova A.");
}
