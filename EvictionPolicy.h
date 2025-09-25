#pragma once
#include <stdexcept>

template<typename K>
class EvictionPolicy {
public:
    virtual void keyAccessed(const K& key) = 0;
    virtual K evictKey() = 0;
    virtual ~EvictionPolicy() {}
};
