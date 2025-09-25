#pragma once
#include "EvictionPolicy.h"
#include <unordered_map>
#include <stdexcept>

template<typename K, typename V>
class Cache {
    size_t capacity;
    std::unordered_map<K, V> storage;
    EvictionPolicy<K>* policy;

public:
    Cache(size_t cap, EvictionPolicy<K>* p) : capacity(cap), policy(p) {}

    V get(const K& key) {
        if (storage.find(key) == storage.end())
            throw std::runtime_error("Key not found");
        policy->keyAccessed(key);
        return storage[key];
    }

    void put(const K& key, const V& value) {
        if (storage.size() >= capacity) {
            K evict = policy->evictKey();
            storage.erase(evict);
        }
        storage[key] = value;
        policy->keyAccessed(key);
    }
};
