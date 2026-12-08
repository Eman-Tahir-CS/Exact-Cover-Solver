#include "BenchmarkRunner.h"
#include <cstdlib>

// Constructor: allocates array to hold up to 200 benchmark results
BenchmarkRunner::BenchmarkRunner() {
    results = new BenchmarkResult[200];
    resultCount = 0;
}

// Destructor: frees the dynamic array
BenchmarkRunner::~BenchmarkRunner() {
    delete[] results;
    results = nullptr;
}

void BenchmarkRunner::clear() {
    resultCount = 0;
}

int BenchmarkRunner::getResultCount() const {
    return resultCount;
}

// Runs both solvers on 55 puzzles picked evenly across the dataset
void BenchmarkRunner::runBenchmark(const PuzzleManager& manager, int countToTest) {
    clear();
    int total = manager.getCount();
    if (total <= 0) {
        return;
    }
    if (countToTest > total) {
        countToTest = total;
    }
    if (countToTest > 200) {
        countToTest = 200;
    }

    int stride = total / countToTest;
    if (stride < 1) {
        stride = 1;
    }

    for (int i = 0; i < countToTest; i++) {
        PuzzleRecord* rec = manager.getRecordByIndex(i * stride);
        if (rec == nullptr) {
            continue;
        }

        BenchmarkResult res;
        res.puzzleId = rec->id;
        res.puzzleType = rec->type;
        res.difficultyOrN = rec->difficultyOrN;
        res.btSteps = 0;
        res.btTimeMs = 0;
        res.dlxSteps = 0;
        res.dlxTimeMs = 0;

        if (rec->type == "SUDOKU") {
            // 1. Test Backtracking
            SudokuBoard btBoard;
            btBoard.loadPuzzle(rec->puzzleData);
            BacktrackSolver btSolver;

            clock_t t1 = clock();
            bool solved = btSolver.solveSudoku(btBoard, true);
            clock_t t2 = clock();

            res.btSteps = btSolver.getStepCount();
            res.btTimeMs = (int)((t2 - t1) * 1000 / CLOCKS_PER_SEC);

            // 2. Test DLX
            SudokuBoard dlxBoard;
            dlxBoard.loadPuzzle(rec->puzzleData);
            int dlxSols = 0;

            clock_t t3 = clock();
            solveSudokuDLX(dlxBoard, res.dlxSteps, dlxSols, true);
            clock_t t4 = clock();
            res.dlxTimeMs = (int)((t4 - t3) * 1000 / CLOCKS_PER_SEC);

            if (!solved) res.outcome = "UNSOLV";
            else if (btSolver.getSolutionCount() == 1) res.outcome = "UNIQUE";
            else res.outcome = "MULTI";

        } else if (rec->type == "NQUEENS") {
            int n = atoi(rec->difficultyOrN.c_str());
            if (n <= 0) n = 8;

            // 1. Test Backtracking
            NQueensBoard btBoard(n);
            btBoard.loadFixedQueens(rec->puzzleData);
            BacktrackSolver btSolver;

            clock_t t1 = clock();
            bool solved = btSolver.solveNQueens(btBoard, true);
            clock_t t2 = clock();

            res.btSteps = btSolver.getStepCount();
            res.btTimeMs = (int)((t2 - t1) * 1000 / CLOCKS_PER_SEC);

            // 2. Test DLX
            NQueensBoard dlxBoard(n);
            dlxBoard.loadFixedQueens(rec->puzzleData);
            int dlxSols = 0;

            clock_t t3 = clock();
            solveNQueensDLX(dlxBoard, res.dlxSteps, dlxSols, true);
            clock_t t4 = clock();
            res.dlxTimeMs = (int)((t4 - t3) * 1000 / CLOCKS_PER_SEC);

            if (!solved) res.outcome = "UNSOLV";
            else if (btSolver.getSolutionCount() == 1) res.outcome = "UNIQUE";
            else res.outcome = "MULTI";
        }

        results[resultCount] = res;
        resultCount++;
    }
}

// Prints the comparison table using simple tab alignment
void BenchmarkRunner::printComparisonTable() const {
    cout << "\n================================================================================" << endl;
    cout << "          BENCHMARK COMPARISON: BACKTRACKING vs. DANCING LINKS (DLX)            " << endl;
    cout << "================================================================================" << endl;
    cout << "ID\tType\tDetail\tResult\tBT Steps\tBT(ms)\tDLX Steps\tDLX(ms)" << endl;
    cout << "--------------------------------------------------------------------------------" << endl;

    long long totalBtSteps = 0;
    long long totalDlxSteps = 0;
    int totalBtTime = 0;
    int totalDlxTime = 0;

    for (int i = 0; i < resultCount; i++) {
        BenchmarkResult r = results[i];
        totalBtSteps += r.btSteps;
        totalDlxSteps += r.dlxSteps;
        totalBtTime += r.btTimeMs;
        totalDlxTime += r.dlxTimeMs;

        string detail = r.difficultyOrN;
        if (detail == "UNSOLVABLE") {
            detail = "UNSOLV";
        }

        cout << r.puzzleId << "\t"
             << r.puzzleType << "\t"
             << detail << "\t"
             << r.outcome << "\t"
             << r.btSteps << "\t\t"
             << r.btTimeMs << "\t"
             << r.dlxSteps << "\t\t"
             << r.dlxTimeMs << endl;
    }

    cout << "--------------------------------------------------------------------------------" << endl;
    cout << "TOTAL PUZZLES TESTED      : " << resultCount << endl;
    cout << "TOTAL BACKTRACKING STEPS  : " << totalBtSteps << " (" << totalBtTime << " ms)" << endl;
    cout << "TOTAL DANCING LINKS STEPS : " << totalDlxSteps << " (" << totalDlxTime << " ms)" << endl;
    if (totalBtSteps > 0) {
        int savedPercent = (int)((totalBtSteps - totalDlxSteps) * 100 / totalBtSteps);
        cout << "DLX STEP REDUCTION        : " << savedPercent << "% fewer steps with DLX!" << endl;
    }
    cout << "================================================================================" << endl;
}
