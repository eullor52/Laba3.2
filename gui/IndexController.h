#pragma once
#include <any>
#include <memory>

#include "../include/BPlusTreeSnapshot.hpp"
#include "../include/Sequence.hpp"

class IndexController {
public:
    virtual ~IndexController() = default;

    [[nodiscard]] virtual std::size_t GetIndex(const std::any&) const = 0;
    virtual void Insert(const std::any&, std::size_t) = 0;
    virtual void Remove(const std::any&) = 0;
    [[nodiscard]] virtual std::unique_ptr<Sequence<std::size_t>> GetRange(const std::any&, const std::any&) const = 0;
    [[nodiscard]] virtual BPlusTreeSnapshot GetSnapshot() const = 0;
};