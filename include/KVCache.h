#pragma once

#include <unordered_map>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <atomic>
#include <iomanip>

#include "../include/Node.h"

template<typename K, typename V>
class KVCache
{
private:

    std::unordered_map<K, Node<K,V>*> cache;

    Node<K,V>* head;
    Node<K,V>* tail;

    const size_t capacity__;

    std::atomic<size_t> cacheHits{0};
    std::atomic<size_t> cacheMisses{0};

    std::atomic<size_t> puts{0};
    std::atomic<size_t> gets{0};
    std::atomic<size_t> erases{0};

    std::atomic<size_t> evictions{0};

    mutable std::mutex mtx;

private:

    void addToFront(Node<K,V>* node)
    {
        node->next = head->next;
        node->prev = head;

        head->next->prev = node;
        head->next = node;
    }

    void removeNode(Node<K,V>* node)
    {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void moveToFront(Node<K,V>* node)
    {
        removeNode(node);
        addToFront(node);
    }

    void evictLRU()
    {
        if(cache.empty())
            return;

        Node<K,V>* lru = tail->prev;

        removeNode(lru);

        cache.erase(lru->key);

        evictions++;
        delete lru;
    }

public:

    KVCache(size_t capacity)
        : capacity__(capacity)
    {
        if(capacity == 0)
        {
            throw std::invalid_argument(
                "Cache capacity must be greater than zero."
            );
        }

        head = new Node<K,V>(K{}, V{});
        tail = new Node<K,V>(K{}, V{});

        head->prev = nullptr;
        head->next = tail;

        tail->prev = head;
        tail->next = nullptr;
    }

    ~KVCache()
    {
        Node<K,V>* curr = head;

        while(curr)
        {
            Node<K,V>* next = curr->next;
            delete curr;
            curr = next;
        }
    }

    size_t size() const
    {
        std::lock_guard<std::mutex> lock(mtx);
        return cache.size();
    }

    bool empty() const
    {
        std::lock_guard<std::mutex> lock(mtx);
        return cache.empty();
    }

    size_t capacity() const
    {
        return capacity__;
    }

    void put(const K& key, const V& value)
    {
        std::lock_guard<std::mutex> lock(mtx);

        puts++;

        auto it = cache.find(key);

        if(it != cache.end())
        {
            it->second->value = value;
            moveToFront(it->second);
            return;
        }

        if(cache.size() == capacity__)
            evictLRU();

        Node<K,V>* node = new Node<K,V>(key, value);

        addToFront(node);

        cache.emplace(key, node);
    }

    std::optional<V> get(const K& key)
    {
        std::lock_guard<std::mutex> lock(mtx);

        gets++;

        auto it = cache.find(key);

        if(it == cache.end()){
            cacheMisses++;
            return std::nullopt;
        }

        cacheHits++;
        moveToFront(it->second);

        return it->second->value;
    }

    bool contains(const K& key)
    {
        std::lock_guard<std::mutex> lock(mtx);

        return cache.find(key) != cache.end();
    }

    bool erase(const K& key)
    {
        std::lock_guard<std::mutex> lock(mtx);

        auto it = cache.find(key);

        if(it == cache.end())
            return false;

        removeNode(it->second);

        delete it->second;
        
        cache.erase(it);

        erases++;

        return true;
    }

    void clear()
    {
        std::lock_guard<std::mutex> lock(mtx);

        Node<K,V>* node = head->next;

        while(node != tail)
        {
            Node<K,V>* temp = node;
            node = node->next;
            delete temp;
        }

        head->next = tail;
        tail->prev = head;

        cache.clear();
    }

    double hitRate() const
    {
        if(gets == 0)
            return 0.0;

        return 100.0 * cacheHits.load() / gets.load();
    }

    void printStats() const
    {
        std::lock_guard<std::mutex> lock(mtx);

        std::cout << "\n========================================\n";
        std::cout << "           KV CACHE STATISTICS\n";
        std::cout << "========================================\n";

        std::cout << "Capacity          : "
                << capacity__
                << '\n';

        std::cout << "Current Size      : "
                << cache.size()
                << '\n';

        std::cout << "Puts              : "
                << puts.load()
                << '\n';

        std::cout << "Gets              : "
                << gets.load()
                << '\n';

        std::cout << "Erases            : "
                << erases.load()
                << '\n';

        std::cout << "Cache Hits        : "
                << cacheHits.load()
                << '\n';

        std::cout << "Cache Misses      : "
                << cacheMisses.load()
                << '\n';

        double hitRate = 0.0;

        if(gets.load() != 0)
        {
            hitRate =
                100.0 *
                static_cast<double>(cacheHits.load()) /
                gets.load();
        }

        std::cout << std::fixed << std::setprecision(2);

        std::cout << "Hit Rate          : "
                << hitRate
                << "%\n";

        std::cout << "Evictions         : "
                << evictions.load()
                << '\n';

        std::cout << "========================================\n";
    }
};