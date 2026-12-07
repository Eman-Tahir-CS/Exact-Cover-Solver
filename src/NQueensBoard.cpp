#include "NQueensBoard.h"
#include <cstdlib>

// Allocates dynamic memory for an NxN 2D boolean array
void NQueensBoard::allocateBoard(int size) {
    dimension = size;
    board = new bool*[dimension];
    for (int currentRow = 0; currentRow < dimension; currentRow++) {
        board[currentRow] = new bool[dimension];
        for (int currentCol = 0; currentCol < dimension; currentCol++) {
            board[currentRow][currentCol] = false;
        }
    }
}

// Deallocates the 2D boolean array from heap memory
void NQueensBoard::deallocateBoard() {
    if (board != nullptr) {
        for (int currentRow = 0; currentRow < dimension; currentRow++) {
            delete[] board[currentRow];
        }
        delete[] board;
        board = nullptr;
    }
    dimension = 0;
}

// Constructor: Allocates NxN board
NQueensBoard::NQueensBoard(int boardDimension) {
    board = nullptr;
    if (boardDimension < 1) {
        boardDimension = 4;
    }
    allocateBoard(boardDimension);
}

// Destructor: Safely deallocates memory
NQueensBoard::~NQueensBoard() {
    deallocateBoard();
}

// Clears all queens from the board
void NQueensBoard::clear() {
    for (int currentRow = 0; currentRow < dimension; currentRow++) {
        for (int currentCol = 0; currentCol < dimension; currentCol++) {
            board[currentRow][currentCol] = false;
        }
    }
}

// Places a queen at (row, col)
void NQueensBoard::placeQueen(int row, int col) {
    if (row >= 0 && row < dimension && col >= 0 && col < dimension) {
        board[row][col] = true;
    }
}

// Removes a queen from (row, col)
void NQueensBoard::removeQueen(int row, int col) {
    if (row >= 0 && row < dimension && col >= 0 && col < dimension) {
        board[row][col] = false;
    }
}

// Checks if a queen is present at (row, col)
bool NQueensBoard::hasQueen(int row, int col) const {
    if (row >= 0 && row < dimension && col >= 0 && col < dimension) {
        return board[row][col];
    }
    return false;
}

// Returns the board dimension N
int NQueensBoard::getDimension() const {
    return dimension;
}

// Counts total number of queens on the board
int NQueensBoard::getQueenCount() const {
    int totalCount = 0;
    for (int currentRow = 0; currentRow < dimension; currentRow++) {
        for (int currentCol = 0; currentCol < dimension; currentCol++) {
            if (board[currentRow][currentCol]) {
                totalCount++;
            }
        }
    }
    return totalCount;
}

// Checks if placing a queen at (targetRow, targetCol) conflicts with any existing queen
bool NQueensBoard::isSafe(int targetRow, int targetCol) const {
    // Check same row
    for (int checkCol = 0; checkCol < dimension; checkCol++) {
        if (checkCol != targetCol && board[targetRow][checkCol]) {
            return false;
        }
    }

    // Check same column
    for (int checkRow = 0; checkRow < dimension; checkRow++) {
        if (checkRow != targetRow && board[checkRow][targetCol]) {
            return false;
        }
    }

    // Check upper-left diagonal
    int rowOffset = targetRow - 1;
    int colOffset = targetCol - 1;
    while (rowOffset >= 0 && colOffset >= 0) {
        if (board[rowOffset][colOffset]) {
            return false;
        }
        rowOffset--;
        colOffset--;
    }

    // Check lower-right diagonal
    rowOffset = targetRow + 1;
    colOffset = targetCol + 1;
    while (rowOffset < dimension && colOffset < dimension) {
        if (board[rowOffset][colOffset]) {
            return false;
        }
        rowOffset++;
        colOffset++;
    }

    // Check upper-right diagonal
    rowOffset = targetRow - 1;
    colOffset = targetCol + 1;
    while (rowOffset >= 0 && colOffset < dimension) {
        if (board[rowOffset][colOffset]) {
            return false;
        }
        rowOffset--;
        colOffset++;
    }

    // Check lower-left diagonal
    rowOffset = targetRow + 1;
    colOffset = targetCol - 1;
    while (rowOffset < dimension && colOffset >= 0) {
        if (board[rowOffset][colOffset]) {
            return false;
        }
        rowOffset++;
        colOffset--;
    }

    return true;
}

// Parses and places fixed pre-positioned queens from string e.g. "0:1,2:4" or "NONE"
bool NQueensBoard::loadFixedQueens(const std::string& queensSpecification) {
    clear();

    if (queensSpecification.empty() || queensSpecification == "NONE") {
        return true;
    }

    int currentPos = 0;
    int specLength = queensSpecification.length();

    while (currentPos < specLength) {
        // Skip commas or spaces
        while (currentPos < specLength && (queensSpecification[currentPos] == ',' || queensSpecification[currentPos] == ' ')) {
            currentPos++;
        }
        if (currentPos >= specLength) {
            break;
        }

        // Read row number
        int parsedRow = 0;
        bool hasRow = false;
        while (currentPos < specLength && queensSpecification[currentPos] >= '0' && queensSpecification[currentPos] <= '9') {
            parsedRow = (parsedRow * 10) + (queensSpecification[currentPos] - '0');
            currentPos++;
            hasRow = true;
        }

        if (!hasRow || currentPos >= specLength || queensSpecification[currentPos] != ':') {
            return false;
        }
        currentPos++; // Skip ':'

        // Read column number
        int parsedCol = 0;
        bool hasCol = false;
        while (currentPos < specLength && queensSpecification[currentPos] >= '0' && queensSpecification[currentPos] <= '9') {
            parsedCol = (parsedCol * 10) + (queensSpecification[currentPos] - '0');
            currentPos++;
            hasCol = true;
        }

        if (!hasCol) {
            return false;
        }

        // Validate board bounds
        if (parsedRow < 0 || parsedRow >= dimension || parsedCol < 0 || parsedCol >= dimension) {
            return false;
        }

        // Validate safety with existing fixed queens
        if (!isSafe(parsedRow, parsedCol)) {
            return false;
        }

        // Place the validated queen
        board[parsedRow][parsedCol] = true;
    }

    return true;
}

// Formatted display of the chessboard on console
void NQueensBoard::display() const {
    // Print column header numbers
    std::cout << "   ";
    for (int currentCol = 0; currentCol < dimension; currentCol++) {
        std::cout << " " << currentCol << " ";
    }
    std::cout << std::endl;

    std::cout << "   +";
    for (int currentCol = 0; currentCol < dimension; currentCol++) {
        std::cout << "---";
    }
    std::cout << "+" << std::endl;

    for (int currentRow = 0; currentRow < dimension; currentRow++) {
        if (currentRow < 10) {
            std::cout << " " << currentRow << " |";
        } else {
            std::cout << currentRow << " |";
        }

        for (int currentCol = 0; currentCol < dimension; currentCol++) {
            if (board[currentRow][currentCol]) {
                std::cout << " Q ";
            } else {
                std::cout << " . ";
            }
        }
        std::cout << "|" << std::endl;
    }

    std::cout << "   +";
    for (int currentCol = 0; currentCol < dimension; currentCol++) {
        std::cout << "---";
    }
    std::cout << "+" << std::endl;
}
