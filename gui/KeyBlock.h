#pragma once
#include <any>
#include <functional>
#include <string>

#include "IndexController.h"
#include "KeyPanel.h"

template <typename T>
struct KeyBlock {
    std::string name;
    std::function<std::any(const T&)> extractKey;
    std::function<KeyPanel*(QWidget*)> makePanel;
    std::function<std::unique_ptr<IndexController>(std::size_t)> makeIndex;
}
