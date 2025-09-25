#pragma once
#include "EvictionPolicy.h"
#include <list>
#include <unordered_map>

template<typename K>
class LRU : public EvictionPolicy<K> {
    std::list<K> dll;   
    std::unordered_map<K, typename std::list<K>::iterator> map;

public:
    void keyAccessed(const K& key) override {
        if (map.find(key) != map.end()) {
            dll.erase(map[key]);
        }
        dll.push_front(key);
        map[key] = dll.begin();
    }

    K evictKey() override {
        if (dll.empty()) throw std::runtime_error("Eviction called on empty cache");
        K key = dll.back();
        dll.pop_back();
        map.erase(key);
        return key;
    }
};
