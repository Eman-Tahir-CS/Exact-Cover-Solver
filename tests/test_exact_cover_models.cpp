#include <iostream>
#include <string>
#include <cstdlib>
#include "SudokuBoard.h"
#include "NQueensBoard.h"
#include "BacktrackSolver.h"
#include "ExactCoverModel.h"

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
    std::cout << "   RUNNING TEST: Exact Cover Models     " << std::endl;
    std::cout << "========================================" << std::endl;

    // ----------------------------------------------------
    // Section 1: Sudoku DLX Exact Cover
    // ----------------------------------------------------
    std::cout << "\n--- Testing Sudoku Exact Cover via DLX ---" << std::endl;

    // Test 1: Unique Sudoku
    SudokuBoard sudokuDlx;
    std::string uniqueStr = "530070000600195000098000060800060003400803001700020006060000280000419005000080079";
    sudokuDlx.loadPuzzle(uniqueStr);

    long long dlxSteps = 0;
    int dlxSolutions = 0;
    bool solvedUnique = solveSudokuDLX(sudokuDlx, dlxSteps, dlxSolutions, true);

    assertCondition(solvedUnique, "Sudoku DLX solved unique puzzle successfully");
    assertCondition(dlxSolutions == 1, "Sudoku DLX detected exactly 1 unique solution");
    assertCondition(dlxSteps > 0, "Sudoku DLX tracked search steps");
    assertCondition(sudokuDlx.isValid(), "Sudoku DLX solution board is valid");
    int emptyRow = -1, emptyCol = -1;
    assertCondition(!sudokuDlx.findEmptyCell(emptyRow, emptyCol), "Sudoku DLX solution has zero empty cells");
    std::cout << "Sudoku DLX solved in " << dlxSteps << " steps." << std::endl;

    // Compare against Backtracking solution
    SudokuBoard sudokuBt;
    sudokuBt.loadPuzzle(uniqueStr);
    BacktrackSolver btSolver;
    btSolver.solveSudoku(sudokuBt, true);
    assertCondition(sudokuDlx.toString() == sudokuBt.toString(), 
                    "DLX solution and Backtracking solution match identically");

    // Test 2: Multi-solution Sudoku
    SudokuBoard multiSudoku;
    std::string multiStr(81, '0');
    multiStr[0] = '1';
    multiStr[1] = '2';
    multiSudoku.loadPuzzle(multiStr);
    bool solvedMulti = solveSudokuDLX(multiSudoku, dlxSteps, dlxSolutions, true);
    assertCondition(solvedMulti, "Sudoku DLX solved multi-solution puzzle");
    assertCondition(dlxSolutions >= 2, "Sudoku DLX detected multiple solutions (stopped at 2)");

    // Test 3: Unsolvable Sudoku
    SudokuBoard unsolvableSudoku;
    unsolvableSudoku.setCell(0, 0, 5);
    unsolvableSudoku.setCell(0, 1, 5); // Conflict
    bool solvedUnsolvable = solveSudokuDLX(unsolvableSudoku, dlxSteps, dlxSolutions, true);
    assertCondition(!solvedUnsolvable, "Sudoku DLX correctly identified unsolvable puzzle");
    assertCondition(dlxSolutions == 0, "Sudoku DLX reports 0 solutions for unsolvable puzzle");

    // ----------------------------------------------------
    // Section 2: N-Queens DLX Exact Cover
    // ----------------------------------------------------
    std::cout << "\n--- Testing N-Queens Exact Cover via DLX ---" << std::endl;

    // Test 4: 4-Queens DLX
    NQueensBoard board4(4);
    long long nqSteps = 0;
    int nqSolutions = 0;
    bool solvedN4 = solveNQueensDLX(board4, nqSteps, nqSolutions, true);
    assertCondition(solvedN4, "4-Queens DLX solved successfully");
    assertCondition(nqSolutions == 2, "4-Queens DLX detected exactly 2 solutions");
    assertCondition(board4.getQueenCount() == 4, "4-Queens DLX placed 4 queens");
    std::cout << "4-Queens DLX solved in " << nqSteps << " steps." << std::endl;

    // Test 5: 8-Queens DLX
    NQueensBoard board8(8);
    bool solvedN8 = solveNQueensDLX(board8, nqSteps, nqSolutions, true);
    assertCondition(solvedN8, "8-Queens DLX solved successfully");
    assertCondition(nqSolutions >= 2, "8-Queens DLX detected multiple solutions (stopped at 2)");
    assertCondition(board8.getQueenCount() == 8, "8-Queens DLX placed 8 queens");
    std::cout << "8-Queens DLX solved in " << nqSteps << " steps." << std::endl;

    // Test 6: N=2 and N=3 (impossible)
    NQueensBoard board2(2);
    bool solvedN2 = solveNQueensDLX(board2, nqSteps, nqSolutions, true);
    assertCondition(!solvedN2, "2-Queens DLX correctly identified as unsolvable");
    assertCondition(nqSolutions == 0, "2-Queens DLX reports 0 solutions");

    NQueensBoard board3(3);
    bool solvedN3 = solveNQueensDLX(board3, nqSteps, nqSolutions, true);
    assertCondition(!solvedN3, "3-Queens DLX correctly identified as unsolvable");
    assertCondition(nqSolutions == 0, "3-Queens DLX reports 0 solutions");

    // Test 7: Fixed Queens DLX
    NQueensBoard fixedBoard(8);
    fixedBoard.loadFixedQueens("0:3");
    bool solvedFixed = solveNQueensDLX(fixedBoard, nqSteps, nqSolutions, true);
    assertCondition(solvedFixed, "8-Queens DLX with fixed queen solved successfully");
    assertCondition(fixedBoard.hasQueen(0, 3), "Fixed queen at (0,3) preserved in DLX solution");

    // Test 8: Conflicting Fixed Queens DLX
    NQueensBoard badFixed(8);
    badFixed.placeQueen(0, 0);
    badFixed.placeQueen(1, 1);
    bool solvedBadFixed = solveNQueensDLX(badFixed, nqSteps, nqSolutions, true);
    assertCondition(!solvedBadFixed, "8-Queens DLX detected conflicting fixed queens");
    assertCondition(nqSolutions == 0, "0 solutions for conflicting fixed queens");

    std::cout << "\n========================================" << std::endl;
    std::cout << " ALL EXACT COVER MODEL TESTS PASSED!    " << std::endl;
    std::cout << "========================================" << std::endl;

    return 0;
}
