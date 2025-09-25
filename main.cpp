#include <iostream>
#include "Cache.h"
#include "LRU.h"

int main() {
    LRU<int> lruPolicy;
    Cache<int, int> cache(3, &lruPolicy);

    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(3, 30);

    std::cout << "Get(1): " << cache.get(1) << "\n";  

    cache.put(4, 40); 

    try {
        std::cout << "Get(2): " << cache.get(2) << "\n"; 
    } catch (const std::exception& e) {
        std::cout << "Exception: " << e.what() << "\n";
    }

    std::cout << "Get(3): " << cache.get(3) << "\n";
    std::cout << "Get(4): " << cache.get(4) << "\n";

    return 0;
}
