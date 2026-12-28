
#include "nexusdb/storage/hash_table.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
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

struct LatencyResult {
    double p50;
    double p95;
    double p99;
};

// --------------------------------------------------
// MEDIAN CALCULATION
// --------------------------------------------------

double calculate_median(std::vector<double> times) {
    if (times.empty()) {
        throw std::invalid_argument("Cannot calculate median of empty data");
    }

    std::sort(times.begin(), times.end());

    return times[times.size() / 2];
}

// --------------------------------------------------
// PERCENTILE CALCULATION
// --------------------------------------------------

double calculate_percentile_sorted(
    const std::vector<double>& latencies,
    double percentile
) {
    if (latencies.empty()) {
        throw std::invalid_argument("Latency samples cannot be empty");
    }

    if (percentile <= 0.0 || percentile > 1.0) {
        throw std::invalid_argument(
            "Percentile must be greater than 0 and at most 1"
        );
    }

    std::size_t index = static_cast<std::size_t>(
        std::ceil(percentile * latencies.size())
    ) - 1;

    return latencies[index];
}

LatencyResult calculate_latency_result(
    std::vector<double> latencies
) {
    if (latencies.empty()) {
        throw std::invalid_argument("Latency samples cannot be empty");
    }

    std::sort(latencies.begin(), latencies.end());

    return {
        calculate_percentile_sorted(latencies, 0.50),
        calculate_percentile_sorted(latencies, 0.95),
        calculate_percentile_sorted(latencies, 0.99)
    };
}

// --------------------------------------------------
// DATA GENERATION
// --------------------------------------------------

std::vector<std::string> generate_keys(std::size_t count) {
    std::vector<std::string> keys;
    keys.reserve(count);

    for (std::size_t i = 0; i < count; ++i) {
        keys.push_back("key_" + std::to_string(i));
    }

    return keys;
}

std::vector<std::string> generate_values(std::size_t count) {
    std::vector<std::string> values;
    values.reserve(count);

    for (std::size_t i = 0; i < count; ++i) {
        values.push_back("value_" + std::to_string(i));
    }

    return values;
}

// --------------------------------------------------
// INSERTION BENCHMARK
// --------------------------------------------------

template <typename RunOnce>
BenchmarkResult measure_insertion(
    RunOnce run_once,
    std::size_t operation_count
) {
    std::vector<double> times;
    times.reserve(REPETITIONS);

    for (int repetition = 0; repetition < REPETITIONS; ++repetition) {
        times.push_back(run_once());
    }

    double median_ms = calculate_median(times);

    double operations_per_second =
        static_cast<double>(operation_count) /
        (median_ms / 1000.0);

    return {
        median_ms,
        operations_per_second
    };
}

// --------------------------------------------------
// THROUGHPUT BENCHMARK
// --------------------------------------------------

template <typename Operation>
BenchmarkResult measure(
    Operation operation,
    std::size_t operation_count,
    std::size_t& checksum_out
) {
    std::vector<double> times;
    times.reserve(REPETITIONS);

    // Warm-up run
    operation();

    for (int repetition = 0; repetition < REPETITIONS; ++repetition) {
        auto start = Clock::now();

        std::size_t checksum = operation();

        auto end = Clock::now();

        double elapsed_ms =
            std::chrono::duration<double, std::milli>(
                end - start
            ).count();

        times.push_back(elapsed_ms);
        checksum_out = checksum;
    }

    double median_ms = calculate_median(times);

    double operations_per_second =
        static_cast<double>(operation_count) /
        (median_ms / 1000.0);

    return {
        median_ms,
        operations_per_second
    };
}

// --------------------------------------------------
// LOOKUP LATENCY BENCHMARK
// --------------------------------------------------

template <typename Lookup>
LatencyResult measure_lookup_latency(
    Lookup lookup,
    const std::vector<std::string>& keys,
    std::size_t& checksum_out
) {
    std::vector<double> latencies;
    latencies.reserve(keys.size());

    std::size_t checksum = 0;

    // Warm-up: do not include these operations in latency samples.
    const std::size_t warmup_count =
        std::min<std::size_t>(1000, keys.size());

    for (std::size_t i = 0; i < warmup_count; ++i) {
        checksum += lookup(keys[i]);
    }

    // Measure individual lookups.
    for (const auto& key : keys) {
        auto start = Clock::now();

        std::size_t result = lookup(key);

        auto end = Clock::now();

        checksum += result;

        double latency_ns =
            std::chrono::duration<double, std::nano>(
                end - start
            ).count();

        latencies.push_back(latency_ns);
    }

    checksum_out = checksum;

    return calculate_latency_result(std::move(latencies));
}

// --------------------------------------------------
// OUTPUT HELPERS
// --------------------------------------------------

void print_result(
    const std::string& name,
    const BenchmarkResult& result
) {
    std::cout << std::left << std::setw(16) << name
              << std::right
              << std::fixed << std::setprecision(2)
              << result.median_ms << " ms | "
              << result.operations_per_second
              << " ops/sec\n";
}

void print_latency_result(
    const std::string& name,
    const LatencyResult& result
) {
    std::cout << std::left << std::setw(16) << name
              << std::right
              << std::fixed << std::setprecision(2)
              << "p50: " << result.p50 << " ns | "
              << "p95: " << result.p95 << " ns | "
              << "p99: " << result.p99 << " ns\n";
}

// --------------------------------------------------
// MAIN BENCHMARK FOR ONE DATASET
// --------------------------------------------------

void run_benchmark(std::size_t dataset_size) {
    std::cout << "\n========================================\n";
    std::cout << "Dataset size: " << dataset_size << "\n";
    std::cout << "========================================\n";

    // Prepare data outside the timed benchmark.
    const auto keys = generate_keys(dataset_size);
    const auto values = generate_values(dataset_size);

    // ----------------------------------------------
    // INSERTION BENCHMARK
    // ----------------------------------------------

    auto custom_insertion = measure_insertion(
        [&]() {
            nexusdb::HashTable table;

            auto start = Clock::now();

            for (std::size_t i = 0; i < dataset_size; ++i) {
                table.set(keys[i], values[i]);
            }

            auto end = Clock::now();

            return std::chrono::duration<double, std::milli>(
                end - start
            ).count();
        },
        dataset_size
    );

    auto standard_insertion = measure_insertion(
        [&]() {
            std::unordered_map<std::string, std::string> table;

            // Reserve memory before timing.
            table.reserve(dataset_size);

            auto start = Clock::now();

            for (std::size_t i = 0; i < dataset_size; ++i) {
                table[keys[i]] = values[i];
            }

            auto end = Clock::now();

            return std::chrono::duration<double, std::milli>(
                end - start
            ).count();
        },
        dataset_size
    );

    // ----------------------------------------------
    // PREPARE TABLES FOR LOOKUP
    // ----------------------------------------------

    nexusdb::HashTable custom_table;

    std::unordered_map<std::string, std::string> standard_table;
    standard_table.reserve(dataset_size);

    for (std::size_t i = 0; i < dataset_size; ++i) {
        custom_table.set(keys[i], values[i]);
        standard_table[keys[i]] = values[i];
    }

    // ----------------------------------------------
    // LOOKUP THROUGHPUT BENCHMARK
    // ----------------------------------------------

    std::size_t custom_checksum = 0;
    std::size_t standard_checksum = 0;

    auto custom_lookup = measure(
        [&]() {
            std::size_t checksum = 0;

            for (const auto& key : keys) {
                auto result = custom_table.get(key);

                if (!result.has_value()) {
                    throw std::runtime_error(
                        "NexusDB lookup failed"
                    );
                }

                checksum += result->size();
            }

            return checksum;
        },
        dataset_size,
        custom_checksum
    );

    auto standard_lookup = measure(
        [&]() {
            std::size_t checksum = 0;

            for (const auto& key : keys) {
                auto result = standard_table.find(key);

                if (result == standard_table.end()) {
                    throw std::runtime_error(
                        "unordered_map lookup failed"
                    );
                }

                checksum += result->second.size();
            }

            return checksum;
        },
        dataset_size,
        standard_checksum
    );

    // ----------------------------------------------
    // LOOKUP LATENCY BENCHMARK
    // ----------------------------------------------

    std::size_t custom_latency_checksum = 0;
    std::size_t standard_latency_checksum = 0;

    auto custom_latency = measure_lookup_latency(
        [&](const std::string& key) -> std::size_t {
            auto result = custom_table.get(key);

            if (!result.has_value()) {
                throw std::runtime_error(
                    "NexusDB latency lookup failed"
                );
            }

            return result->size();
        },
        keys,
        custom_latency_checksum
    );

    auto standard_latency = measure_lookup_latency(
        [&](const std::string& key) -> std::size_t {
            auto result = standard_table.find(key);

            if (result == standard_table.end()) {
                throw std::runtime_error(
                    "unordered_map latency lookup failed"
                );
            }

            // Copy the value to make the lookup result handling
            // comparable to HashTable::get(), which returns a copy.
            std::string value = result->second;

            return value.size();
        },
        keys,
        standard_latency_checksum
    );

    // ----------------------------------------------
    // VERIFY RESULTS
    // ----------------------------------------------

    if (custom_checksum != standard_checksum) {
        throw std::runtime_error(
            "Lookup throughput checksums do not match"
        );
    }

    if (custom_latency_checksum != standard_latency_checksum) {
        throw std::runtime_error(
            "Lookup latency checksums do not match"
        );
    }

    // ----------------------------------------------
    // PRINT RESULTS
    // ----------------------------------------------

    std::cout << "\nInsertion:\n";

    print_result("NexusDB", custom_insertion);
    print_result("unordered_map", standard_insertion);

    std::cout << "\nLookup throughput:\n";

    print_result("NexusDB", custom_lookup);
    print_result("unordered_map", standard_lookup);

    std::cout << "\nLookup latency:\n";

    print_latency_result("NexusDB", custom_latency);
    print_latency_result("unordered_map", standard_latency);

    // ----------------------------------------------
    // HASH TABLE STATISTICS
    // ----------------------------------------------

    std::cout << "\nNexusDB statistics:\n";

    std::cout << "Entries: "
              << custom_table.size() << "\n";

    std::cout << "Buckets: "
              << custom_table.bucket_count() << "\n";

    std::cout << "Load factor: "
              << std::fixed << std::setprecision(4)
              << custom_table.load_factor() << "\n";

    // ----------------------------------------------
    // CHECKSUM VERIFICATION
    // ----------------------------------------------

    std::cout << "\nChecksum verification:\n";

    std::cout << "Throughput checksum: "
              << custom_checksum << "\n";

    std::cout << "Latency checksum: "
              << custom_latency_checksum << "\n";

    std::cout << "All lookup results match.\n";
}

// --------------------------------------------------
// PROGRAM ENTRY POINT
// --------------------------------------------------

int main() {
    try {
        const std::vector<std::size_t> dataset_sizes = {
            1000,
            10000,
            100000,
            1000000
        };

        std::cout << "========================================\n";
        std::cout << "       NexusDB Performance Benchmark\n";
        std::cout << "========================================\n";

        std::cout << "Repetitions: " << REPETITIONS << "\n";

        for (std::size_t size : dataset_sizes) {
            run_benchmark(size);
        }

        std::cout << "\n========================================\n";
        std::cout << "       Benchmark completed successfully\n";
        std::cout << "========================================\n";
    }
    catch (const std::exception& error) {
        std::cerr << "\nBenchmark failed: "
                  << error.what() << "\n";

        return 1;
    }

    return 0;
}
 