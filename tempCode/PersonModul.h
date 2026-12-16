#pragma once

#include <QLineEdit>
#include <QSpinBox>

#include "KeyPanel.h"
#include "TypedModul.h"
#include "ValuePanel.h"

class personIdKeyPanel : public KeyPanel {
private:
    QSpinBox* idBox = nullptr;

public:
    personIdKeyPanel(QWidget* parent = nullptr);
    ~personIdKeyPanel() override = default;

    std::any ParseKey() const override;
    void Clean() override;
};

class personComplexKeyPanel : public KeyPanel {
private:
    QSpinBox *birthYearBox = nullptr;
    QLineEdit *nameEdit = nullptr;
public:
    personComplexKeyPanel(QWidget* parent = nullptr);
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
    personValuePanel(QWidget* parent = nullptr);
    ~personValuePanel() override = default;

    std::any ParseValue() const override;
    void Clean() override;
};

struct PersonModul : TypedModul {
    [[nodiscard]] std::string GetTypeName() const override;
    [[nodiscard]] MutableArraySequence<std::string> GetKeyNames() const override;

    std::unique_ptr<DataManager> CreateDataManager() override;
    ValuePanel* CreateValuePanel(QWidget* parent) override;
    KeyPanel* CreateKeyPanel(std::size_t keyIndex, QWidget* parent) override;
};
