#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>

#include "SudokuBoard.h"
#include "NQueensBoard.h"
#include "BacktrackSolver.h"
#include "DancingLinks.h"
#include "AlgorithmXSolver.h"
#include "ExactCoverModel.h"
#include "HashTable.h"
#include "PuzzleRecord.h"
#include "PuzzleManager.h"
#include "BenchmarkRunner.h"

using namespace std;

// Reads a line of input from console and strips any trailing '\r'
string readInputLine() {
    string line = "";
    getline(cin, line);
    if (line.length() > 0 && line[line.length() - 1] == '\r') {
        line = line.substr(0, line.length() - 1);
    }
    return line;
}

// Reads and validates an integer choice between minVal and maxVal
int getValidChoice(int minVal, int maxVal) {
    while (true) {
        cout << "Enter choice (" << minVal << " to " << maxVal << "): ";
        string input = readInputLine();

        if (input == "") {
            cout << "Invalid input! Please enter a number." << endl;
            continue;
        }

        bool allDigits = true;
        for (int i = 0; i < (int)input.length(); i++) {
            if (input[i] < '0' || input[i] > '9') {
                allDigits = false;
                break;
            }
        }

        if (!allDigits) {
            cout << "Invalid input! Numbers only." << endl;
            continue;
        }

        int num = atoi(input.c_str());
        if (num >= minVal && num <= maxVal) {
            return num;
        }
        cout << "Choice out of range! Try again." << endl;
    }
}

// Option 1: Load puzzles from a text file
void menuLoadFile(PuzzleManager& manager) {
    cout << "Enter file path [Press Enter for data/puzzles.txt]: ";
    string path = readInputLine();
    if (path == "") {
        path = "data/puzzles.txt";
    }

    if (manager.loadFromFile(path)) {
        cout << "Loaded successfully! Total puzzles in memory: " << manager.getCount() << endl;
    } else {
        cout << "Error: Could not open file " << path << endl;
    }
}

// Option 2: Save puzzles to a text file
void menuSaveFile(const PuzzleManager& manager) {
    cout << "Enter file path [Press Enter for data/puzzles.txt]: ";
    string path = readInputLine();
    if (path == "") {
        path = "data/puzzles.txt";
    }

    if (manager.saveToFile(path)) {
        cout << "Saved " << manager.getCount() << " puzzles to " << path << endl;
    } else {
        cout << "Error: Could not save to file " << path << endl;
    }
}

// Option 3: Search for a puzzle by ID in our Hash Table
void menuSearchPuzzle(const PuzzleManager& manager) {
    cout << "Enter Puzzle ID (e.g. SUD0001 or NQ0001): ";
    string id = readInputLine();

    PuzzleRecord* rec = manager.getPuzzle(id);
    if (rec == nullptr) {
        cout << "Puzzle ID not found!" << endl;
        return;
    }

    cout << "\nFound Puzzle:" << endl;
    cout << "  ID     : " << rec->id << endl;
    cout << "  Type   : " << rec->type << endl;
    cout << "  Detail : " << rec->difficultyOrN << endl;
    cout << "  Data   : " << rec->puzzleData << endl;
}

// Option 4: Solve a 9x9 Sudoku puzzle with both solvers and compare
void menuSolveSudoku(const PuzzleManager& manager) {
    cout << "\n1. Pick Sudoku by ID from dataset" << endl;
    cout << "2. Type 81-character Sudoku string manually" << endl;
    int mode = getValidChoice(1, 2);

    string puzzleStr = "";
    if (mode == 1) {
        cout << "Enter Sudoku ID (e.g. SUD0001): ";
        string id = readInputLine();
        PuzzleRecord* rec = manager.getPuzzle(id);
        if (rec == nullptr || rec->type != "SUDOKU") {
            cout << "Error: Valid Sudoku ID not found!" << endl;
            return;
        }
        puzzleStr = rec->puzzleData;
    } else {
        cout << "Enter 81-character string (use 0 or . for empty cells):" << endl;
        puzzleStr = readInputLine();
    }

    SudokuBoard btBoard;
    SudokuBoard dlxBoard;
    if (!btBoard.loadPuzzle(puzzleStr) || !dlxBoard.loadPuzzle(puzzleStr)) {
        cout << "Error: Invalid or unsolvable initial Sudoku board!" << endl;
        return;
    }

    cout << "\nInitial Sudoku Board:" << endl;
    btBoard.display();

    // Solve with Backtracking
    BacktrackSolver btSolver;
    clock_t t1 = clock();
    bool btSolved = btSolver.solveSudoku(btBoard, true);
    clock_t t2 = clock();
    int btMs = (int)((t2 - t1) * 1000 / CLOCKS_PER_SEC);

    // Solve with DLX
    long long dlxSteps = 0;
    int dlxSolutions = 0;
    clock_t t3 = clock();
    bool dlxSolved = solveSudokuDLX(dlxBoard, dlxSteps, dlxSolutions, true);
    clock_t t4 = clock();
    int dlxMs = (int)((t4 - t3) * 1000 / CLOCKS_PER_SEC);

    if (!btSolved && !dlxSolved) {
        cout << "\nResult: UNSOLVABLE PUZZLE (0 solutions)!" << endl;
        return;
    }

    if (btSolver.getSolutionCount() == 1) {
        cout << "\nResult: UNIQUE SOLUTION FOUND!" << endl;
    } else {
        cout << "\nResult: MULTIPLE SOLUTIONS FOUND (stopped counting at 2)!" << endl;
    }

    cout << "\nSolved Sudoku Board:" << endl;
    dlxBoard.display();

    cout << "Backtracking : " << btSolver.getStepCount() << " steps (" << btMs << " ms)" << endl;
    cout << "Dancing Links: " << dlxSteps << " steps (" << dlxMs << " ms)" << endl;
}

// Option 5: Solve an N-Queens puzzle with both solvers and compare
void menuSolveNQueens(const PuzzleManager& manager) {
    cout << "\n1. Pick N-Queens by ID from dataset" << endl;
    cout << "2. Enter board size N and fixed queens manually" << endl;
    int mode = getValidChoice(1, 2);

    int n = 8;
    string fixedSpec = "NONE";

    if (mode == 1) {
        cout << "Enter N-Queens ID (e.g. NQ0001): ";
        string id = readInputLine();
        PuzzleRecord* rec = manager.getPuzzle(id);
        if (rec == nullptr || rec->type != "NQUEENS") {
            cout << "Error: Valid N-Queens ID not found!" << endl;
            return;
        }
        n = atoi(rec->difficultyOrN.c_str());
        fixedSpec = rec->puzzleData;
    } else {
        cout << "Enter board size N (1 to 15): " << endl;
        n = getValidChoice(1, 15);
        cout << "Enter fixed queens (type NONE or row:col like 0:1): ";
        fixedSpec = readInputLine();
        if (fixedSpec == "") fixedSpec = "NONE";
    }

    NQueensBoard btBoard(n);
    NQueensBoard dlxBoard(n);
    if (!btBoard.loadFixedQueens(fixedSpec) || !dlxBoard.loadFixedQueens(fixedSpec)) {
        cout << "\nResult: Invalid or attacking fixed queens! UNSOLVABLE (0 solutions)." << endl;
        return;
    }

    // Solve with Backtracking
    BacktrackSolver btSolver;
    clock_t t1 = clock();
    bool btSolved = btSolver.solveNQueens(btBoard, true);
    clock_t t2 = clock();
    int btMs = (int)((t2 - t1) * 1000 / CLOCKS_PER_SEC);

    // Solve with DLX
    long long dlxSteps = 0;
    int dlxSolutions = 0;
    clock_t t3 = clock();
    bool dlxSolved = solveNQueensDLX(dlxBoard, dlxSteps, dlxSolutions, true);
    clock_t t4 = clock();
    int dlxMs = (int)((t4 - t3) * 1000 / CLOCKS_PER_SEC);

    if (!btSolved && !dlxSolved) {
        cout << "\nResult: UNSOLVABLE PUZZLE (0 solutions)!" << endl;
        return;
    }

    if (btSolver.getSolutionCount() == 1) {
        cout << "\nResult: UNIQUE SOLUTION FOUND!" << endl;
    } else {
        cout << "\nResult: MULTIPLE SOLUTIONS FOUND (stopped counting at 2)!" << endl;
    }

    cout << "\nSolved " << n << "-Queens Board:" << endl;
    dlxBoard.display();

    cout << "Backtracking : " << btSolver.getStepCount() << " steps (" << btMs << " ms)" << endl;
    cout << "Dancing Links: " << dlxSteps << " steps (" << dlxMs << " ms)" << endl;
}

// Option 7: Add a new custom puzzle record
void menuAddPuzzle(PuzzleManager& manager) {
    cout << "Enter new Puzzle ID (e.g. SUD9000): ";
    string id = readInputLine();
    if (manager.hasPuzzle(id)) {
        cout << "Error: That ID already exists!" << endl;
        return;
    }

    cout << "Select Type (1 = SUDOKU, 2 = NQUEENS): " << endl;
    int t = getValidChoice(1, 2);
    string type = (t == 1) ? "SUDOKU" : "NQUEENS";

    cout << "Enter Difficulty (EASY/HARD) or N (e.g. 8): ";
    string diff = readInputLine();

    cout << "Enter Puzzle Data (81 chars for Sudoku, or NONE for N-Queens): ";
    string data = readInputLine();

    if (manager.addPuzzle(id, type, diff, data)) {
        cout << "Puzzle added successfully!" << endl;
    } else {
        cout << "Error: Could not add puzzle." << endl;
    }
}

int main() {
    cout << "==================================================================" << endl;
    cout << " CS 216L Data Structures Lab - Exact Cover Puzzle Solver (P26)   " << endl;
    cout << " Sudoku & N-Queens: Iterative Backtracking vs. Dancing Links     " << endl;
    cout << "==================================================================" << endl;

    PuzzleManager manager;
    if (manager.loadFromFile("data/puzzles.txt")) {
        cout << "Loaded " << manager.getCount() << " puzzles from data/puzzles.txt" << endl;
    }

    while (true) {
        cout << "\n--- MAIN MENU ---" << endl;
        cout << "1. Load Puzzles from File" << endl;
        cout << "2. Save Puzzles to File" << endl;
        cout << "3. Search Puzzle by ID (Hash Table)" << endl;
        cout << "4. Solve a Sudoku Puzzle" << endl;
        cout << "5. Solve an N-Queens Puzzle" << endl;
        cout << "6. Run Benchmark on 55 Puzzles (Comparison Table)" << endl;
        cout << "7. Add a Custom Puzzle" << endl;
        cout << "8. Exit" << endl;

        int choice = getValidChoice(1, 8);

        if (choice == 1) {
            menuLoadFile(manager);
        } else if (choice == 2) {
            menuSaveFile(manager);
        } else if (choice == 3) {
            menuSearchPuzzle(manager);
        } else if (choice == 4) {
            menuSolveSudoku(manager);
        } else if (choice == 5) {
            menuSolveNQueens(manager);
        } else if (choice == 6) {
            BenchmarkRunner runner;
            runner.runBenchmark(manager, 55);
            runner.printComparisonTable();
        } else if (choice == 7) {
            menuAddPuzzle(manager);
        } else if (choice == 8) {
            cout << "Goodbye!" << endl;
            break;
        }
    }

    return 0;
}
