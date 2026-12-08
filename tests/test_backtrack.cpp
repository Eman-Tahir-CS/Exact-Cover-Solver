#include <iostream>
#include <string>
#include <cstdlib>
#include "BacktrackSolver.h"
#include "SudokuBoard.h"
#include "NQueensBoard.h"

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
    std::cout << "   RUNNING TEST: BacktrackSolver        " << std::endl;
    std::cout << "========================================" << std::endl;

    BacktrackSolver solver;

    // ----------------------------------------------------
    // Section 1: Sudoku Iterative Backtracking
    // ----------------------------------------------------
    std::cout << "\n--- Testing Sudoku Backtracking ---" << std::endl;

    // Test 1: Standard puzzle with UNIQUE solution
    SudokuBoard uniqueSudoku;
    std::string uniqueStr = "530070000600195000098000060800060003400803001700020006060000280000419005000080079";
    uniqueSudoku.loadPuzzle(uniqueStr);

    bool solvedUnique = solver.solveSudoku(uniqueSudoku, true);
    assertCondition(solvedUnique, "Unique Sudoku solved successfully");
    assertCondition(solver.getSolutionCount() == 1, "Detected exactly 1 unique solution");
    assertCondition(solver.getStepCount() > 0, "Step counter tracked search iterations");
    assertCondition(uniqueSudoku.isValid(), "Solved Sudoku board is valid");
    int emptyRow = -1, emptyCol = -1;
    assertCondition(!uniqueSudoku.findEmptyCell(emptyRow, emptyCol), "Solved Sudoku board has 0 empty cells");

    std::cout << "Unique Sudoku solved in " << solver.getStepCount() << " steps." << std::endl;

    // Test 2: Puzzle with MULTIPLE solutions (empty board or very few clues)
    SudokuBoard multiSudoku;
    // An empty puzzle or puzzle with two interchangeable cells
    std::string multiStr(81, '0');
    // Place a few clues that leave many valid solutions
    multiStr[0] = '1';
    multiStr[1] = '2';
    multiStr[2] = '3';
    multiSudoku.loadPuzzle(multiStr);

    bool solvedMulti = solver.solveSudoku(multiSudoku, true);
    assertCondition(solvedMulti, "Multi-solution Sudoku solved successfully");
    assertCondition(solver.getSolutionCount() >= 2, "Detected multiple solutions (stopped at 2)");
    assertCondition(multiSudoku.isValid(), "First returned solution is valid");

    // Test 3: UNSOLVABLE Sudoku puzzle (initial direct conflict)
    SudokuBoard unsolvableSudoku;
    std::string unsolvableStr(81, '0');
    unsolvableStr[0] = '9';
    unsolvableStr[1] = '9'; // Direct duplicate in row 0
    // Load will reject, or if we force it via setCell:
    unsolvableSudoku.setCell(0, 0, 9);
    unsolvableSudoku.setCell(0, 1, 9);
    bool solvedUnsolvable = solver.solveSudoku(unsolvableSudoku, true);
    assertCondition(!solvedUnsolvable, "Detected unsolvable puzzle with direct row conflict");
    assertCondition(solver.getSolutionCount() == 0, "Solution count is 0 for unsolvable puzzle");

    // Test 4: Unsolvable Sudoku puzzle (no initial duplicate, but contradictory cell)
    // Box 0 has 1,2,3,4,5,6,7,8. Then cell (0,8) and (1,8) and (2,8) block 9 from row 0, 1, 2.
    SudokuBoard trickyUnsolvable;
    std::string trickyStr = "123000009456000009780000009000000000000000000000000000000000000000000000000000000";
    // In box 0, cells are 1..8 and empty (2,2). But column 8 has 9 in rows 0, 1, 2!
    // So 9 cannot be in row 0, row 1, or row 2. But box 0 must have 9! Contradiction!
    trickyUnsolvable.loadPuzzle(trickyStr);
    bool solvedTricky = solver.solveSudoku(trickyUnsolvable, true);
    assertCondition(!solvedTricky, "Detected mathematically unsolvable puzzle (contradictory clues)");
    assertCondition(solver.getSolutionCount() == 0, "Solution count is 0 for contradictory puzzle");

    // ----------------------------------------------------
    // Section 2: N-Queens Iterative Backtracking
    // ----------------------------------------------------
    std::cout << "\n--- Testing N-Queens Backtracking ---" << std::endl;

    // Test 5: N = 4 (has exactly 2 solutions)
    NQueensBoard board4(4);
    bool solvedN4 = solver.solveNQueens(board4, true);
    assertCondition(solvedN4, "4-Queens solved successfully");
    assertCondition(solver.getSolutionCount() == 2, "4-Queens detected 2 solutions (stopped at 2)");
    assertCondition(board4.getQueenCount() == 4, "4 queens placed on board");
    std::cout << "4-Queens solved in " << solver.getStepCount() << " steps." << std::endl;

    // Test 6: N = 8 (standard 8-Queens)
    NQueensBoard board8(8);
    bool solvedN8 = solver.solveNQueens(board8, true);
    assertCondition(solvedN8, "8-Queens solved successfully");
    assertCondition(solver.getSolutionCount() >= 2, "8-Queens detected multiple solutions (stopped at 2)");
    assertCondition(board8.getQueenCount() == 8, "8 queens placed on board");
    std::cout << "8-Queens solved in " << solver.getStepCount() << " steps." << std::endl;

    // Test 7: N = 2 and N = 3 (IMPOSSIBLE puzzles)
    NQueensBoard board2(2);
    bool solvedN2 = solver.solveNQueens(board2, true);
    assertCondition(!solvedN2, "2-Queens correctly identified as unsolvable");
    assertCondition(solver.getSolutionCount() == 0, "Solution count is 0 for N=2");

    NQueensBoard board3(3);
    bool solvedN3 = solver.solveNQueens(board3, true);
    assertCondition(!solvedN3, "3-Queens correctly identified as unsolvable");
    assertCondition(solver.getSolutionCount() == 0, "Solution count is 0 for N=3");

    // Test 8: Fixed queens (Valid fixed queen)
    NQueensBoard fixedBoard(8);
    fixedBoard.loadFixedQueens("0:3"); // Place queen at row 0, col 3
    bool solvedFixed = solver.solveNQueens(fixedBoard, true);
    assertCondition(solvedFixed, "8-Queens with valid fixed queen solved successfully");
    assertCondition(fixedBoard.hasQueen(0, 3), "Fixed queen at (0,3) remains in final solution");

    // Test 9: Fixed queens (Conflicting fixed queens: row 0 col 0, and row 1 col 1)
    NQueensBoard badFixedBoard(8);
    badFixedBoard.placeQueen(0, 0);
    badFixedBoard.placeQueen(1, 1);
    bool solvedBadFixed = solver.solveNQueens(badFixedBoard, true);
    assertCondition(!solvedBadFixed, "Detected unsolvable N-Queens with attacking fixed queens");
    assertCondition(solver.getSolutionCount() == 0, "Solution count is 0 for attacking fixed queens");

    std::cout << "\n========================================" << std::endl;
    std::cout << " ALL BACKTRACK SOLVER TESTS PASSED!     " << std::endl;
    std::cout << "========================================" << std::endl;

    return 0;
}
