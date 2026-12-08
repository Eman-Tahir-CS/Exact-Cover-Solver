#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

// Converts an integer (1 to 9999) into a 4-digit zero-padded string (e.g. 5 -> "0005")
string makeFourDigitId(int number) {
    string idText = "0000";
    idText[3] = (char)('0' + (number % 10));
    idText[2] = (char)('0' + ((number / 10) % 10));
    idText[1] = (char)('0' + ((number / 100) % 10));
    idText[0] = (char)('0' + ((number / 1000) % 10));
    return idText;
}

// Shifts every non-zero digit (1..9) by 'shiftAmount' to create a new valid Sudoku puzzle
// Shifting digits keeps the exact same number of solutions as the original puzzle
string shiftSudokuDigits(const string& basePuzzle, int shiftAmount) {
    string newPuzzle = basePuzzle;
    for (int index = 0; index < 81; index++) {
        if (basePuzzle[index] >= '1' && basePuzzle[index] <= '9') {
            int oldDigit = basePuzzle[index] - '1';
            int newDigit = ((oldDigit + shiftAmount) % 9) + 1;
            newPuzzle[index] = (char)('0' + newDigit);
        }
    }
    return newPuzzle;
}

// Transposes a 9x9 Sudoku string (swaps rows and columns) to add more puzzle variety
string transposeSudoku(const string& basePuzzle) {
    string transposedPuzzle(81, '0');
    for (int currentRow = 0; currentRow < 9; currentRow++) {
        for (int currentCol = 0; currentCol < 9; currentCol++) {
            transposedPuzzle[currentCol * 9 + currentRow] = basePuzzle[currentRow * 9 + currentCol];
        }
    }
    return transposedPuzzle;
}

// Generates 600 Sudoku records: Easy, Medium, Hard, Multi-Solution, and Unsolvable
void generateSudokuPuzzles(ofstream& outputFile, int& sudokuCount) {
    // Verified seed puzzles with a unique solution
    string easySeed   = "530070000600195000098000060800060003400803001700020006060000280000419005000080079";
    string mediumSeed = "020608000580009700000040000370000500600000004008000013000020000009800036000306090";
    string hardSeed   = "100007090030020008009600500005300900010080002600004000300000010040000007007000300";

    // 1. 200 Easy Unique Sudoku puzzles (SUD0001 to SUD0200)
    for (int i = 1; i <= 200; i++) {
        sudokuCount++;
        string puzzleData = shiftSudokuDigits(easySeed, i % 9);
        if (i % 2 == 0) {
            puzzleData = transposeSudoku(puzzleData);
        }
        outputFile << "SUD" << makeFourDigitId(sudokuCount) << "|SUDOKU|EASY|" << puzzleData << "\n";
    }

    // 2. 100 Medium Unique Sudoku puzzles (SUD0201 to SUD0300)
    for (int i = 1; i <= 100; i++) {
        sudokuCount++;
        string puzzleData = shiftSudokuDigits(mediumSeed, i % 9);
        if (i % 2 == 0) {
            puzzleData = transposeSudoku(puzzleData);
        }
        outputFile << "SUD" << makeFourDigitId(sudokuCount) << "|SUDOKU|MEDIUM|" << puzzleData << "\n";
    }

    // 3. 100 Hard Unique Sudoku puzzles (SUD0301 to SUD0400)
    for (int i = 1; i <= 100; i++) {
        sudokuCount++;
        string puzzleData = shiftSudokuDigits(hardSeed, i % 9);
        if (i % 2 == 0) {
            puzzleData = transposeSudoku(puzzleData);
        }
        outputFile << "SUD" << makeFourDigitId(sudokuCount) << "|SUDOKU|HARD|" << puzzleData << "\n";
    }

    // 4. 100 Multi-Solution Sudoku puzzles (SUD0401 to SUD0500)
    // Very few clues guarantee more than one valid solution
    for (int i = 1; i <= 100; i++) {
        sudokuCount++;
        string multiPuzzle(81, '0');
        multiPuzzle[0] = (char)('1' + (i % 8));
        multiPuzzle[1] = (char)('1' + ((i + 1) % 8));
        outputFile << "SUD" << makeFourDigitId(sudokuCount) << "|SUDOKU|MULTI|" << multiPuzzle << "\n";
    }

    // 5. 100 Unsolvable Sudoku puzzles (SUD0501 to SUD0600)
    // Duplicate digit in row 0 makes the puzzle impossible to solve
    for (int i = 1; i <= 100; i++) {
        sudokuCount++;
        string unsolvablePuzzle = easySeed;
        char duplicateDigit = (char)('1' + (i % 9));
        unsolvablePuzzle[0] = duplicateDigit;
        unsolvablePuzzle[1] = duplicateDigit;
        outputFile << "SUD" << makeFourDigitId(sudokuCount) << "|SUDOKU|UNSOLVABLE|" << unsolvablePuzzle << "\n";
    }
}

// Generates 600 N-Queens records: Standard (N=4..12), Fixed Queens, and Unsolvable
void generateNQueensPuzzles(ofstream& outputFile, int& nQueensCount) {
    // 1. 150 Standard N-Queens puzzles with N from 4 to 12 (NQ0001 to NQ0150)
    for (int i = 1; i <= 150; i++) {
        nQueensCount++;
        int boardSize = 4 + (i % 9);
        outputFile << "NQ" << makeFourDigitId(nQueensCount) << "|NQUEENS|" << boardSize << "|NONE\n";
    }

    // 2. 300 N-Queens puzzles with one valid fixed queen in row 0 (NQ0151 to NQ0450)
    for (int i = 1; i <= 300; i++) {
        nQueensCount++;
        int boardSize = 6 + (i % 7);
        int fixedCol = i % boardSize;
        outputFile << "NQ" << makeFourDigitId(nQueensCount) << "|NQUEENS|" << boardSize << "|0:" << fixedCol << "\n";
    }

    // 3. 150 Unsolvable N-Queens puzzles (NQ0451 to NQ0600)
    // Includes impossible sizes (N=2, N=3) and conflicting fixed queens (0:0,1:1)
    for (int i = 1; i <= 150; i++) {
        nQueensCount++;
        if (i <= 50) {
            outputFile << "NQ" << makeFourDigitId(nQueensCount) << "|NQUEENS|2|NONE\n";
        } else if (i <= 100) {
            outputFile << "NQ" << makeFourDigitId(nQueensCount) << "|NQUEENS|3|NONE\n";
        } else {
            outputFile << "NQ" << makeFourDigitId(nQueensCount) << "|NQUEENS|8|0:0,1:1\n";
        }
    }
}

int main() {
    cout << "================================================" << endl;
    cout << "  CS 216L Dataset Generator (Group G08 - P26)   " << endl;
    cout << "================================================" << endl;

    // Creates puzzles.txt in the same folder (data/puzzles.txt)
    ofstream outputFile("puzzles.txt");
    if (!outputFile.is_open()) {
        cout << "Error: Could not open puzzles.txt for writing!" << endl;
        return 1;
    }

    int sudokuCount = 0;
    int nQueensCount = 0;

    generateSudokuPuzzles(outputFile, sudokuCount);
    generateNQueensPuzzles(outputFile, nQueensCount);

    outputFile.close();

    cout << "Successfully generated " << (sudokuCount + nQueensCount) << " records in puzzles.txt!" << endl;
    cout << "  - Sudoku records   : " << sudokuCount << endl;
    cout << "  - N-Queens records : " << nQueensCount << endl;
    cout << "================================================" << endl;

    return 0;
}
