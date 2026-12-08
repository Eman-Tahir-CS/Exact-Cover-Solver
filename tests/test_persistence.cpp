#include <iostream>
#include <string>
#include <cstdlib>
#include "HashTable.h"
#include "PuzzleManager.h"
#include "PuzzleRecord.h"

// Test assertion helper
void assertCondition(bool condition, const std::string& testName) {
    if (condition) {
        std::cout << "[PASS] " << testName << std::endl;
    } else {
        std::cout << "[FAIL] " << testName << std::endl;
        std::exit(1);
    }
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   RUNNING TEST: HashTable & Manager   " << std::endl;
    std::cout << "========================================" << std::endl;

    // ----------------------------------------------------
    // Section 1: HashTable Verification
    // ----------------------------------------------------
    std::cout << "\n--- Testing HashTable ---" << std::endl;

    // Start with small table of 4 buckets to test rehashing quickly
    HashTable table(4, 0.75f);
    assertCondition(table.size() == 0, "Initial hash table size is 0");
    assertCondition(table.getBucketCount() == 4, "Initial bucket count is 4");

    // Dummy records for testing HashTable directly
    PuzzleRecord rec1 = {"SUD0001", "SUDOKU", "EASY", "data1"};
    PuzzleRecord rec2 = {"SUD0002", "SUDOKU", "MEDIUM", "data2"};
    PuzzleRecord rec3 = {"SUD0003", "SUDOKU", "HARD", "data3"};
    PuzzleRecord rec4 = {"NQ0001", "NQUEENS", "8", "NONE"};

    assertCondition(table.insert("SUD0001", &rec1), "Insert SUD0001 succeeds");
    assertCondition(table.insert("SUD0002", &rec2), "Insert SUD0002 succeeds");
    assertCondition(table.size() == 2, "Table size is 2");

    // Test rejection of duplicate key
    assertCondition(!table.insert("SUD0001", &rec1), "Rejects duplicate key SUD0001");
    assertCondition(table.size() == 2, "Size unchanged after duplicate rejection");

    // Inserting 3rd item: (2+1)/4 = 0.75 <= 0.75.
    // Inserting 4th item: (3+1)/4 = 1.0 > 0.75 -> triggers rehash!
    table.insert("SUD0003", &rec3);
    table.insert("NQ0001", &rec4);
    assertCondition(table.getBucketCount() > 4, "Table rehashed and expanded bucket count beyond 4");
    assertCondition(table.size() == 4, "Table size is 4 after rehash");

    // Verify all keys remain accessible after rehash
    PuzzleRecord* found1 = table.find("SUD0001");
    PuzzleRecord* found4 = table.find("NQ0001");
    assertCondition(found1 != nullptr && found1->difficultyOrN == "EASY", "SUD0001 found after rehash");
    assertCondition(found4 != nullptr && found4->difficultyOrN == "8", "NQ0001 found after rehash");

    // Non-existent key lookup
    assertCondition(table.find("NON_EXISTENT") == nullptr, "Looking up non-existent key returns nullptr");

    // Remove key
    assertCondition(table.remove("SUD0002"), "Remove SUD0002 succeeds");
    assertCondition(table.find("SUD0002") == nullptr, "SUD0002 is no longer in table");
    assertCondition(table.size() == 3, "Size decremented to 3");
    assertCondition(!table.remove("SUD0002"), "Removing already removed key returns false");

    // ----------------------------------------------------
    // Section 2: PuzzleManager & File Persistence
    // ----------------------------------------------------
    std::cout << "\n--- Testing PuzzleManager & File Save/Load ---" << std::endl;

    PuzzleManager manager;

    // Add sample records
    std::string sampleSudokuData = "530070000600195000098000060800060003400803001700020006060000280000419005000080079";
    bool add1 = manager.addPuzzle("SUD0001", "SUDOKU", "EASY", sampleSudokuData);
    bool add2 = manager.addPuzzle("SUD0002", "SUDOKU", "HARD", std::string(81, '0'));
    bool add3 = manager.addPuzzle("NQ0001", "NQUEENS", "8", "NONE");
    bool add4 = manager.addPuzzle("NQ0002", "NQUEENS", "8", "0:3,1:5");

    assertCondition(add1 && add2 && add3 && add4, "Successfully added 4 diverse puzzles to manager");
    assertCondition(manager.getCount() == 4, "Manager count is 4");
    assertCondition(!manager.addPuzzle("SUD0001", "SUDOKU", "EASY", "duplicate"), "Manager rejects duplicate ID");

    // Save records to test file
    std::string testFilePath = "data/test_persistence.txt";
    bool saveSuccess = manager.saveToFile(testFilePath);
    assertCondition(saveSuccess, "Saved records to data/test_persistence.txt");

    // Clear manager and verify empty
    manager.clear();
    assertCondition(manager.getCount() == 0, "Manager count is 0 after clear()");
    assertCondition(manager.getPuzzle("SUD0001") == nullptr, "SUD0001 cannot be found in cleared manager");

    // Load back from file
    bool loadSuccess = manager.loadFromFile(testFilePath);
    assertCondition(loadSuccess, "Loaded records back from data/test_persistence.txt");
    assertCondition(manager.getCount() == 4, "Manager restored all 4 records from file");

    // Verify restored records
    PuzzleRecord* restoredSudoku = manager.getPuzzle("SUD0001");
    PuzzleRecord* restoredQueens = manager.getPuzzle("NQ0002");
    assertCondition(restoredSudoku != nullptr && restoredSudoku->puzzleData == sampleSudokuData, 
                    "Restored Sudoku data matches original payload exactly");
    assertCondition(restoredQueens != nullptr && restoredQueens->puzzleData == "0:3,1:5", 
                    "Restored N-Queens fixed queens match original payload");

    std::cout << "\n========================================" << std::endl;
    std::cout << " ALL HASH TABLE & MANAGER TESTS PASSED! " << std::endl;
    std::cout << "========================================" << std::endl;

    return 0;
}
