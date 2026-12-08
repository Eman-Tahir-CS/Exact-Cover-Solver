#include <iostream>
#include <string>
#include <cstdlib>
#include "PuzzleManager.h"
#include "PuzzleRecord.h"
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
    std::cout << "   RUNNING TEST: Dataset Verification   " << std::endl;
    std::cout << "========================================" << std::endl;

    PuzzleManager manager;
    bool loadSuccess = manager.loadFromFile("data/puzzles.txt");
    assertCondition(loadSuccess, "Opened and loaded data/puzzles.txt");
    assertCondition(manager.getCount() == 1200, "Successfully parsed all 1,200 records into PuzzleManager");

    // Test O(1) hash table lookups for diverse IDs
    PuzzleRecord* rSudEasy = manager.getPuzzle("SUD0001");
    assertCondition(rSudEasy != nullptr && rSudEasy->type == "SUDOKU" && rSudEasy->difficultyOrN == "EASY", 
                    "HashTable lookup SUD0001: found EASY Sudoku");

    PuzzleRecord* rSudMulti = manager.getPuzzle("SUD0450");
    assertCondition(rSudMulti != nullptr && rSudMulti->type == "SUDOKU" && rSudMulti->difficultyOrN == "MULTI", 
                    "HashTable lookup SUD0450: found MULTI Sudoku");

    PuzzleRecord* rSudUnsolvable = manager.getPuzzle("SUD0550");
    assertCondition(rSudUnsolvable != nullptr && rSudUnsolvable->type == "SUDOKU" && rSudUnsolvable->difficultyOrN == "UNSOLVABLE", 
                    "HashTable lookup SUD0550: found UNSOLVABLE Sudoku");

    PuzzleRecord* rNqStd = manager.getPuzzle("NQ0001");
    assertCondition(rNqStd != nullptr && rNqStd->type == "NQUEENS" && rNqStd->puzzleData == "NONE", 
                    "HashTable lookup NQ0001: found standard N-Queens");

    PuzzleRecord* rNqFixed = manager.getPuzzle("NQ0200");
    assertCondition(rNqFixed != nullptr && rNqFixed->type == "NQUEENS" && rNqFixed->puzzleData != "NONE", 
                    "HashTable lookup NQ0200: found fixed queens N-Queens");

    PuzzleRecord* rNqUnsolvable = manager.getPuzzle("NQ0600");
    assertCondition(rNqUnsolvable != nullptr && rNqUnsolvable->type == "NQUEENS" && rNqUnsolvable->puzzleData == "0:0,1:1", 
                    "HashTable lookup NQ0600: found attacking fixed queens");

    // Test solving a puzzle loaded from the dataset with both solvers
    SudokuBoard boardBt;
    SudokuBoard boardDlx;
    boardBt.loadPuzzle(rSudEasy->puzzleData);
    boardDlx.loadPuzzle(rSudEasy->puzzleData);

    BacktrackSolver bt;
    bool btSolved = bt.solveSudoku(boardBt, true);
    assertCondition(btSolved && bt.getSolutionCount() == 1, "BacktrackSolver solved SUD0001 as unique");

    long long dlxSteps = 0;
    int dlxSolutions = 0;
    bool dlxSolved = solveSudokuDLX(boardDlx, dlxSteps, dlxSolutions, true);
    assertCondition(dlxSolved && dlxSolutions == 1, "DLX solved SUD0001 as unique");

    assertCondition(boardBt.toString() == boardDlx.toString(), "Both solvers agree on identical solution for SUD0001");

    std::cout << "\n========================================" << std::endl;
    std::cout << " ALL DATASET VERIFICATION TESTS PASSED! " << std::endl;
    std::cout << "========================================" << std::endl;

    return 0;
}
