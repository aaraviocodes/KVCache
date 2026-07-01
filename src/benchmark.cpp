#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>

#include "../include/KVCache.h"

using namespace std;
using namespace std::chrono;

void printMetrics(
    const string& name,
    size_t operations,
    long long time_ms
){
    double throughput =
        (operations * 1000.0) / time_ms;

    double latency_ns =
        (time_ms * 1e6) / operations;

    cout << "========================================\n";
    cout << name << '\n';
    cout << "========================================\n";

    cout << "Operations         : "
         << operations
         << '\n';

    cout << "Elapsed Time       : "
         << time_ms
         << " ms\n";

    cout << fixed << setprecision(2);

    if(throughput >= 1e6)
    {
        cout << "Throughput         : "
             << throughput / 1e6
             << " M ops/sec\n";
    }
    else if(throughput >= 1e3)
    {
        cout << "Throughput         : "
             << throughput / 1e3
             << " K ops/sec\n";
    }
    else
    {
        cout << "Throughput         : "
             << throughput
             << " ops/sec\n";
    }

    cout << "Average Latency    : "
         << latency_ns
         << " ns/op\n\n";
}

void insertBenchmark()
{
    constexpr int N = 100000;

    KVCache<int,int> cache(N);

    auto start = high_resolution_clock::now();

    for(int i = 0; i < N; i++)
    {
        cache.put(i, i);
    }

    auto end = high_resolution_clock::now();

    auto time_ms =
        duration_cast<milliseconds>(
            end - start
        ).count();

    printMetrics(
        "Insert Heavy Benchmark",
        N,
        time_ms
    );
}

void readBenchmark()
{
    constexpr int CACHE_SIZE = 100000;
    constexpr int OPS = 1000000;

    KVCache<int,int> cache(CACHE_SIZE);

    for(int i = 0; i < CACHE_SIZE; i++)
    {
        cache.put(i, i);
    }

    auto start = high_resolution_clock::now();

    for(int i = 0; i < OPS; i++)
    {
        cache.get(i % CACHE_SIZE);
    }

    auto end = high_resolution_clock::now();

    auto time_ms =
        duration_cast<milliseconds>(
            end - start
        ).count();

    printMetrics(
        "Read Heavy Benchmark",
        OPS,
        time_ms
    );
}

void mixedBenchmark()
{
    constexpr int CAPACITY = 10000;
    constexpr int OPS = 1000000;

    KVCache<int,int> cache(CAPACITY);

    mt19937 rng(42);

    uniform_int_distribution<int>
        dist(0, 20000);

    auto start = high_resolution_clock::now();

    for(int i = 0; i < OPS; i++)
    {
        int key = dist(rng);

        switch(i % 3)
        {
            case 0:
                cache.put(key, key);
                break;

            case 1:
                cache.get(key);
                break;

            case 2:
                cache.erase(key);
                break;
        }
    }

    auto end = high_resolution_clock::now();

    auto time_ms =
        duration_cast<milliseconds>(
            end - start
        ).count();

    printMetrics(
        "Mixed Workload Benchmark",
        OPS,
        time_ms
    );

    cache.printStats();
}

int main()
{
    cout << '\n';

    cout << "========================================\n";
    cout << "          KV CACHE BENCHMARK\n";
    cout << "========================================\n\n";

    insertBenchmark();

    readBenchmark();

    mixedBenchmark();

    return 0;
}