#include "ExactCoverModel.h"

// Builds the 324-column exact cover matrix for a 9x9 Sudoku puzzle
void buildSudokuExactCover(const SudokuBoard& board, DancingLinks& dlx) {
    ColumnNode* cols[324];

    // Create all 324 primary columns (81 cell + 81 row + 81 col + 81 box constraints)
    for (int i = 0; i < 324; i++) {
        cols[i] = dlx.addColumn("C", true);
    }

    // Add candidate placement rows for every cell (r, c)
    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            int val = board.getCell(r, c);

            // If cell is empty, try digits 0..8 (1..9). If given, only add that 1 digit.
            int startD = 0;
            int endD = 8;
            if (val != 0) {
                startD = val - 1;
                endD = val - 1;
            }

            for (int d = startD; d <= endD; d++) {
                int box = (r / 3) * 3 + (c / 3);

                ColumnNode* rowCols[4];
                rowCols[0] = cols[r * 9 + c];             // Cell (r, c) filled
                rowCols[1] = cols[81 + r * 9 + d];        // Row r has digit d
                rowCols[2] = cols[162 + c * 9 + d];       // Col c has digit d
                rowCols[3] = cols[243 + box * 9 + d];     // Box has digit d

                int rowId = r * 81 + c * 9 + d;
                dlx.addRow(rowId, rowCols, 4);
            }
        }
    }
}

// Decodes the chosen row IDs back into (row, col, digit) on the SudokuBoard
void decodeSudokuSolution(const AlgorithmXSolver& solver, SudokuBoard& board) {
    int count = solver.getSolutionRowCount();
    for (int i = 0; i < count; i++) {
        int id = solver.getSolutionRowId(i);
        int digit = (id % 9) + 1;
        int col = (id / 9) % 9;
        int row = id / 81;
        board.setCell(row, col, digit);
    }
}

// Solves 9x9 Sudoku using Dancing Links and Algorithm X
bool solveSudokuDLX(SudokuBoard& board, long long& outSteps, int& outSolutions, bool stopAtTwo) {
    outSteps = 0;
    outSolutions = 0;

    if (!board.isValid()) {
        return false;
    }

    DancingLinks dlx;
    buildSudokuExactCover(board, dlx);

    AlgorithmXSolver solver;
    bool solved = solver.solve(dlx, stopAtTwo);

    outSteps = solver.getStepCount();
    outSolutions = solver.getSolutionCount();

    if (solved) {
        decodeSudokuSolution(solver, board);
    }
    return solved;
}

// Builds the exact cover matrix for N-Queens (2N primary, 2(2N-1) secondary columns)
void buildNQueensExactCover(const NQueensBoard& board, DancingLinks& dlx) {
    int n = board.getDimension();
    int diagCount = 2 * n - 1;

    ColumnNode** rowCols = new ColumnNode*[n];
    ColumnNode** colCols = new ColumnNode*[n];
    ColumnNode** diagCols = new ColumnNode*[diagCount];
    ColumnNode** antiCols = new ColumnNode*[diagCount];

    // Primary columns: every row and every column must have exactly 1 queen
    for (int i = 0; i < n; i++) {
        rowCols[i] = dlx.addColumn("R", true);
        colCols[i] = dlx.addColumn("C", true);
    }

    // Secondary columns: diagonals can have at most 1 queen
    for (int i = 0; i < diagCount; i++) {
        diagCols[i] = dlx.addColumn("D", false);
        antiCols[i] = dlx.addColumn("A", false);
    }

    // Add candidate queen placements (r, c)
    for (int r = 0; r < n; r++) {
        // Check if this row has a fixed queen
        int fixedCol = -1;
        for (int c = 0; c < n; c++) {
            if (board.hasQueen(r, c)) {
                fixedCol = c;
                break;
            }
        }

        for (int c = 0; c < n; c++) {
            if (fixedCol != -1 && c != fixedCol) {
                continue;
            }

            ColumnNode* rowNodes[4];
            rowNodes[0] = rowCols[r];
            rowNodes[1] = colCols[c];
            rowNodes[2] = diagCols[r + c];
            rowNodes[3] = antiCols[r - c + n - 1];

            int rowId = r * n + c;
            dlx.addRow(rowId, rowNodes, 4);
        }
    }

    delete[] rowCols;
    delete[] colCols;
    delete[] diagCols;
    delete[] antiCols;
}

// Decodes the chosen row IDs back into queen coordinates (row, col)
void decodeNQueensSolution(const AlgorithmXSolver& solver, NQueensBoard& board) {
    board.clear();
    int n = board.getDimension();
    int count = solver.getSolutionRowCount();

    for (int i = 0; i < count; i++) {
        int id = solver.getSolutionRowId(i);
        int row = id / n;
        int col = id % n;
        board.placeQueen(row, col);
    }
}

// Solves N-Queens using Dancing Links and Algorithm X
bool solveNQueensDLX(NQueensBoard& board, long long& outSteps, int& outSolutions, bool stopAtTwo) {
    outSteps = 0;
    outSolutions = 0;

    int n = board.getDimension();
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (board.hasQueen(r, c) && !board.isSafe(r, c)) {
                return false;
            }
        }
    }

    DancingLinks dlx;
    buildNQueensExactCover(board, dlx);

    AlgorithmXSolver solver;
    bool solved = solver.solve(dlx, stopAtTwo);

    outSteps = solver.getStepCount();
    outSolutions = solver.getSolutionCount();

    if (solved) {
        decodeNQueensSolution(solver, board);
    }
    return solved;
}
