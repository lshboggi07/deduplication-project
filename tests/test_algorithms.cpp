#include "../src/algorithms.hpp"
#include <iostream>
#include <set>
#include <limits>
#include <stdexcept>

int main() {
    std::vector<Array> cases = {
        {},
        {1},
        {4, 2, 4, 7, 2},
        {1, 1, 1, 1},
        {1, 2, 3, 4, 5},
        {5, 4, 3, 2, 1},
        {-3, -1, -3, 0, 2, 0},
        {0, 0, 0},
        {100, -100, 100, -100},
        {3, 1, 2, 3, 2, 1},
        {
            std::numeric_limits<Value>::min(),
            std::numeric_limits<Value>::max(),
            std::numeric_limits<Value>::min()
        }
    };

    using Function = Array (*)(const Array&);

    std::vector<std::pair<const char*, Function>> methods = {
        {"Brute Force", brute_force},
        {"Sort + Scan", sort_scan},
        {"Hash Set", hash_set}
    };

    int passed = 0;

    for (const auto& method : methods) {
        for (std::size_t i = 0; i < cases.size(); ++i) {
            Array input = cases[i];
            Array original = input;
            std::set<Value> expected(input.begin(), input.end());

            Array result = method.second(input);
            std::set<Value> actual(result.begin(), result.end());

            if (actual != expected ||
                result.size() != expected.size() ||
                input != original) {
                throw std::runtime_error(
                    std::string(method.first) + " failed"
                );
            }

            ++passed;
            std::cout << "[PASS] " << method.first
                      << " - Case " << i + 1 << '\n';
        }
    }

    std::cout << "\nTotal: " << passed
              << "/" << cases.size() * methods.size()
              << " tests passed.\n";
}
