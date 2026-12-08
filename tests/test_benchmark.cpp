#include <iostream>
#include <string>
#include <cstdlib>
#include "PuzzleManager.h"
#include "BenchmarkRunner.h"

// Test assertion helper
void assertCondition(bool condition, const std::string& testName) {
    if (condition) {
        std::cout << "[PASS] " << testName << std::endl;
    } else {
        std::cout << "[FAIL] " << testName << std::endl;
        std::exit(1);
    }
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   RUNNING TEST: 50+ Puzzle Benchmark   " << std::endl;
    std::cout << "========================================" << std::endl;

    PuzzleManager manager;
    bool loadSuccess = manager.loadFromFile("data/puzzles.txt");
    assertCondition(loadSuccess, "Loaded dataset data/puzzles.txt");
    assertCondition(manager.getCount() >= 1000, "Manager contains at least 1,000 records");

    BenchmarkRunner runner;
    // Benchmark 55 diverse puzzles (exceeding the 50+ requirement)
    runner.runBenchmark(manager, 55);
    assertCondition(runner.getResultCount() >= 50, "Successfully executed benchmark on at least 50 puzzles");

    // Print the full comparison table
    runner.printComparisonTable();

    std::cout << "\n========================================" << std::endl;
    std::cout << " ALL BENCHMARK TESTS PASSED!            " << std::endl;
    std::cout << "========================================" << std::endl;

    return 0;
}
