#pragma once

#include <memory>
#include <string>

#include "../include/ArraySequence.hpp"
#include "DataManager.h"
#include "KeyPanel.h"
#include "ValuePanel.h"

struct TypedModul {
    virtual ~TypedModul() = default;

    [[nodiscard]] virtual std::string GetTypeName() const = 0;
    [[nodiscard]] virtual MutableArraySequence<std::string> GetKeyNames() const = 0;

    virtual std::unique_ptr<DataManager> CreateDataManager() = 0;
    virtual ValuePanel* CreateValuePanel(QWidget* parent) = 0;
    virtual KeyPanel* CreateKeyPanel(std::size_t keyIndex, QWidget* parent) = 0;
};
