
#include "nexusdb/storage/hash_table.hpp"

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

using Clock = std::chrono::steady_clock;

constexpr int REPETITIONS = 7;

struct BenchmarkResult {
    double median_ms;
    double operations_per_second;
};

// Calculate the median of recorded execution times.
double calculate_median(std::vector<double> times) {
    std::sort(times.begin(), times.end());

    return times[times.size() / 2];
}

// Run an operation multiple times and calculate its median.
template <typename Function>
BenchmarkResult measure(
    Function operation,
    std::size_t operation_count
) {
    std::vector<double> times;

    // Warmup run.
    operation();

    // Actual measurement runs.
    for (int i = 0; i < REPETITIONS; ++i) {
        auto start = Clock::now();

        operation();

        auto end = Clock::now();

        double elapsed_ms =
            std::chrono::duration<double, std::milli>(
                end - start
            ).count();

        times.push_back(elapsed_ms);
    }

    double median_ms = calculate_median(times);
    double seconds = median_ms / 1000.0;

    double throughput =
        static_cast<double>(operation_count) / seconds;

    return {median_ms, throughput};
}

// Measure insertion without including container construction
// or destruction in the timed interval.
template <typename Factory, typename Insert>
BenchmarkResult measure_insertion(
    Factory make_container,
    Insert insert,
    std::size_t operation_count
) {
    std::vector<double> times;

    // Warmup run.
    {
        auto table = make_container();
        insert(table);
    }

    // Actual measurement runs.
    for (int i = 0; i < REPETITIONS; ++i) {
        // Create a fresh container before timing.
        auto table = make_container();

        auto start = Clock::now();

        insert(table);

        auto end = Clock::now();

        double elapsed_ms =
            std::chrono::duration<double, std::milli>(
                end - start
            ).count();

        times.push_back(elapsed_ms);

        // Container is destroyed after timing.
    }

    double median_ms = calculate_median(times);
    double seconds = median_ms / 1000.0;

    double throughput =
        static_cast<double>(operation_count) / seconds;

    return {median_ms, throughput};
}

void print_result(
    const std::string& name,
    const BenchmarkResult& result
) {
    std::cout << name << ": "
              << result.median_ms << " ms | "
              << result.operations_per_second
              << " ops/sec\n";
}

void run_benchmark(std::size_t count) {

    std::vector<std::string> keys;
    std::vector<std::string> values;

    keys.reserve(count);
    values.reserve(count);

    // Prepare benchmark data outside timed sections.
    for (std::size_t i = 0; i < count; ++i) {
        keys.push_back("key_" + std::to_string(i));
        values.push_back("value_" + std::to_string(i));
    }

    // ---------------- INSERTION BENCHMARK ----------------

    auto custom_insert = measure_insertion(
        [] {
            return nexusdb::HashTable{};
        },
        [&](auto& table) {
            for (std::size_t i = 0; i < count; ++i) {
                table.set(keys[i], values[i]);
            }
        },
        count
    );

    auto standard_insert = measure_insertion(
        [] {
            return std::unordered_map<std::string, std::string>{};
        },
        [&](auto& table) {
            for (std::size_t i = 0; i < count; ++i) {
                table[keys[i]] = values[i];
            }
        },
        count
    );

    // ---------------- PREPARE LOOKUP TABLES ----------------

    nexusdb::HashTable custom_table;

    std::unordered_map<std::string, std::string> standard_table;

    for (std::size_t i = 0; i < count; ++i) {
        custom_table.set(keys[i], values[i]);
        standard_table[keys[i]] = values[i];
    }

    std::size_t custom_checksum = 0;
    std::size_t standard_checksum = 0;

    // ---------------- LOOKUP BENCHMARK ----------------

    auto custom_lookup = measure(
        [&]() {
            std::size_t current_checksum = 0;

            for (const auto& key : keys) {
                auto result = custom_table.get(key);

                if (!result.has_value()) {
                    throw std::runtime_error(
                        "NexusDB lookup failed"
                    );
                }

                current_checksum += result->size();
            }

            custom_checksum = current_checksum;
        },
        count
    );

    auto standard_lookup = measure(
        [&]() {
            std::size_t current_checksum = 0;

            for (const auto& key : keys) {
                auto result = standard_table.find(key);

                if (result == standard_table.end()) {
                    throw std::runtime_error(
                        "unordered_map lookup failed"
                    );
                }

                std::string value = result->second;
                current_checksum += value.size();
            }

            standard_checksum = current_checksum;
        },
        count
    );

    // ---------------- VERIFY RESULTS ----------------

    if (custom_checksum != standard_checksum) {
        throw std::runtime_error(
            "Lookup results do not match"
        );
    }

    // ---------------- PRINT RESULTS ----------------

    std::cout << "\n========================================\n";
    std::cout << "Dataset size: " << count << '\n';
    std::cout << "========================================\n";

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\nInsertion:\n";
    print_result("NexusDB", custom_insert);
    print_result("unordered_map", standard_insert);

    std::cout << "\nLookup:\n";
    print_result("NexusDB", custom_lookup);
    print_result("unordered_map", standard_lookup);

    std::cout << "\nNexusDB statistics:\n";

    std::cout << "Entries: "
              << custom_table.size() << '\n';

    std::cout << "Buckets: "
              << custom_table.bucket_count() << '\n';

    std::cout << "Load factor: "
              << custom_table.load_factor() << '\n';

    std::cout << "\nLookup verification:\n";

    std::cout << "NexusDB checksum: "
              << custom_checksum << '\n';

    std::cout << "Standard checksum: "
              << standard_checksum << '\n';

    std::cout << "Results match: YES\n";

    std::cout << "----------------------------------------\n";
}

int main() {

    std::cout << "========================================\n";
    std::cout << "       NexusDB Performance Benchmark\n";
    std::cout << "========================================\n";

    std::vector<std::size_t> dataset_sizes = {
        1'000,
        10'000,
        100'000,
        1'000'000
    };

    for (std::size_t count : dataset_sizes) {
        run_benchmark(count);
    }

    std::cout << "\nAll benchmarks completed successfully.\n";

    return 0;
}
