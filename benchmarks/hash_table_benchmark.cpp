
#include "nexusdb/storage/hash_table.hpp"

#include <chrono>
#include <iostream>
#include <string>
#include <unordered_map>

using Clock = std::chrono::steady_clock;

int main() {
    constexpr int NUM_ENTRIES = 100000;

    nexusdb::HashTable custom_table;
    std::unordered_map<std::string, std::string> standard_table;

    // Benchmark custom HashTable insertion
    auto start = Clock::now();

    for (int i = 0; i < NUM_ENTRIES; ++i) {
        std::string key = "key" + std::to_string(i);
        std::string value = "value" + std::to_string(i);

        custom_table.set(key, value);
    }

    auto end = Clock::now();

    auto custom_insert =
        std::chrono::duration<double, std::milli>(end - start).count();

    // Benchmark std::unordered_map insertion
    start = Clock::now();

    for (int i = 0; i < NUM_ENTRIES; ++i) {
        std::string key = "key" + std::to_string(i);
        std::string value = "value" + std::to_string(i);

        standard_table[key] = value;
    }

    end = Clock::now();

    auto standard_insert =
        std::chrono::duration<double, std::milli>(end - start).count();

    // Benchmark custom HashTable lookup
    start = Clock::now();

    for (int i = 0; i < NUM_ENTRIES; ++i) {
        auto result = custom_table.get(
            "key" + std::to_string(i)
        );

        if (!result.has_value()) {
            return 1;
        }
    }

    end = Clock::now();

    auto custom_lookup =
        std::chrono::duration<double, std::milli>(end - start).count();

    // Benchmark std::unordered_map lookup
    start = Clock::now();

    for (int i = 0; i < NUM_ENTRIES; ++i) {
        auto result = standard_table.find(
            "key" + std::to_string(i)
        );

        if (result == standard_table.end()) {
            return 1;
        }
    }

    end = Clock::now();

    auto standard_lookup =
        std::chrono::duration<double, std::milli>(end - start).count();

    std::cout << "\n===== NexusDB HashTable Benchmark =====\n";

    std::cout << "Entries: " << NUM_ENTRIES << "\n\n";

    std::cout << "Insertion time:\n";
    std::cout << "Custom HashTable: "
              << custom_insert << " ms\n";
    std::cout << "std::unordered_map: "
              << standard_insert << " ms\n\n";

    std::cout << "Lookup time:\n";
    std::cout << "Custom HashTable: "
              << custom_lookup << " ms\n";
    std::cout << "std::unordered_map: "
              << standard_lookup << " ms\n";

    std::cout << "\nCustom HashTable statistics:\n";
    std::cout << "Entries: " << custom_table.size() << "\n";
    std::cout << "Buckets: " << custom_table.bucket_count() << "\n";
    std::cout << "Load factor: " << custom_table.load_factor() << "\n";

    return 0;
}

