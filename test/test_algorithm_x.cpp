#include <iostream>
#include <string>
#include <cstdlib>
#include "DancingLinks.h"
#include "AlgorithmXSolver.h"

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
    std::cout << "   RUNNING TEST: AlgorithmXSolver       " << std::endl;
    std::cout << "========================================" << std::endl;

    AlgorithmXSolver solver;

    // ----------------------------------------------------
    // Test 1: Unique Exact Cover Problem
    // Columns: C1, C2, C3, C4
    // Row 0: {C1, C2}
    // Row 1: {C3, C4}
    // Row 2: {C2, C3}
    // Unique Solution: {Row 0, Row 1}
    // ----------------------------------------------------
    std::cout << "\n--- Testing Unique Exact Cover ---" << std::endl;
    DancingLinks dlxUnique;
    ColumnNode* uC1 = dlxUnique.addColumn("C1", true);
    ColumnNode* uC2 = dlxUnique.addColumn("C2", true);
    ColumnNode* uC3 = dlxUnique.addColumn("C3", true);
    ColumnNode* uC4 = dlxUnique.addColumn("C4", true);

    ColumnNode* uR0[2] = {uC1, uC2};
    ColumnNode* uR1[2] = {uC3, uC4};
    ColumnNode* uR2[2] = {uC2, uC3};

    dlxUnique.addRow(0, uR0, 2);
    dlxUnique.addRow(1, uR1, 2);
    dlxUnique.addRow(2, uR2, 2);

    bool solvedUnique = solver.solve(dlxUnique, true);
    assertCondition(solvedUnique, "Unique exact cover solved successfully");
    assertCondition(solver.getSolutionCount() == 1, "Detected exactly 1 unique solution");
    assertCondition(solver.getSolutionRowCount() == 2, "Solution contains exactly 2 rows");
    assertCondition(solver.getStepCount() > 0, "Step counter tracked search iterations");

    // Check that rows in solution are Row 0 and Row 1
    int rowA = solver.getSolutionRowId(0);
    int rowB = solver.getSolutionRowId(1);
    bool rowsMatch = (rowA == 0 && rowB == 1) || (rowA == 1 && rowB == 0);
    assertCondition(rowsMatch, "Solution row IDs match {Row 0, Row 1}");

    // ----------------------------------------------------
    // Test 2: Multi-Solution Exact Cover Problem
    // Columns: C1, C2
    // Row 0: {C1}
    // Row 1: {C2}
    // Row 2: {C1, C2}
    // Solution 1: {Row 0, Row 1}
    // Solution 2: {Row 2}
    // ----------------------------------------------------
    std::cout << "\n--- Testing Multi-Solution Exact Cover ---" << std::endl;
    DancingLinks dlxMulti;
    ColumnNode* mC1 = dlxMulti.addColumn("C1", true);
    ColumnNode* mC2 = dlxMulti.addColumn("C2", true);

    ColumnNode* mR0[1] = {mC1};
    ColumnNode* mR1[1] = {mC2};
    ColumnNode* mR2[2] = {mC1, mC2};

    dlxMulti.addRow(0, mR0, 1);
    dlxMulti.addRow(1, mR1, 1);
    dlxMulti.addRow(2, mR2, 2);

    bool solvedMulti = solver.solve(dlxMulti, true);
    assertCondition(solvedMulti, "Multi-solution exact cover solved successfully");
    assertCondition(solver.getSolutionCount() >= 2, "Detected multiple solutions (stopped at 2)");

    // ----------------------------------------------------
    // Test 3: Unsolvable Exact Cover Problem
    // Columns: C1, C2, C3
    // Row 0: {C1, C2}
    // Row 1: {C1, C3}
    // C2 and C3 can never both be covered without C1 being covered twice
    // ----------------------------------------------------
    std::cout << "\n--- Testing Unsolvable Exact Cover ---" << std::endl;
    DancingLinks dlxUnsolvable;
    ColumnNode* noC1 = dlxUnsolvable.addColumn("C1", true);
    ColumnNode* noC2 = dlxUnsolvable.addColumn("C2", true);
    ColumnNode* noC3 = dlxUnsolvable.addColumn("C3", true);

    ColumnNode* noR0[2] = {noC1, noC2};
    ColumnNode* noR1[2] = {noC1, noC3};

    dlxUnsolvable.addRow(0, noR0, 2);
    dlxUnsolvable.addRow(1, noR1, 2);

    bool solvedUnsolvable = solver.solve(dlxUnsolvable, true);
    assertCondition(!solvedUnsolvable, "Identified unsolvable exact cover matrix");
    assertCondition(solver.getSolutionCount() == 0, "Solution count is 0 for unsolvable matrix");

    std::cout << "\n========================================" << std::endl;
    std::cout << " ALL ALGORITHM X SOLVER TESTS PASSED!   " << std::endl;
    std::cout << "========================================" << std::endl;

    return 0;
}
