#pragma once

#include <any>
#include <cstddef>
#include <functional>
#include <memory>
#include <string>

#include "IndexController.h"
#include "KeyPanel.h"

template <typename T>
struct KeyBlock {
    std::string name;
    std::function<KeyPanel*(QWidget*)> getPanel;
    std::function<std::any(const T&)> extractKey;
    std::function<std::unique_ptr<IndexController>(std::size_t)> makeIndex;
    std::function<bool(const T&, const std::any&)> matchesKey;
    std::function<bool(const T&, const std::any&, const std::any&)> inRange;
};