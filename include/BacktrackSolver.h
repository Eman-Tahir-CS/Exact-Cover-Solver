#ifndef BACKTRACK_SOLVER_H
#define BACKTRACK_SOLVER_H

#include <iostream>
#include <string>
#include "Stack.h"
#include "SudokuBoard.h"
#include "NQueensBoard.h"

// Frame structure storing state for iterative Sudoku backtracking on our custom Stack
struct SudokuBacktrackFrame {
    int row;
    int col;
    int nextCandidateDigit; // Digits 1 through 9 to test
};

// Frame structure storing state for iterative N-Queens backtracking on our custom Stack
struct NQueensBacktrackFrame {
    int row;
    int nextCandidateCol;   // Columns 0 through N-1 to test
    bool isFixed;           // True if this row had a fixed pre-placed queen
};

// ============================================================================
// Class: BacktrackSolver
// Description: Solves Sudoku and N-Queens puzzles using strict iterative
//              backtracking (NO recursion) via our custom dynamic Stack<T>.
//              Tracks step count and counts solutions (stops at 2 to detect
//              multi-solution puzzles).
// ============================================================================
class BacktrackSolver {
private:
    long long stepCount;
    int solutionCount;

    // Helper to copy cell values from source board to destination board
    void copySudoku(const SudokuBoard& source, SudokuBoard& destination);

    // Helper to copy queen positions from source board to destination board
    void copyNQueens(const NQueensBoard& source, NQueensBoard& destination);

    // Disabled copy constructor to prevent accidental shallow copies
    BacktrackSolver(const BacktrackSolver& other);

    // Disabled assignment operator
    BacktrackSolver& operator=(const BacktrackSolver& other);

public:
    // Constructor: Initializes step and solution counters
    BacktrackSolver();

    // Destructor
    ~BacktrackSolver();

    // Solves 9x9 Sudoku using iterative backtracking.
    // If stopAtTwo is true, stops after detecting >= 2 solutions.
    // On success, sets board to the first found solution and returns true.
    bool solveSudoku(SudokuBoard& board, bool stopAtTwo = true);

    // Solves N-Queens using iterative backtracking.
    // Respects any pre-placed fixed queens.
    // On success, sets board to the first found solution and returns true.
    bool solveNQueens(NQueensBoard& board, bool stopAtTwo = true);

    // Returns total search steps taken during the last solve
    long long getStepCount() const;

    // Returns total solutions found (0 = unsolvable, 1 = unique, 2 = multiple)
    int getSolutionCount() const;

    // Resets counters before starting a new solve
    void resetCounters();
};

#endif // BACKTRACK_SOLVER_H
