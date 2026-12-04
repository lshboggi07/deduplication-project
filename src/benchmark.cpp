#include "algorithms.hpp"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <chrono>
#include <random>
#include <set>
#include <stdexcept>
#include <string>
#include <limits>

using Clock = std::chrono::steady_clock;
using TA = TrackingAllocator<Value>;

const std::string names[] = {
    "Brute Force", "Sort + Scan", "Hash Set"
};

Array generate_input(int n, int d, unsigned seed) {
    std::mt19937 rng(seed);
    int u = n * (100 - d) / 100;

    std::uniform_int_distribution<Value> dist(
        std::numeric_limits<Value>::min(),
        std::numeric_limits<Value>::max()
    );

    std::unordered_set<Value> used;
    Array input;
    input.reserve(n);

    while (static_cast<int>(input.size()) < u) {
        Value x = dist(rng);
        if (used.insert(x).second)
            input.push_back(x);
    }

    std::uniform_int_distribution<int> pick(0, u - 1);

    while (static_cast<int>(input.size()) < n) {
        Value x = input[pick(rng)];
        input.push_back(x);
    }

    std::shuffle(input.begin(), input.end(), rng);
    return input;
}

template<class Vec>
void validate(const Vec& result,
              const std::set<Value>& expected) {
    std::set<Value> actual(result.begin(), result.end());

    if (actual != expected ||
        result.size() != expected.size()) {
        throw std::runtime_error("Incorrect result");
    }
}

Array run_algorithm(int method, const Array& input) {
    if (method == 0) return brute_force(input);
    if (method == 1) return sort_scan(input);
    return hash_set(input);
}

std::size_t measure_memory(
    int method,
    const Array& input,
    const std::set<Value>& expected
) {
    MemoryTracker::reset();

    {
        AllocArray<TA> result;

        if (method == 0)
            result = brute_impl<TA>(input);
        else if (method == 1)
            result = sort_impl<TA>(input);
        else
            result = hash_impl<TA>(input);

        validate(result, expected);
    }

    if (MemoryTracker::current != 0)
        throw std::runtime_error("Allocation tracking error");

    return MemoryTracker::peak;
}

int main() {
    std::ofstream times("results/time_raw.csv");
    std::ofstream memory("results/memory_raw.csv");

    if (!times || !memory)
        throw std::runtime_error("Cannot open CSV files");

    times << "n,dup_rate,u,seed,algorithm,trial,time_ms\n";
    memory << "n,dup_rate,u,seed,algorithm,peak_bytes,peak_kib\n";

    times << std::fixed << std::setprecision(9);
    memory << std::fixed << std::setprecision(6);

    std::vector<int> sizes = {
        100, 500, 1000, 5000, 10000,
        50000, 100000
    };

    std::vector<int> rates = {0, 10, 50, 90};
    std::vector<unsigned> seeds = {42, 123, 2026};

    int measurements = 0;
    int memory_measurements = 0;

    for (int n : sizes) {
        for (int d : rates) {
            for (unsigned seed : seeds) {
                Array input = generate_input(n, d, seed);
                Array original = input;

                std::set<Value> expected(
                    input.begin(), input.end()
                );

                int u = static_cast<int>(expected.size());

                if (u != n * (100 - d) / 100)
                    throw std::runtime_error("Invalid input");

                std::vector<int> methods =
                    n <= 10000
                    ? std::vector<int>{0, 1, 2}
                    : std::vector<int>{1, 2};

                std::mt19937 order_rng(seed + n + d);

                // Warm-up: not recorded
                std::shuffle(methods.begin(), methods.end(),
                             order_rng);

                for (int method : methods) {
                    auto result = run_algorithm(method, input);
                    validate(result, expected);
                }

                // Time measurement: five repetitions
                for (int trial = 1; trial <= 5; ++trial) {
                    std::shuffle(methods.begin(), methods.end(),
                                 order_rng);

                    for (int method : methods) {
                        auto start = Clock::now();

                        auto result =
                            run_algorithm(method, input);

                        auto end = Clock::now();

                        double ms =
                            std::chrono::duration<double,
                            std::milli>(end - start).count();

                        validate(result, expected);

                        if (input != original)
                            throw std::runtime_error(
                                "Input modified"
                            );

                        times << n << ',' << d << ','
                              << u << ',' << seed << ','
                              << names[method] << ','
                              << trial << ',' << ms << '\n';

                        ++measurements;
                    }
                }

                // Separate memory measurement
                for (int method : methods) {
                    std::size_t peak = measure_memory(
                        method, input, expected
                    );

                    if (input != original)
                        throw std::runtime_error("Input modified");

                    memory << n << ',' << d << ','
                           << u << ',' << seed << ','
                           << names[method] << ','
                           << peak << ','
                           << peak / 1024.0 << '\n';

                    ++memory_measurements;
                }
            }

            std::cout << "[DONE] n=" << n
                      << ", duplicate=" << d << "%\n";
        }
    }

    std::cout << "\nTime measurements: "
              << measurements << '\n';

    std::cout << "Memory measurements: "
              << memory_measurements << '\n';

    std::cout << "All correctness checks passed.\n";
    std::cout << "CSV files saved in results/.\n";
}
