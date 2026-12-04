#include "gaussian_elimination.h"
#include "libla/common.h"

void GaussianElimination(Matrix *a) {
    // Derived from https://en.wikipedia.org/wiki/Gaussian_elimination#Pseudocode
    // despite how despicably ugly the code is.
    size_t pivotRow = 0;
    size_t pivotCol = 0;

    while (pivotRow < a->rows - 1 && pivotCol < a->cols) {
        size_t largestPivotRow = 0;
        Scalar largestPivot = 0;

        for (size_t i = pivotRow; i < a->rows; i++) {
            Scalar value = Matrix_GetCell(a, i, pivotCol);
            value = LA_ABS(value);

            if (value > largestPivot) {
                largestPivot = value;
                largestPivotRow = i;
            }
        }

        if (largestPivot == 0) {
            pivotCol++;
            continue;
        }

        Matrix_SwapRows(a, pivotRow, largestPivotRow);
        for (size_t i = pivotRow + 1; i < a->rows; i++) {
            Scalar multiplier = -Matrix_GetCell(a, i, pivotCol) / Matrix_GetCell(a, pivotRow, pivotCol);
            Matrix_AddMultipleOfRow(a, multiplier, pivotRow, i);
        }

        pivotRow++;
        pivotCol++;
    }
}

void GaussJordanElimination(Matrix *a) {
    GaussianElimination(a);
    size_t pivotRow = 0;
    size_t pivotCol = 0;
    while (pivotRow < a->rows && pivotCol < a->cols) {
        Scalar pivotCell = Matrix_GetCell(a, pivotRow, pivotCol);
        if (pivotCell == 0) {
            pivotCol++;
            continue;
        }

        Scalar multiplier = 1 / pivotCell;
        Matrix_MultiplyRow(a, pivotRow, multiplier);

        // Zero the cells in the rows above the leading one.
        for (size_t rowAbove = 0; rowAbove < pivotRow; rowAbove++) {
            Scalar cellAbove = Matrix_GetCell(a, rowAbove, pivotCol);
            Matrix_AddMultipleOfRow(a, -cellAbove, pivotRow, rowAbove);
        }

        pivotRow++;
        pivotCol++;
    }
}