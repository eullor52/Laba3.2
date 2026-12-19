#pragma once

#include <memory>

#include "../include/BPlusTree.hpp"
#include "IndexController.h"

template <typename T>
class TypedIndexController : public IndexController {
private:
    std::unique_ptr<BPlusTree<T, std::size_t>> dictionary;

public:
    TypedIndexController(std::size_t t);
    ~TypedIndexController() override = default;

    [[nodiscard]] std::size_t GetIndex(const std::any &key) const override;
    [[nodiscard]] std::unique_ptr<Sequence<std::size_t>> GetRange(const std::any &start, const std::any &end) const override;

    void Insert(const std::any &key, std::size_t index) override;
    void Remove(const std::any &key) override;
    [[nodiscard]] BPlusTreeSnapshot GetSnapshot() const override;
};

#include "TypedIndexController.tpp"
