#pragma once
#include <QTextEdit>

#include "BPlusTree.hpp"

template<typename TValue, typename TKey>
TypedDataManager<TValue, TKey>::TypedDataManager(std::function<TValue()> g, std::function<TValue()> f,
    std::function<TKey(const TValue &)> k) : generator(g), keyGenerator(k), formatter(f) {}

template<typename TValue, typename TKey>
ExecutionInfo TypedDataManager<TValue, TKey>::BuildIndex(std::size_t t) {
    ExecutionInfo result;
    auto start = std::chrono::steady_clock::now();

    IDictionary<TKey, size_t>* tmp = new BPlusTree<TKey, size_t>();

    try {
        for (size_t i = 0; i < data.GetLength(); i++) {
            TKey key = keyGenerator(data.Get(i));
            tmp->Insert(key, i);
        }
    } catch (Exception& e) {
        result.message = e.what();
        result.success = false;
        return result;
    }

    isIndexBuilt = true;

    auto end = std::chrono::steady_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    result.executionTime_ms = static_cast<double>(ms.count());
    result.success = true;
    result.message = "Индексы построены (t = " + QString::number(t) + ")";
    return result;
}

template<typename TValue, typename TKey>
ExecutionInfo TypedDataManager<TValue, TKey>::Remove(const std::any &key, QTextEdit *arrayEdit) {
    if (!arrayEdit) {
        return (ExecutionInfo){0.0,
            "В параметры метода передан нулевой указатель", false};
    }
    auto typedKey = std::any_cast<TKey>(key);
    auto start = std::chrono::steady_clock::now();
    if (isIndexBuilt) {
        try {
            std::size_t indexToRemove = dict->Get(typedKey);
            data.Remove(indexToRemove);
            dict->remove(typedKey);
        } catch (Exception &e) {
            return (ExecutionInfo){0.0, e.what(), false};
        }
    } else {
        std::size_t indexToRemove = 0;

        try {
            while (keyGenerator(data.Get(indexToRemove)) != typedKey) {
                ++indexToRemove;
            }
            data.remove(typedKey);
        } catch (Exception &e) {
            return (ExecutionInfo){0.0, "Элемент не найден", false};
        }
    }
    auto end = std::chrono::steady_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    QString arrayString = getFormattedArray();
    arrayEdit->setText(arrayString);
    QString massage = "Элемент успешно удален.";
    return (ExecutionInfo){static_cast<double>(ms.count()), massage, false};

}

template<typename TValue, typename TKey>
ExecutionInfo TypedDataManager<TValue, TKey>::Add(const std::any &item, QTextEdit* arrayEdit) {
    if (!arrayEdit) {
        return (ExecutionInfo){0.0,
            "В параметры метода передан нулевой указатель", false};
    }
    auto value = std::any_cast<TValue>(item);
    auto start = std::chrono::steady_clock::now();
    try {
        data.Append(value);
        if (isIndexBuilt) {
            dict->Add(keyGenerator(value), data.GetLength() - 1);
        }
    } catch (Exception &e) {
        return (ExecutionInfo){0.0, e.what(), false};
    }
    QString arrayString = getFormattedArray();
    arrayEdit->setText(arrayString);
    auto end = std::chrono::steady_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    QString message = "Элемент успешно добавлен";
    return (ExecutionInfo){static_cast<double>(ms.count()), message, false};
}

template<typename TValue, typename TKey>
ExecutionInfo TypedDataManager<TValue, TKey>::Get(const std::any &key, QTextEdit* resultEdit) const {
    if (!resultEdit) {
        return (ExecutionInfo){0.0,
            "В параметры метода передан нулевой указатель", false};
    }
    auto typedKey = std::any_cast<TKey>(key);
    TValue result;
    if (isIndexBuilt) {
        try {
            std::size_t indexToGet = dict->Get(typedKey);
            result = dict->Get(indexToGet);
        } catch (Exception &e) {
            return (ExecutionInfo){0.0, e.what(), false};
        }
    } else {
        try {
            std::size_t indexToGet = 0;
        }
    }
}

template<typename TValue, typename TKey>
ExecutionInfo TypedDataManager<TValue, TKey>::GetRange(const std::any &start, const std::any &end) {
}

template<typename TValue, typename TKey>
ExecutionInfo TypedDataManager<TValue, TKey>::Generate(std::size_t count) {
}

template<typename TValue, typename TKey>
ExecutionInfo TypedDataManager<TValue, TKey>::Clean() {
}

template<typename TValue, typename TKey>
KeyPanel * TypedDataManager<TValue, TKey>::getKeyPanel(QWidget *parent) {
}

template<typename TValue, typename TKey>
ValuePanel * TypedDataManager<TValue, TKey>::getValuePanel(QWidget *parent) {
}