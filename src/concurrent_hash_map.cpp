#include "concurrent_hash_map.h"

template <typename K, typename V>
ConcurrentHashMap<K, V>::ConcurrentHashMap(size_t slots)
    : slot_size(slots), umaps(slots), mutexes(slots) {}

template <typename K, typename V>
void ConcurrentHashMap<K, V>::insert(const K& key, const V& value) {
    size_t index = std::hash<K>{}(key) % slot_size;
    std::unique_lock lock(mutexes[index]);
    umaps[index][key] = value;
}

template <typename K, typename V>
bool ConcurrentHashMap<K, V>::get(const K& key, V& value) {
    size_t index = std::hash<K>{}(key) % slot_size;
    std::shared_lock lock(mutexes[index]);
    auto it = umaps[index].find(key);
    if (it != umaps[index].end()) {
        value = it->second;
        return true;
    }
    return false;
}

template <typename K, typename V>
void ConcurrentHashMap<K, V>::erase(const K& key)  {
    size_t index = std::hash<K>{}(key) % slot_size;
    std::unique_lock lock(mutexes[index]);
    umaps[index].erase(key);
}