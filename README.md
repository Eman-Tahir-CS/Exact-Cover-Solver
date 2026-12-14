# Exact-Cover-Solver
AIR UNIVERSITY, ISLAMABAD
Department of Computer Science

CS 216L – DATA STRUCTURES LAB
FINAL SEMESTER PROJECT – FALL 2026

PROJECT P26: EXACT COVER PUZZLE SOLVER
Sudoku and N-Queens using Iterative Backtracking and Dancing Links (Algorithm X)

==================================================
1. GROUP INFORMATION
==================================================

Group Number: G08
Project Number: P26
Project Title: Exact Cover Puzzle Solver

Team Members:

1. Eman Tahir – 2501251 (Group Leader)
   Responsibilities:
   - Stack implementation
   - Iterative Backtracking Solver
   - Sudoku and N-Queens Boards
   - Main Menu and Integration
   - Related testing

2. Faraz Ayaz Khan – 2501320 (Member 1)
   Responsibilities:
   - Hash Table
   - Puzzle Manager
   - File Persistence
   - Benchmark Runner
   - Related testing

3. Syed Saim Abbas – 2501263 (Member 2)
   Responsibilities:
   - Dancing Links (DLX)
   - Exact Cover Model
   - Algorithm X Solver
   - Related testing



==================================================
2. PROJECT OVERVIEW
==================================================

The Exact Cover Puzzle Solver is a C++17 console-based application that solves two constraint-based problems:

1. 9x9 Sudoku
2. N-Queens Problem

The project implements two solving approaches:

- Iterative Backtracking using a custom Stack.
- Knuth's Algorithm X using Dancing Links (DLX).

The application also includes custom data structures, puzzle storage, file persistence, dataset generation, input validation, and performance benchmarking.

==================================================
3. PROJECT FOLDER STRUCTURE
==================================================

DSA_FINAL_PROJ/
|
|-- include/
|   |-- AlgorithmXSolver.h
|   |-- BacktrackSolver.h
|   |-- BenchmarkRunner.h
|   |-- DancingLinks.h
|   |-- ExactCoverModel.h
|   |-- HashTable.h
|   |-- NQueensBoard.h
|   |-- PuzzleManager.h
|   |-- PuzzleRecord.h
|   |-- Stack.h
|   |-- SudokuBoard.h
|
|-- src/
|   |-- AlgorithmXSolver.cpp
|   |-- BacktrackSolver.cpp
|   |-- BenchmarkRunner.cpp
|   |-- DancingLinks.cpp
|   |-- ExactCoverModel.cpp
|   |-- HashTable.cpp
|   |-- main.cpp
|   |-- NQueensBoard.cpp
|   |-- PuzzleManager.cpp
|   |-- SudokuBoard.cpp
|   |
|   |-- generator/
|       |-- generator.cpp
|
|-- data/
|   |-- puzzles.txt
|   |-- my_backup.txt
|
|-- docs/
|   |-- Report.pdf
|   |-- screenshots/
|
|-- tests/
|   |-- test_algorithm_x.cpp
|   |-- test_all.cpp
|   |-- test_backtrack.cpp
|   |-- test_benchmark.cpp
|   |-- test_boards.cpp
|   |-- test_dancing_links.cpp
|   |-- test_dataset.cpp
|   |-- test_exact_cover_models.cpp
|   |-- test_persistence.cpp
|   |-- test_stack.cpp
|
|-- .gitignore
|-- README.txt

==================================================
4. TECHNICAL REQUIREMENTS
==================================================

Programming Language: C++
Language Standard: C++17
Compiler: g++ (GNU Compiler Collection)

Main Data Structures:

1. Dynamic 2D Arrays
2. Custom Generic Stack
3. Circular Doubly Linked Lists (Dancing Links)
4. Hash Table using Separate Chaining

Technical Features:

- No STL containers or algorithms.
- No recursion in the solving algorithms.
- Dynamic memory allocation and deallocation.
- Destructors for memory management.
- File-based data persistence.
- Input validation.
- Menu-driven console interface.
- Detection of unsolvable and multiple-solution puzzles.
- Counting solver steps.
- Performance comparison of Backtracking and Algorithm X.

==================================================
5. COMPILATION INSTRUCTIONS
==================================================

Open a terminal in the main project directory:

DSA_FINAL_PROJ

Compile the main application using:

g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o solver

==================================================
6. HOW TO RUN
==================================================

After successful compilation, run:

Linux / Ubuntu / WSL:

./solver

Windows PowerShell:

.\solver.exe

The application displays a menu through which users can:

1. Load puzzles from a file.
2. Save puzzles to a file.
3. Search for a puzzle by ID.
4. Solve Sudoku.
5. Solve N-Queens.
6. Run performance benchmarks.
7. Add a puzzle manually.
8. Display statistics.
9. Exit the application.

==================================================
7. DATASET INFORMATION
==================================================

The project includes a generated dataset containing 1,200 puzzle records:

- 600 Sudoku puzzles.
- 600 N-Queens puzzles.

The dataset is stored in:

data/puzzles.txt

The generator program is located in:

src/generator/generator.cpp

The dataset uses a pipe-separated record format:

PUZZLE_ID|TYPE|DIFFICULTY_OR_N|PUZZLE_DATA

==================================================
8. TESTING
==================================================

The tests/ directory contains individual module tests and a comprehensive test suite.

The test programs cover:

- Stack operations.
- Sudoku and N-Queens board validation.
- Iterative Backtracking.
- Hash Table operations.
- File persistence.
- Dancing Links operations.
- Algorithm X.
- Exact Cover models.
- Dataset handling.
- Performance benchmarking.

To compile the comprehensive test suite:

g++ -std=c++17 -Wall -Wextra -Iinclude src/HashTable.cpp src/PuzzleManager.cpp src/SudokuBoard.cpp src/NQueensBoard.cpp src/BacktrackSolver.cpp src/DancingLinks.cpp src/AlgorithmXSolver.cpp src/ExactCoverModel.cpp src/BenchmarkRunner.cpp tests/test_all.cpp -o test_all

To run it:

Linux / Ubuntu / WSL:

./test_all

Windows PowerShell:

.\test_all.exe

==================================================
9. GITHUB REPOSITORY
==================================================

GitHub Repository:
https://github.com/Eman-Tahir-CS/Exact-Cover-Solver

==================================================
10. PROJECT DEMONSTRATION VIDEO
==================================================

         Video Links of all members:

Eman Tahir: https://drive.google.com/file/d/1JAFDs9_2rKBmSK_190mXlv5Rsvqx-dAI/view?usp=sharing

Faraz Ayaz Khan: https://drive.google.com/file/d/1q2QwEPgQXQ5BeSGXwu2pfDF3b5nFd5g_/view?usp=sharing

Syed Saim Abbas: https://drive.google.com/file/d/1u67WTjNpqy5LZjCpxmMbZYM3SeiuEj3T/view?usp=sharing


==================================================
11. SUBMISSION INFORMATION
==================================================

Course: CS 216L – Data Structures Lab
Semester: Fall 2026
Instructor: Mr. Shakir Hussain
Group: G08
Project: P26 – Exact Cover Puzzle Solver

Submitted to:
Department of Computer Science
Air University, Islamabad

==================================================
END OF README
==================================================
