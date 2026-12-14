#pragma once
#include "mainwindow.h"
#include "TypedModul.h"
#include "../include/exceptions.h"
#include <QSpinBox>

class personIdKeyPanel : public KeyPanel {
private:
    QSpinBox* idBox = nullptr;

public:
    explicit personIdKeyPanel(QWidget* parent = nullptr);
    ~personIdKeyPanel() override = default;

    std::any ParseKey() const override;
    void Clean() override;
};

class personComplexKeyPanel : public KeyPanel {
private:
    QSpinBox *birthYearBox = nullptr;
    QLineEdit *nameEdit = nullptr;
public:
    explicit personComplexKeyPanel(QWidget* parent = nullptr);
    ~personComplexKeyPanel() override = default;

    std::any ParseKey() const override;
    void Clean() override;
};

class personValuePanel : public ValuePanel {
private:
    QSpinBox *birthYearBox = nullptr;
    QLineEdit *firstNameEdit = nullptr;
    QLineEdit *lastNameEdit = nullptr;
    QSpinBox *idBox = nullptr;
public:
    explicit personValuePanel(QWidget* parent = nullptr);
    ~personValuePanel() override = default;

    std::any ParseValue() const override;
    void Clean() override;
};


struct PersonModul : TypedModul {

public:
    KeyPanel* getKeyPanel(char mode, QWidget* parent) override {
        if (mode == 1) {
            return new personIdKeyPanel(parent);
        } else if (mode == 2) {
            return new personComplexKeyPanel(parent);
        } else {
            throw LogicErrorException("Неверный значение mode");
        }
    }

    ValuePanel* getValuePanel(QWidget* parent) override {
        return new personValuePanel(parent);
    }

    DataManager* getDataStorage() override;
};