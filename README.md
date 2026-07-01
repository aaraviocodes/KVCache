# KVCache

A thread-safe **Least Recently Used (LRU) Key-Value Cache** implemented in **C++17**.

KVCache combines a hash table with a doubly linked list to provide **O(1)** average-time cache operations while automatically evicting the least recently used entries when the cache reaches its capacity.

The project is implemented as a reusable templated C++ library and includes runtime telemetry, benchmarking, and a demonstration program.

---

# Features

* Generic key and value types using C++ templates
* O(1) average-time `put()`
* O(1) average-time `get()`
* O(1) average-time `erase()`
* Automatic LRU eviction policy
* Thread-safe implementation using `std::mutex`
* Runtime cache statistics
* Cache hit and miss tracking
* Eviction counter
* Benchmark suite
* Demonstration program

---

# Architecture

```text
                    +----------------------+
                    |      KVCache<K,V>    |
                    +----------------------+
                                |
           +--------------------+--------------------+
           |                                         |
           v                                         v

      unordered_map<K, Node*>            Doubly Linked List

      Constant-time lookup         Maintains LRU ordering

           |                                         |
           +--------------------+--------------------+
                                |
                                v

                    O(1) Cache Operations
```

The cache stores pointers to nodes inside an `unordered_map` for constant-time lookup while a doubly linked list maintains the order of recently accessed entries.

Whenever an item is accessed, it is moved to the front of the list.

When the cache reaches its capacity, the least recently used item at the tail of the list is evicted automatically.

---

# Time Complexity

| Operation    | Complexity   |
| ------------ | ------------ |
| `put()`      | O(1) Average |
| `get()`      | O(1) Average |
| `erase()`    | O(1) Average |
| `contains()` | O(1) Average |
| `clear()`    | O(n)         |

### Space Complexity

```
O(capacity)
```

---

# Benchmark Results

Configuration

* Key Type: `int`
* Value Type: `int`
* Cache Capacity: `10,000`

```
========================================
          KV CACHE BENCHMARK
========================================

Insert Heavy Benchmark

Operations         : 100,000
Elapsed Time       : 45 ms
Throughput         : 2.22 M ops/sec
Average Latency    : 450 ns/op

Read Heavy Benchmark

Operations         : 1,000,000
Elapsed Time       : 175 ms
Throughput         : 5.71 M ops/sec
Average Latency    : 175 ns/op

Mixed Workload Benchmark

Operations         : 1,000,000
Elapsed Time       : 273 ms
Throughput         : 3.66 M ops/sec
Average Latency    : 273 ns/op
```

---

# Runtime Statistics

```
========================================
           KV CACHE STATISTICS
========================================

Capacity          : 10,000
Current Size      : 9,972

Puts              : 333,334
Gets              : 333,333
Erases            : 160,884

Cache Hits        : 161,178
Cache Misses      : 172,155
Hit Rate          : 48.35%

Evictions         : 1,396
```

---

# Public API

```cpp
put(key, value)

get(key)

erase(key)

contains(key)

clear()

size()

capacity()

empty()

printStats()
```

---

# Project Structure

```text
KVCache/
│
├── include/
│   ├── Node.h
│   └── KVCache.h
│
├── src/
│   ├── demo.cpp
│   └── benchmark.cpp
│
└── README.md
```

---

# Build

```bash
g++ -std=c++17 -O3 src/demo.cpp -o demo

g++ -std=c++17 -O3 src/benchmark.cpp -o benchmark
```

---

# Example

```cpp
KVCache<int, std::string> cache(3);

cache.put(1, "One");
cache.put(2, "Two");
cache.put(3, "Three");

auto value = cache.get(2);

cache.put(4, "Four");

cache.erase(3);

cache.printStats();
```

---

# Applications

* Database query caching
* API response caching
* Session storage
* In-memory key-value stores
* Backend services
* Metadata caching
* Frequently accessed object caching

---

# Future Improvements

* Time-to-Live (TTL) expiration
* Multiple eviction policies (FIFO, LFU)
* Reader-writer locking using `std::shared_mutex`
* Lock striping for improved concurrency
* Persistence support
* Unit tests
* Continuous Integration (CI)

---

# License

This project was developed for educational purposes and systems programming practice.
