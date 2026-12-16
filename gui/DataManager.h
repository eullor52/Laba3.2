#pragma once

#include <any>
#include <cstddef>
#include "../include/BPlusTreeSnapshot.hpp"
#include "ValuePanel.h"

class DataManager {
public:
    virtual ~DataManager() = default;

    virtual void BuildIndex(std::size_t) = 0;

    virtual void Add(const std::any&) = 0;
    virtual void Remove(const std::any&) = 0;

    [[nodiscard]] virtual std::string GetFormatted(const std::any&) const = 0;
    [[nodiscard]] virtual std::string GetFormattedRange(const std::any&, const std::any&) const = 0;

    [[nodiscard]] virtual std::string FormatArray() const = 0;

    [[nodiscard]] virtual std::size_t GetCount() const = 0;

    [[nodiscard]] virtual bool IsIndexBuilt() const = 0;

    virtual void Generate(std::size_t) = 0;

    virtual void Clean() = 0;

    virtual void SetActiveKey(std::size_t) = 0;

    [[nodiscard]] virtual BPlusTreeSnapshot GetIndexSnapshot() const = 0;
};