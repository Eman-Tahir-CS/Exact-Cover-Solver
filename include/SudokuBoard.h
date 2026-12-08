#ifndef SUDOKU_BOARD_H
#define SUDOKU_BOARD_H

#include <iostream>
#include <string>

// ============================================================================
// Class: SudokuBoard
// Description: Represents a standard 9x9 Sudoku puzzle board.
//              Manages dynamically allocated 2D array grid, provides validation,
//              safety checking, empty-cell search, and console display.
// Memory Invariant: grid owns 9 dynamically allocated rows on the heap.
//                   Destructor strictly deletes all rows and the grid array.
// ============================================================================
class SudokuBoard {
private:
    // Pointer to dynamic 2D array representing 9 rows of 9 integers
    int** grid;

    // Fixed dimensions for standard Sudoku
    static const int BOARD_SIZE = 9;
    static const int BOX_SIZE = 3;

    // Helper to allocate the 2D grid array on heap
    void allocateGrid();

    // Helper to deallocate the 2D grid array from heap
    void deallocateGrid();

    // Disabled copy constructor to prevent accidental shallow copies
    SudokuBoard(const SudokuBoard& other);

    // Disabled assignment operator
    SudokuBoard& operator=(const SudokuBoard& other);

public:
    // Constructor: Allocates 9x9 grid and initializes all cells to 0
    SudokuBoard();

    // Destructor: Deallocates 2D grid memory
    ~SudokuBoard();

    // Clears all cells in the grid, resetting them to 0
    void clear();

    // Loads a puzzle from an 81-character string ('0' or '.' denotes empty)
    // Returns true if valid format and load succeeded, false otherwise
    bool loadPuzzle(const std::string& puzzleString);

    // Exports the current board as an 81-character string
    std::string toString() const;

    // Displays the current board in a formatted 9x9 grid with 3x3 block borders
    void display() const;

    // Checks if placing a digit at (row, col) violates Sudoku rules
    // (must not exist in same row, column, or 3x3 box)
    bool isSafe(int targetRow, int targetCol, int testDigit) const;

    // Finds the first empty cell (cell with value 0)
    // Stores coordinates in outRow and outCol; returns true if found, false if board is full
    bool findEmptyCell(int& outRow, int& outCol) const;

    // Validates whether the current board state conforms to Sudoku rules
    // (no duplicates among non-zero entries in rows, columns, or 3x3 boxes)
    bool isValid() const;

    // Getter for a specific cell's value
    int getCell(int row, int col) const;

    // Setter for a specific cell's value
    void setCell(int row, int col, int value);

    // Returns fixed board dimension (9)
    static int getBoardSize() {
        return BOARD_SIZE;
    }

    // Returns fixed sub-box dimension (3)
    static int getBoxSize() {
        return BOX_SIZE;
    }
};

#endif // SUDOKU_BOARD_H
