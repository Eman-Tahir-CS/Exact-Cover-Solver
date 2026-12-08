#include "SudokuBoard.h"

// Allocates dynamic memory for the 9x9 grid array
void SudokuBoard::allocateGrid() {
    grid = new int*[BOARD_SIZE];
    for (int currentRow = 0; currentRow < BOARD_SIZE; currentRow++) {
        grid[currentRow] = new int[BOARD_SIZE];
        for (int currentCol = 0; currentCol < BOARD_SIZE; currentCol++) {
            grid[currentRow][currentCol] = 0;
        }
    }
}

// Deallocates all dynamically allocated rows and the main pointer array
void SudokuBoard::deallocateGrid() {
    if (grid != nullptr) {
        for (int currentRow = 0; currentRow < BOARD_SIZE; currentRow++) {
            delete[] grid[currentRow];
        }
        delete[] grid;
        grid = nullptr;
    }
}

// Constructor: Initializes the 9x9 board with zeroes
SudokuBoard::SudokuBoard() {
    grid = nullptr;
    allocateGrid();
}

// Destructor: Safely frees heap memory
SudokuBoard::~SudokuBoard() {
    deallocateGrid();
}

// Resets all 81 cells of the grid to empty (0)
void SudokuBoard::clear() {
    for (int currentRow = 0; currentRow < BOARD_SIZE; currentRow++) {
        for (int currentCol = 0; currentCol < BOARD_SIZE; currentCol++) {
            grid[currentRow][currentCol] = 0;
        }
    }
}

// Loads puzzle from an 81-character string ('0' or '.' = empty, '1'-'9' = filled)
bool SudokuBoard::loadPuzzle(const std::string& puzzleString) {
    if (puzzleString.length() != 81) {
        return false;
    }

    // First validate all characters
    for (int index = 0; index < 81; index++) {
        char currentChar = puzzleString[index];
        bool isDigit = (currentChar >= '0' && currentChar <= '9');
        bool isDot = (currentChar == '.');
        if (!isDigit && !isDot) {
            return false;
        }
    }

    // Now populate the grid
    int stringIndex = 0;
    for (int currentRow = 0; currentRow < BOARD_SIZE; currentRow++) {
        for (int currentCol = 0; currentCol < BOARD_SIZE; currentCol++) {
            char currentChar = puzzleString[stringIndex];
            if (currentChar == '.' || currentChar == '0') {
                grid[currentRow][currentCol] = 0;
            } else {
                grid[currentRow][currentCol] = currentChar - '0';
            }
            stringIndex++;
        }
    }

    return isValid();
}

// Serializes the board into an 81-character string
std::string SudokuBoard::toString() const {
    std::string resultString = "";
    for (int currentRow = 0; currentRow < BOARD_SIZE; currentRow++) {
        for (int currentCol = 0; currentCol < BOARD_SIZE; currentCol++) {
            int cellValue = grid[currentRow][currentCol];
            if (cellValue == 0) {
                resultString += ".";
            } else {
                resultString += (char)('0' + cellValue);
            }
        }
    }
    return resultString;
}

// Neatly prints the 9x9 board with sub-grid borders
void SudokuBoard::display() const {
    std::cout << "+-------+-------+-------+" << std::endl;
    for (int currentRow = 0; currentRow < BOARD_SIZE; currentRow++) {
        std::cout << "| ";
        for (int currentCol = 0; currentCol < BOARD_SIZE; currentCol++) {
            int cellValue = grid[currentRow][currentCol];
            if (cellValue == 0) {
                std::cout << ". ";
            } else {
                std::cout << cellValue << " ";
            }
            if ((currentCol + 1) % 3 == 0) {
                std::cout << "| ";
            }
        }
        std::cout << std::endl;
        if ((currentRow + 1) % 3 == 0) {
            std::cout << "+-------+-------+-------+" << std::endl;
        }
    }
}

// Checks if placing testDigit at (targetRow, targetCol) is allowed by Sudoku rules
bool SudokuBoard::isSafe(int targetRow, int targetCol, int testDigit) const {
    // Check row constraint
    for (int checkCol = 0; checkCol < BOARD_SIZE; checkCol++) {
        if (checkCol != targetCol && grid[targetRow][checkCol] == testDigit) {
            return false;
        }
    }

    // Check column constraint
    for (int checkRow = 0; checkRow < BOARD_SIZE; checkRow++) {
        if (checkRow != targetRow && grid[checkRow][targetCol] == testDigit) {
            return false;
        }
    }

    // Check 3x3 box constraint
    int boxStartRow = (targetRow / BOX_SIZE) * BOX_SIZE;
    int boxStartCol = (targetCol / BOX_SIZE) * BOX_SIZE;
    for (int rowOffset = 0; rowOffset < BOX_SIZE; rowOffset++) {
        for (int colOffset = 0; colOffset < BOX_SIZE; colOffset++) {
            int checkRow = boxStartRow + rowOffset;
            int checkCol = boxStartCol + colOffset;
            if ((checkRow != targetRow || checkCol != targetCol) && grid[checkRow][checkCol] == testDigit) {
                return false;
            }
        }
    }

    return true;
}

// Finds the first empty cell (value 0). Returns true if found, false if board is full
bool SudokuBoard::findEmptyCell(int& outRow, int& outCol) const {
    for (int currentRow = 0; currentRow < BOARD_SIZE; currentRow++) {
        for (int currentCol = 0; currentCol < BOARD_SIZE; currentCol++) {
            if (grid[currentRow][currentCol] == 0) {
                outRow = currentRow;
                outCol = currentCol;
                return true;
            }
        }
    }
    return false;
}

// Checks if the current board state has any duplicate digits in rows, columns, or boxes
bool SudokuBoard::isValid() const {
    for (int currentRow = 0; currentRow < BOARD_SIZE; currentRow++) {
        for (int currentCol = 0; currentCol < BOARD_SIZE; currentCol++) {
            int digit = grid[currentRow][currentCol];
            if (digit != 0) {
                if (!isSafe(currentRow, currentCol, digit)) {
                    return false;
                }
            }
        }
    }
    return true;
}

// Returns the value at grid[row][col]
int SudokuBoard::getCell(int row, int col) const {
    if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE) {
        return grid[row][col];
    }
    return -1;
}

// Updates the value at grid[row][col]
void SudokuBoard::setCell(int row, int col, int value) {
    if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE) {
        grid[row][col] = value;
    }
}
