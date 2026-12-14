#include "PersonModul.h"
#include <QLineEdit>
#include <QLabel>
#include <QGroupBox>
#include "../include/Tuple.hpp"
#include "../include/Person.hpp"

personIdKeyPanel::personIdKeyPanel(QWidget *parent) : KeyPanel(parent) {
    auto *mainLayout = new QVBoxLayout(this);
    auto *groupBox = new QGroupBox("Ввод ключа (ID)");
    auto *groupLayout = new QVBoxLayout(groupBox);

    auto *idLabel = new QLabel("ID");

    idBox = new QSpinBox();
    idBox->setMinimum(0);
    idBox->setMaximum(1000);
    idBox->setValue(0);

    groupLayout->addWidget(idLabel);
    groupLayout->addWidget(idBox);

    groupBox->setLayout(groupLayout);
    mainLayout->addWidget(groupBox);
}

std::any personIdKeyPanel::ParseKey() const {
    uint8_t result = static_cast<uint8_t>(idBox->value());
    return std::any_cast<std::any>(result);
}

void personIdKeyPanel::Clean() {
    idBox->setValue(0);
}

personComplexKeyPanel::personComplexKeyPanel(QWidget *parent) : KeyPanel(parent) {
    auto *mainLayout = new QVBoxLayout(this);
    auto *groupBox = new QGroupBox("Ввод ключа (год рождения + имя)");
    auto *groupLayout = new QVBoxLayout();

    auto *nameLabel = new QLabel("Имя");
    nameEdit = new QLineEdit(this);

    auto *birthYearLabel = new QLabel("Год рождения");
    birthYearBox = new QSpinBox(this);
    birthYearBox->setMinimum(1949);
    birthYearBox->setMaximum(2026);
    birthYearBox->setValue(2000);

    groupLayout->addWidget(nameLabel);
    groupLayout->addWidget(nameEdit);
    groupLayout->addWidget(birthYearLabel);
    groupLayout->addWidget(birthYearBox);

    groupBox->setLayout(groupLayout);
    mainLayout->addWidget(groupBox);
}


std::any personComplexKeyPanel::ParseKey() const {
    auto name = nameEdit->text().toStdString();
    auto year = static_cast<uint8_t>(birthYearBox->value());

    Tuple<std::string, uint8_t> result(name, year);

    return any_cast<std::any>(result);
}

void personComplexKeyPanel::Clean() {
    birthYearBox->setValue(2000);
    nameEdit->setText("");
}


personValuePanel::personValuePanel(QWidget *parent) : ValuePanel(parent) {
    auto *mainLayout = new QVBoxLayout(this);
    auto *groupBox = new QGroupBox("Ввод персоны");
    auto *groupLayout = new QVBoxLayout();

    auto *firstNameLabel = new QLabel("Имя");
    firstNameEdit = new QLineEdit();

    auto *lastNameLabel = new QLabel("Фамилия");
    lastNameEdit = new QLineEdit();

    auto *birthYearLabel = new QLabel("Год рождения");
    birthYearBox = new QSpinBox();
    birthYearBox->setMinimum(1949);
    birthYearBox->setMaximum(2026);
    birthYearBox->setValue(2000);

    auto *idLabel = new QLabel("ID");
    idBox = new QSpinBox();
    idBox->setMinimum(0);
    idBox->setMaximum(1000);
    idBox->setValue(0);

    groupLayout->addWidget(idLabel);
    groupLayout->addWidget(idBox);
    groupLayout->addWidget(firstNameLabel);
    groupLayout->addWidget(firstNameEdit);
    groupLayout->addWidget(lastNameLabel);
    groupLayout->addWidget(lastNameEdit);
    groupLayout->addWidget(birthYearLabel);
    groupLayout->addWidget(birthYearBox);

    groupBox->setLayout(groupLayout);
    mainLayout->addWidget(groupBox);
}

std::any personValuePanel::ParseValue() const {
    std::string firstName = firstNameEdit->text().toStdString();
    std::string lastName = lastNameEdit->text().toStdString();
    auto year = static_cast<uint8_t>(birthYearBox->value());
    auto id = static_cast<unsigned>(idBox->value());

    Person result(firstName, lastName, year, id);

    return std::any_cast<std::any>(result);
}

void personValuePanel::Clean() {
    firstNameEdit->setText("");
    lastNameEdit->setText("");
    birthYearBox->setValue(2000);
    idBox->setValue(0);
}