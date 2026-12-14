#pragma once
#include <functional>

#include "ArraySequence.hpp"
#include "DataManager.h"
#include "IDictionary.hpp"
#include "KeyPanel.h"
#include <memory>

class QTextEdit;

template <typename TValue, typename TKey>
class TypedDataManager : public DataManager {
private:
    bool isIndexBuilt = false;
    MutableArraySequence<TValue> data;
    std::function<TValue()> generator;
    std::function<TValue()> formatter;
    std::function<TKey(const TValue&)> keyGenerator;
    std::unique_ptr<IDictionary<TKey, size_t>> dict;
public:
    TypedDataManager(std::function<TValue()> g, std::function<TValue()> f,
        std::function<TKey(const TValue&)> k);
    ~TypedDataManager() override = default;

    ExecutionInfo BuildIndex(std::size_t t) override;

    ExecutionInfo Add(const std::any& item, QTextEdit* arrayEdit) override;
    ExecutionInfo Remove(const std::any& key, QTextEdit* arrayEdit) override;

    ExecutionInfo Get(const std::any& index, QTextEdit* resultEdit) const override;
    ExecutionInfo GetRange(const std::any& start, const std::any& end) override;

    ExecutionInfo Generate(std::size_t count) override;
    ExecutionInfo Clean() override;

    KeyPanel* getKeyPanel(QWidget* parent) override;
    ValuePanel* getValuePanel(QWidget* parent) override;
};

#include "TypedDataManager.tpp"
