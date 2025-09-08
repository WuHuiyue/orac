#pragma once

#include <unordered_map>
#include <shared_mutex>
#include <vector>

template <typename K, typename V>
class ConcurrentHashMap {
public:
    ConcurrentHashMap(size_t slots = 16);

    void insert(const K& key, const V& value);

    bool get(const K& key, V& value);

    void erase(const K& key);

private:
    size_t slot_size;
    std::vector<std::unordered_map<K, V>> umaps;
    std::vector<std::shared_mutex> mutexes;
};