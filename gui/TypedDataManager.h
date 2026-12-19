#pragma once

#include <functional>
#include <memory>
#include <string>

#include "../include/ArraySequence.hpp"
#include "../include/LinkedList.hpp"
#include "../include/ListSequence.hpp"
#include "../include/Sequence.hpp"
#include "DataManager.h"
#include "KeyBlock.h"

template <typename T>
class TypedDataManager : public DataManager {
private:
    LinkedList<KeyBlock<T>> dict;
    std::size_t active = 0;
    std::size_t lastT = 2;
    std::unique_ptr<IndexController> index;
    std::unique_ptr<Sequence<T>> data;
    std::function<std::string(T)> formatter;
    std::function<T()> generator;
    std::function<void()> resetGenerator;

    KeyBlock<T> ActiveKey() const;
    MutableArraySequence<T>& Data();
    const MutableArraySequence<T>& Data() const;
    std::size_t FindPosition(const std::any& key) const;

public:
    TypedDataManager(const LinkedList<KeyBlock<T>> &d,
        const std::function<std::string(T)> &f, const std::function<T()> &g,
        std::function<void()> reset = {});

    ~TypedDataManager() override = default;

    void BuildIndex(std::size_t t) override;

    void Add(const std::any &value) override;
    void Remove(const std::any &key) override;

    [[nodiscard]] std::string GetFormatted(const std::any &key) const override;
    [[nodiscard]] std::string GetFormattedRange(const std::any &start, const std::any &end) const override;
    [[nodiscard]] std::unique_ptr<Sequence<T>> GetRangeByScan(const std::any &start, const std::any &end) const;

    [[nodiscard]] std::string FormatArray() const override;

    [[nodiscard]] std::size_t GetCount() const override;

    [[nodiscard]] bool IsIndexBuilt() const override;

    void Generate(std::size_t count) override;

    void Clean() override;

    void SetActiveKey(std::size_t keyIndex) override;

    [[nodiscard]] BPlusTreeSnapshot GetIndexSnapshot() const override;
};

#include "TypedDataManager.tpp"
