#pragma once

#include <any>
#include <QWidget>

class KeyPanel : public QWidget {
    Q_OBJECT
public:
    explicit KeyPanel(QWidget* parent = nullptr) : QWidget(parent) {}
    ~KeyPanel() override = default;

    [[nodiscard]] virtual std::any ParseKey() const = 0;
    virtual void Clean() = 0;
};