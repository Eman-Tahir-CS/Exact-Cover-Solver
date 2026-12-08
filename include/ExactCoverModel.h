#ifndef EXACT_COVER_MODEL_H
#define EXACT_COVER_MODEL_H

#include <iostream>
#include <string>
#include "DancingLinks.h"
#include "AlgorithmXSolver.h"
#include "SudokuBoard.h"
#include "NQueensBoard.h"

using namespace std;

// Builds the 324-column exact cover matrix for Sudoku
void buildSudokuExactCover(const SudokuBoard& board, DancingLinks& dlx);

// Fills the SudokuBoard from Algorithm X solution row IDs
void decodeSudokuSolution(const AlgorithmXSolver& solver, SudokuBoard& board);

// Solves Sudoku using Dancing Links and Algorithm X
bool solveSudokuDLX(SudokuBoard& board, long long& outSteps, int& outSolutions, bool stopAtTwo = true);

// Builds the exact cover matrix for N-Queens (2N primary, 2(2N-1) secondary columns)
void buildNQueensExactCover(const NQueensBoard& board, DancingLinks& dlx);

// Fills the NQueensBoard from Algorithm X solution row IDs
void decodeNQueensSolution(const AlgorithmXSolver& solver, NQueensBoard& board);

// Solves N-Queens using Dancing Links and Algorithm X
bool solveNQueensDLX(NQueensBoard& board, long long& outSteps, int& outSolutions, bool stopAtTwo = true);

#endif
