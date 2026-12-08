#ifndef NQUEENS_BOARD_H
#define NQUEENS_BOARD_H

#include <iostream>
#include <string>

// ============================================================================
// Class: NQueensBoard
// Description: Represents an N x N chessboard for the N-Queens problem.
//              Manages dynamically allocated 2D boolean array, provides safety
//              checks, placement/removal of queens, fixed-queen loading,
//              and formatted console display.
// ============================================================================
class NQueensBoard {
private:
    // Pointer to dynamic 2D array representing NxN chessboard squares
    // true indicates a queen is placed on that square; false means empty
    bool** board;

    // Dimension of the board (number of rows and columns)
    int dimension;

    // Helper to allocate the 2D boolean board array on heap
    void allocateBoard(int size);

    // Helper to deallocate the 2D boolean board array from heap
    void deallocateBoard();

    // Disabled copy constructor to prevent accidental shallow copies
    NQueensBoard(const NQueensBoard& other);

    // Disabled assignment operator
    NQueensBoard& operator=(const NQueensBoard& other);

public:
    // Constructor: Allocates an NxN chessboard, initializes all cells to false
    NQueensBoard(int boardDimension);

    // Destructor: Safely frees dynamic memory
    ~NQueensBoard();

    // Clears all queens from the board
    void clear();

    // Places a queen at specified (row, col)
    void placeQueen(int row, int col);

    // Removes a queen from specified (row, col)
    void removeQueen(int row, int col);

    // Checks whether a queen is currently placed at (row, col)
    bool hasQueen(int row, int col) const;

    // Returns the board dimension N
    int getDimension() const;

    // Checks if placing a queen at (targetRow, targetCol) is safe from attacks
    // (no other queen in same row, column, or either diagonal)
    bool isSafe(int targetRow, int targetCol) const;

    // Loads fixed queens from a string specification, e.g. "NONE" or "0:1,2:4"
    // Returns true if valid and all fixed queens are mutually non-attacking
    bool loadFixedQueens(const std::string& queensSpecification);

    // Formats and displays the chessboard on console with coordinates
    void display() const;

    // Counts how many queens are currently placed on the board
    int getQueenCount() const;
};

#endif // NQUEENS_BOARD_H
