#include <iostream>
#include <string>
#include <cstdlib>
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
    std::cout << "   RUNNING TEST: Sudoku & N-Queens      " << std::endl;
    std::cout << "========================================" << std::endl;

    // ----------------------------------------------------
    // Section 1: SudokuBoard Verification
    // ----------------------------------------------------
    std::cout << "\n--- Testing SudokuBoard ---" << std::endl;

    SudokuBoard sudoku;
    int emptyRow = -1;
    int emptyCol = -1;
    assertCondition(sudoku.findEmptyCell(emptyRow, emptyCol), "Empty board finds (0,0) as first empty cell");
    assertCondition(emptyRow == 0 && emptyCol == 0, "Initial empty cell coordinates are (0,0)");

    // Standard valid puzzle string (classical easy puzzle)
    std::string validPuzzle = "530070000600195000098000060800060003400803001700020006060000280000419005000080079";
    bool loadSuccess = sudoku.loadPuzzle(validPuzzle);
    assertCondition(loadSuccess, "Load valid 81-character Sudoku string");
    assertCondition(sudoku.getCell(0, 0) == 5, "Cell (0,0) holds digit 5");
    assertCondition(sudoku.getCell(0, 1) == 3, "Cell (0,1) holds digit 3");
    assertCondition(sudoku.getCell(0, 2) == 0, "Cell (0,2) is empty (0)");

    // Test safety checks on cell (0,2):
    // In row 0 we have 5, 3, 7. In col 2 we have 8 (from row 2). In box 0 we have 5,3, 6, 9,8.
    // Placing 5 should fail (same row and box)
    assertCondition(!sudoku.isSafe(0, 2, 5), "isSafe rejects 5 in cell (0,2) due to row/box conflict");
    // Placing 8 should fail (same col and box)
    assertCondition(!sudoku.isSafe(0, 2, 8), "isSafe rejects 8 in cell (0,2) due to column/box conflict");
    // Placing 1 should fail (1 is in col 2? Row 7 has 1 at col 4, row 1 has 1 at col 3).
    // Let's test a valid candidate for (0,2): {1, 2, 4} are candidates for (0,2)
    assertCondition(sudoku.isSafe(0, 2, 4), "isSafe accepts valid candidate digit 4 in cell (0,2)");

    // Test rejection of invalid puzzles
    SudokuBoard invalidSudoku;
    assertCondition(!invalidSudoku.loadPuzzle("12345"), "Rejects puzzle string with length != 81");
    std::string badChars(80, '0');
    badChars += "X";
    assertCondition(!invalidSudoku.loadPuzzle(badChars), "Rejects puzzle string with illegal characters");

    // Rejects puzzle with immediate duplicate conflict in row
    std::string conflictPuzzle(81, '0');
    conflictPuzzle[0] = '5';
    conflictPuzzle[1] = '5'; // Two 5s in row 0
    assertCondition(!invalidSudoku.loadPuzzle(conflictPuzzle), "Rejects puzzle with duplicate numbers in same row");

    // Test findEmptyCell on loaded board
    assertCondition(sudoku.findEmptyCell(emptyRow, emptyCol), "Finds empty cell on partially filled board");
    assertCondition(emptyRow == 0 && emptyCol == 2, "First empty cell is correctly found at (0,2)");

    // ----------------------------------------------------
    // Section 2: NQueensBoard Verification
    // ----------------------------------------------------
    std::cout << "\n--- Testing NQueensBoard ---" << std::endl;

    NQueensBoard queensBoard(8);
    assertCondition(queensBoard.getDimension() == 8, "N-Queens board dimension is 8");
    assertCondition(queensBoard.getQueenCount() == 0, "Initial board has 0 queens");

    // Place a queen at (0, 0)
    queensBoard.placeQueen(0, 0);
    assertCondition(queensBoard.hasQueen(0, 0), "Queen placed at (0,0)");
    assertCondition(queensBoard.getQueenCount() == 1, "Queen count is 1");

    // Same row conflict
    assertCondition(!queensBoard.isSafe(0, 4), "Conflict detected in same row (0,4)");
    // Same column conflict
    assertCondition(!queensBoard.isSafe(5, 0), "Conflict detected in same column (5,0)");
    // Main diagonal conflict
    assertCondition(!queensBoard.isSafe(3, 3), "Conflict detected on main diagonal (3,3)");
    // Safe position
    assertCondition(queensBoard.isSafe(1, 2), "Position (1,2) is safe from queen at (0,0)");

    // Remove queen
    queensBoard.removeQueen(0, 0);
    assertCondition(!queensBoard.hasQueen(0, 0), "Queen removed from (0,0)");
    assertCondition(queensBoard.getQueenCount() == 0, "Queen count is 0 after removal");

    // Test loadFixedQueens
    assertCondition(queensBoard.loadFixedQueens("NONE"), "loadFixedQueens accepts 'NONE'");
    assertCondition(queensBoard.loadFixedQueens("0:1,1:3"), "loadFixedQueens accepts safe queens '0:1,1:3'");
    assertCondition(queensBoard.hasQueen(0, 1) && queensBoard.hasQueen(1, 3), "Fixed queens properly placed");
    assertCondition(queensBoard.getQueenCount() == 2, "Board has 2 fixed queens");

    // Test conflict detection in fixed queens string
    assertCondition(!queensBoard.loadFixedQueens("0:0,1:1"), "loadFixedQueens rejects diagonal conflict '0:0,1:1'");
    assertCondition(!queensBoard.loadFixedQueens("0:2,0:5"), "loadFixedQueens rejects row conflict '0:2,0:5'");
    assertCondition(!queensBoard.loadFixedQueens("0:10"), "loadFixedQueens rejects out-of-bounds coordinate");

    std::cout << "\n========================================" << std::endl;
    std::cout << " ALL SUDOKU & N-QUEENS TESTS PASSED!    " << std::endl;
    std::cout << "========================================" << std::endl;

    return 0;
}
