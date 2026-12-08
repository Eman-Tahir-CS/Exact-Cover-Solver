#include "AlgorithmXSolver.h"

// Constructor: allocates simple array to hold up to 500 solution row IDs
AlgorithmXSolver::AlgorithmXSolver() {
    stepCount = 0;
    solutionCount = 0;
    solutionRowCount = 0;
    solutionRows = new int[500];
}

// Destructor: frees the solution rows array
AlgorithmXSolver::~AlgorithmXSolver() {
    delete[] solutionRows;
    solutionRows = nullptr;
}

// Resets counters before starting a new search
void AlgorithmXSolver::resetCounters() {
    stepCount = 0;
    solutionCount = 0;
    solutionRowCount = 0;
}

// Saves the row IDs currently on the stack as the first solution
void AlgorithmXSolver::saveSolution(const Stack<DLXFrame>& stack) {
    solutionRowCount = stack.size();
    for (int i = 0; i < solutionRowCount; i++) {
        solutionRows[i] = stack.get(i).row->rowId;
    }
}

// Backtracks the search stack: uncovers the current row and moves to the next row down
bool AlgorithmXSolver::backtrack(Stack<DLXFrame>& stack, DancingLinks& dlx) {
    while (!stack.isEmpty()) {
        DLXFrame frame;
        stack.pop(frame);

        // 1. Uncover all other columns of the row we just tried (in reverse order)
        for (DLXNode* node = frame.row->left; node != frame.row; node = node->left) {
            dlx.uncover(node->column);
        }

        // 2. Move down to the next candidate row in this column
        frame.row = frame.row->down;

        // 3. If we haven't looped back to the column header, try this new row
        if (frame.row != frame.col) {
            for (DLXNode* node = frame.row->right; node != frame.row; node = node->right) {
                dlx.cover(node->column);
            }
            stack.push(frame);
            return true;
        }

        // 4. All rows in this column were tried: uncover the column itself and pop parent
        dlx.uncover(frame.col);
    }
    return false;
}

// Solves the exact cover matrix iteratively using our custom Stack
bool AlgorithmXSolver::solve(DancingLinks& dlx, bool stopAtTwo) {
    resetCounters();
    Stack<DLXFrame> stack;

    while (true) {
        stepCount++;

        // Check if all primary columns are covered (solution found!)
        if (dlx.getRoot()->right == dlx.getRoot()) {
            solutionCount++;
            if (solutionCount == 1) {
                saveSolution(stack);
            }
            if (stopAtTwo && solutionCount >= 2) {
                break;
            }
            if (!backtrack(stack, dlx)) {
                break;
            }
            continue;
        }

        // Pick the column with the smallest number of 1s
        ColumnNode* bestCol = dlx.chooseSmallestColumn();
        if (bestCol == nullptr || bestCol->size == 0) {
            // Dead end: cannot cover this column, so backtrack
            if (!backtrack(stack, dlx)) {
                break;
            }
            continue;
        }

        // Cover the chosen column and pick its first row
        dlx.cover(bestCol);
        DLXNode* firstRow = bestCol->down;

        // Cover all other columns that have a 1 in firstRow
        for (DLXNode* node = firstRow->right; node != firstRow; node = node->right) {
            dlx.cover(node->column);
        }

        // Push this choice onto the stack
        DLXFrame frame = {bestCol, firstRow};
        stack.push(frame);
    }

    // Unwind any leftover items on the stack so the DLX grid is cleanly restored
    while (!stack.isEmpty()) {
        DLXFrame frame;
        stack.pop(frame);
        for (DLXNode* node = frame.row->left; node != frame.row; node = node->left) {
            dlx.uncover(node->column);
        }
        dlx.uncover(frame.col);
    }

    return (solutionCount >= 1);
}

long long AlgorithmXSolver::getStepCount() const {
    return stepCount;
}

int AlgorithmXSolver::getSolutionCount() const {
    return solutionCount;
}

int AlgorithmXSolver::getSolutionRowCount() const {
    return solutionRowCount;
}

int AlgorithmXSolver::getSolutionRowId(int index) const {
    return solutionRows[index];
}
