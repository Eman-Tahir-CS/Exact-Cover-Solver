#include "BacktrackSolver.h"

// Constructor
BacktrackSolver::BacktrackSolver() {
    stepCount = 0;
    solutionCount = 0;
}

// Destructor
BacktrackSolver::~BacktrackSolver() {
    // No heap memory directly owned by BacktrackSolver; Stack cleans itself
}

// Resets metrics before starting a new search
void BacktrackSolver::resetCounters() {
    stepCount = 0;
    solutionCount = 0;
}

// Copies all cell values from source SudokuBoard to destination SudokuBoard
void BacktrackSolver::copySudoku(const SudokuBoard& source, SudokuBoard& destination) {
    for (int currentRow = 0; currentRow < 9; currentRow++) {
        for (int currentCol = 0; currentCol < 9; currentCol++) {
            destination.setCell(currentRow, currentCol, source.getCell(currentRow, currentCol));
        }
    }
}

// Copies all queen positions from source NQueensBoard to destination NQueensBoard
void BacktrackSolver::copyNQueens(const NQueensBoard& source, NQueensBoard& destination) {
    destination.clear();
    int boardDimension = source.getDimension();
    for (int currentRow = 0; currentRow < boardDimension; currentRow++) {
        for (int currentCol = 0; currentCol < boardDimension; currentCol++) {
            if (source.hasQueen(currentRow, currentCol)) {
                destination.placeQueen(currentRow, currentCol);
            }
        }
    }
}

// Solves Sudoku using strict iterative backtracking on our custom Stack
bool BacktrackSolver::solveSudoku(SudokuBoard& board, bool stopAtTwo) {
    resetCounters();

    // Verify initial board validity
    if (!board.isValid()) {
        solutionCount = 0;
        return false;
    }

    SudokuBoard savedSolution;

    // Check if the board is already completely solved
    int initialEmptyRow = -1;
    int initialEmptyCol = -1;
    if (!board.findEmptyCell(initialEmptyRow, initialEmptyCol)) {
        solutionCount = 1;
        return true;
    }

    Stack<SudokuBacktrackFrame> searchStack;

    // Push initial empty cell onto stack
    SudokuBacktrackFrame firstFrame;
    firstFrame.row = initialEmptyRow;
    firstFrame.col = initialEmptyCol;
    firstFrame.nextCandidateDigit = 1;
    searchStack.push(firstFrame);

    while (!searchStack.isEmpty()) {
        stepCount++;

        SudokuBacktrackFrame currentFrame;
        searchStack.pop(currentFrame);

        int currentRow = currentFrame.row;
        int currentCol = currentFrame.col;
        int startDigit = currentFrame.nextCandidateDigit;

        // Reset current cell before trying candidates
        board.setCell(currentRow, currentCol, 0);

        for (int candidateDigit = startDigit; candidateDigit <= 9; candidateDigit++) {
            if (board.isSafe(currentRow, currentCol, candidateDigit)) {
                // Place valid candidate digit
                board.setCell(currentRow, currentCol, candidateDigit);

                // Save next digit to test if this branch backtracks
                currentFrame.nextCandidateDigit = candidateDigit + 1;
                searchStack.push(currentFrame);

                // Find next empty cell to advance search
                int nextEmptyRow = -1;
                int nextEmptyCol = -1;
                if (board.findEmptyCell(nextEmptyRow, nextEmptyCol)) {
                    SudokuBacktrackFrame nextFrame;
                    nextFrame.row = nextEmptyRow;
                    nextFrame.col = nextEmptyCol;
                    nextFrame.nextCandidateDigit = 1;
                    searchStack.push(nextFrame);
                } else {
                    // All cells filled: Full valid solution found!
                    solutionCount++;
                    if (solutionCount == 1) {
                        copySudoku(board, savedSolution);
                    }

                    if (stopAtTwo && solutionCount >= 2) {
                        copySudoku(savedSolution, board);
                        return true;
                    }

                    // Backtrack to look for alternative solutions
                    SudokuBacktrackFrame backtrackFrame;
                    searchStack.pop(backtrackFrame);
                    board.setCell(backtrackFrame.row, backtrackFrame.col, 0);
                    if (backtrackFrame.nextCandidateDigit <= 9) {
                        searchStack.push(backtrackFrame);
                    }
                }
                break; // Break candidate loop to proceed to next empty cell
            }
        }
    }

    // Restore first found solution if any solution existed
    if (solutionCount >= 1) {
        copySudoku(savedSolution, board);
        return true;
    }

    return false;
}

// Solves N-Queens using strict iterative backtracking on our custom Stack
bool BacktrackSolver::solveNQueens(NQueensBoard& board, bool stopAtTwo) {
    resetCounters();

    int dimension = board.getDimension();
    if (dimension <= 0) {
        return false;
    }

    // Identify which rows contain pre-placed fixed queens
    bool* isRowFixed = new bool[dimension];
    int* fixedColInRow = new int[dimension];

    for (int currentRow = 0; currentRow < dimension; currentRow++) {
        isRowFixed[currentRow] = false;
        fixedColInRow[currentRow] = -1;
        for (int currentCol = 0; currentCol < dimension; currentCol++) {
            if (board.hasQueen(currentRow, currentCol)) {
                isRowFixed[currentRow] = true;
                fixedColInRow[currentRow] = currentCol;
                break;
            }
        }
    }

    // Validate that fixed queens do not already attack each other
    for (int currentRow = 0; currentRow < dimension; currentRow++) {
        if (isRowFixed[currentRow]) {
            int targetCol = fixedColInRow[currentRow];
            board.removeQueen(currentRow, targetCol);
            if (!board.isSafe(currentRow, targetCol)) {
                // Fixed queens conflict: puzzle is unsolvable
                board.placeQueen(currentRow, targetCol);
                delete[] isRowFixed;
                delete[] fixedColInRow;
                solutionCount = 0;
                return false;
            }
            board.placeQueen(currentRow, targetCol);
        }
    }

    NQueensBoard savedSolution(dimension);
    Stack<NQueensBacktrackFrame> searchStack;

    // Start with row 0
    int currentRowToProcess = 0;

    while (true) {
        stepCount++;

        // If we reached row == dimension, all queens are safely placed
        if (currentRowToProcess == dimension) {
            solutionCount++;
            if (solutionCount == 1) {
                copyNQueens(board, savedSolution);
            }

            if (stopAtTwo && solutionCount >= 2) {
                break;
            }

            // Backtrack to find further solutions:
            // Pop until we find a non-fixed queen row to advance its column
            bool foundRowToBacktrack = false;
            while (!searchStack.isEmpty()) {
                NQueensBacktrackFrame frame;
                searchStack.pop(frame);
                if (!frame.isFixed) {
                    board.removeQueen(frame.row, frame.nextCandidateCol - 1);
                    if (frame.nextCandidateCol < dimension) {
                        searchStack.push(frame);
                        currentRowToProcess = frame.row;
                        foundRowToBacktrack = true;
                        break;
                    }
                }
            }

            if (!foundRowToBacktrack) {
                break; // Whole search space exhausted
            }
            continue;
        }

        // Case A: This row has a fixed pre-placed queen
        if (isRowFixed[currentRowToProcess]) {
            int fixedCol = fixedColInRow[currentRowToProcess];
            // Check if this fixed queen is safe with previously placed queens
            board.removeQueen(currentRowToProcess, fixedCol);
            bool safe = board.isSafe(currentRowToProcess, fixedCol);
            board.placeQueen(currentRowToProcess, fixedCol);

            if (safe) {
                NQueensBacktrackFrame fixedFrame;
                fixedFrame.row = currentRowToProcess;
                fixedFrame.nextCandidateCol = dimension;
                fixedFrame.isFixed = true;
                searchStack.push(fixedFrame);
                currentRowToProcess++;
            } else {
                // Fixed queen is attacked by an earlier placed queen: backtrack!
                bool foundRowToBacktrack = false;
                while (!searchStack.isEmpty()) {
                    NQueensBacktrackFrame frame;
                    searchStack.pop(frame);
                    if (!frame.isFixed) {
                        board.removeQueen(frame.row, frame.nextCandidateCol - 1);
                        if (frame.nextCandidateCol < dimension) {
                            searchStack.push(frame);
                            currentRowToProcess = frame.row;
                            foundRowToBacktrack = true;
                            break;
                        }
                    }
                }
                if (!foundRowToBacktrack) {
                    break;
                }
            }
            continue;
        }

        // Case B: This row is unfixed. Determine candidate column to try
        int startCol = 0;
        if (!searchStack.isEmpty()) {
            NQueensBacktrackFrame topFrame;
            searchStack.peek(topFrame);
            if (topFrame.row == currentRowToProcess) {
                searchStack.pop(topFrame);
                startCol = topFrame.nextCandidateCol;
            }
        }

        bool placedInCurrentRow = false;
        for (int candidateCol = startCol; candidateCol < dimension; candidateCol++) {
            if (board.isSafe(currentRowToProcess, candidateCol)) {
                board.placeQueen(currentRowToProcess, candidateCol);

                NQueensBacktrackFrame frame;
                frame.row = currentRowToProcess;
                frame.nextCandidateCol = candidateCol + 1;
                frame.isFixed = false;
                searchStack.push(frame);

                placedInCurrentRow = true;
                currentRowToProcess++;
                break;
            }
        }

        // If no column could be safely placed in this row, backtrack!
        if (!placedInCurrentRow) {
            bool foundRowToBacktrack = false;
            while (!searchStack.isEmpty()) {
                NQueensBacktrackFrame frame;
                searchStack.pop(frame);
                if (!frame.isFixed) {
                    board.removeQueen(frame.row, frame.nextCandidateCol - 1);
                    if (frame.nextCandidateCol < dimension) {
                        searchStack.push(frame);
                        currentRowToProcess = frame.row;
                        foundRowToBacktrack = true;
                        break;
                    }
                }
            }
            if (!foundRowToBacktrack) {
                break; // Search space exhausted
            }
        }
    }

    // Clean up temporary dynamically allocated arrays
    delete[] isRowFixed;
    delete[] fixedColInRow;

    if (solutionCount >= 1) {
        copyNQueens(savedSolution, board);
        return true;
    }

    return false;
}

// Returns the step count from the most recent solve
long long BacktrackSolver::getStepCount() const {
    return stepCount;
}

// Returns the solution count (0, 1, or 2+)
int BacktrackSolver::getSolutionCount() const {
    return solutionCount;
}
