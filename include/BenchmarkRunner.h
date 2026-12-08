#ifndef BENCHMARK_RUNNER_H
#define BENCHMARK_RUNNER_H

#include <iostream>
#include <string>
#include <ctime>
#include "PuzzleManager.h"
#include "SudokuBoard.h"
#include "NQueensBoard.h"
#include "BacktrackSolver.h"
#include "ExactCoverModel.h"

using namespace std;

// Holds comparison numbers for one tested puzzle
struct BenchmarkResult {
    string puzzleId;
    string puzzleType;
    string difficultyOrN;
    string outcome;

    long long btSteps;
    int btTimeMs;

    long long dlxSteps;
    int dlxTimeMs;
};

// Runs both solvers on 50+ puzzles and prints a comparison table
class BenchmarkRunner {
private:
    BenchmarkResult* results;
    int resultCount;

    // Disable copying
    BenchmarkRunner(const BenchmarkRunner& other);
    BenchmarkRunner& operator=(const BenchmarkRunner& other);

public:
    BenchmarkRunner();
    ~BenchmarkRunner();

    void runBenchmark(const PuzzleManager& manager, int countToTest = 55);
    void printComparisonTable() const;
    void clear();
    int getResultCount() const;
};

#endif
