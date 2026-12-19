#pragma once

#include <any>
#include <QWidget>

class ValuePanel : public QWidget {
    Q_OBJECT

public:
    explicit ValuePanel(QWidget* parent = nullptr);
    ~ValuePanel() override = default;

    [[nodiscard]] virtual std::any ParseValue() const = 0;
    virtual void Clean() = 0;
};

#include "ValuePanel.tpp"
