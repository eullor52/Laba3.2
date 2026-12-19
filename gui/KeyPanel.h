#pragma once

#include <any>
#include <QWidget>

class KeyPanel : public QWidget {
    Q_OBJECT
public:
    explicit KeyPanel(QWidget* parent = nullptr);
    ~KeyPanel() override = default;

    [[nodiscard]] virtual std::any ParseKey() const = 0;
    virtual void Clean() = 0;
};

#include "KeyPanel.tpp"
