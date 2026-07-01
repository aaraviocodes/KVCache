#include <iostream>
#include <string>

#include "../include/KVCache.h"

int main()
{
    KVCache<int, std::string> cache(3);

    std::cout << "========== KV CACHE DEMO ==========\n\n";

    std::cout << "Putting (1, One)\n";
    cache.put(1, "One");

    std::cout << "Putting (2, Two)\n";
    cache.put(2, "Two");

    std::cout << "Putting (3, Three)\n";
    cache.put(3, "Three");

    std::cout << "\nAccessing key 2...\n";

    auto value = cache.get(2);

    if(value)
        std::cout << "Value = " << *value << '\n';

    std::cout << "\nPutting (4, Four)\n";
    std::cout << "Cache is full, LRU item should be evicted.\n";

    cache.put(4, "Four");

    std::cout << "\nContains(1): "
              << (cache.contains(1) ? "Yes" : "No")
              << '\n';

    std::cout << "Contains(2): "
              << (cache.contains(2) ? "Yes" : "No")
              << '\n';

    std::cout << "\nErasing key 2...\n";

    cache.erase(2);

    std::cout << "Contains(2): "
              << (cache.contains(2) ? "Yes" : "No")
              << '\n';

    std::cout << "\nTrying to access erased key...\n";

    auto missing = cache.get(2);

    if(!missing)
        std::cout << "Key not found.\n";

    std::cout << "\nCurrent cache size: "
              << cache.size()
              << '\n';

    std::cout << "\nClearing cache...\n";

    cache.clear();

    std::cout << "Current cache size: "
              << cache.size()
              << '\n';

    cache.printStats();

    return 0;
}