#ifndef ALGORITHM_X_SOLVER_H
#define ALGORITHM_X_SOLVER_H

#include <iostream>
#include "Stack.h"
#include "DancingLinks.h"

using namespace std;

// Frame stored on our Stack for each decision level in Algorithm X
struct DLXFrame {
    ColumnNode* col; // The column chosen at this step
    DLXNode* row;    // The row currently being tried in that column
};

// Iterative Algorithm X solver using Dancing Links and our custom Stack
class AlgorithmXSolver {
private:
    long long stepCount;
    int solutionCount;
    int* solutionRows;     // Stores row IDs of the first found solution
    int solutionRowCount;

    bool backtrack(Stack<DLXFrame>& stack, DancingLinks& dlx);
    void saveSolution(const Stack<DLXFrame>& stack);

    // Disable copying
    AlgorithmXSolver(const AlgorithmXSolver& other);
    AlgorithmXSolver& operator=(const AlgorithmXSolver& other);

public:
    AlgorithmXSolver();
    ~AlgorithmXSolver();

    bool solve(DancingLinks& dlx, bool stopAtTwo = true);

    long long getStepCount() const;
    int getSolutionCount() const;
    int getSolutionRowCount() const;
    int getSolutionRowId(int index) const;
    void resetCounters();
};

#endif
