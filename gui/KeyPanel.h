#pragma once

#include <any>
#include <QWidget>

class KeyPanel : public QWidget {
    Q_OBJECT
public:
    explicit KeyPanel(QWidget* parent = nullptr) : QWidget(parent) {}
    virtual ~KeyPanel() = default;

    virtual std::any ParseKey() const = 0;
    virtual void Clean() = 0;
};