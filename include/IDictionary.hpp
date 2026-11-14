#pragma once

template <typename TKey, typename TValue>
class IDictionary {
public:;
    ~IDictionary() = default;

    virtual const TValue& Get(const TKey& key) const = 0;
    virtual bool ContainsKey(const TKey& key) const = 0;
    virtual void Add(const TKey& key, const TValue& value) = 0;
    virtual void Remove(const TKey& key) = 0;

    virtual size_t GetCount() const = 0;
    virtual size_t GetCapasity() const = 0;
};