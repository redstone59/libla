#ifndef LA_MATRIX_H_
#define LA_MATRIX_H_

#include <stdbool.h>
#include <stddef.h>

#include "libla/array/arrays.h"
#include "range.h"

typedef struct Matrix Matrix;

typedef enum MatrixKind {
    LA_MATKIND_FULL,
    LA_MATKIND_SCALAR,

    LA_MATKIND_SPARSE,
    // LA_MATKIND_CSR,
    // LA_MATKIND_TRIANGULAR,
    // LA_MATKIND_BANDED,
    LA_MATKIND_COUNT
} MatrixKind;

typedef struct MatrixVTable {
    void (*Destroy)(Matrix *self);
    void (*Mark)(Matrix *self);

    Scalar (*GetAtIndex)(Matrix *self, size_t index);
    Scalar (*GetCell)(Matrix *self, size_t row, size_t col);
    void (*SetIndex)(Matrix *self, size_t index, Scalar value);
    void (*SetCell)(Matrix *self, size_t row, size_t col, Scalar value);

    void (*SwapRows)(Matrix *self, size_t rowA, size_t rowB);
    // void (*MultiplyRow)(Matrix *self, size_t row, Scalar multiplier);
    // void (*AddMultipleOfRow)(Matrix *self, Scalar multiplier, size_t rowA, size_t rowB);
} MatrixVTable;

struct Matrix {
    size_t rows;
    size_t cols;

    size_t count;
    bool isOnHeap;

    MatrixKind kind;

    union {
        Scalar *asStatic;
        ValueArray asDynamic;
        ValueArray *asArrays;
    } cells;

    MatrixVTable *methods;
};

/**
 * Creates a new matrix with given cells.
 * 
 * @param rows The number of rows in the matrix.
 * @param cols The number of columns in the matrix.
 * @param cells A pointer to the cells in a `rows * cols` long array.
 * 
 * @returns The `Matrix` according to provided parameters.
 */
Matrix Matrix_New(size_t rows, size_t cols, Scalar *cells);

/**
 * Creates a new matrix with all cells set to zero.
 * 
 * @param rows The number of rows in the matrix.
 * @param cols The number of columns in the matrix.
 * 
 * @returns The `Matrix` with the provided size. This matrix is allocated on the heap.
 */
Matrix Matrix_NewEmpty(size_t rows, size_t cols);

/**
 * Creates a copy of a given matrix from reference.
 * 
 * @param toCopy The matrix to copy.
 * 
 * @returns The matrix, copied. This matrix is allocated on the heap.
 */
Matrix Matrix_Copy(Matrix toCopy);

/**
 * Creates the `n`x`n` identity matrix.
 * 
 * @param n The width and height of the identity matrix
 * 
 * @returns An identity matrix of size `n`x`n`. This matrix is allocated on the heap.
 */
Matrix Matrix_Identity(size_t n);

void Matrix_DestroyScalarVec(Matrix *self);
void Matrix_DestroyArray(Matrix *self);

/**
 * Frees a matrix.
 * 
 * @param self A pointer to the matrix to free.
 */
void Matrix_Destroy(Matrix *self);

void Matrix_MarkScalarVec(Matrix *self);
void Matrix_MarkArray(Matrix *self);

/**
 * Marks a matrix so that it doesn't get cleaned by the garbage collector.
 * 
 * @param self A pointer to the matrix to preserve.
 */
void Matrix_Mark(Matrix *self);

Scalar Matrix_GetAtIndex(Matrix *self, size_t index);
Scalar Matrix_GetCell(Matrix *self, size_t row, size_t col);
void Matrix_SetIndex(Matrix *self, size_t index, Scalar value);
void Matrix_SetCell(Matrix *self, size_t row, size_t col, Scalar value);

Matrix Matrix_GetRow(Matrix *self, size_t row);
Matrix Matrix_GetCol(Matrix *self, size_t col);
void Matrix_SetRow(Matrix *self, size_t row, Matrix values);
void Matrix_SetCol(Matrix *self, size_t col, Matrix values);

Matrix Matrix_GetRange(Matrix *self, Range rowRange, Range colRange);
void Matrix_SetRange(Matrix *self, Range rowRange, Range colRange, Matrix values);

/**
 * Swaps two rows in a matrix in place.
 * 
 * @param self The matrix to operate on.
 * @param rowA The first row to swap.
 * @param rowB The second row to swap.
 */
void Matrix_SwapRows(Matrix *self, size_t rowA, size_t rowB);

// void Matrix_SwapCols(Matrix *self, size_t colA, size_t colB);
/**
 * Multiplies all cells in a row by a scalar in place.
 * 
 * @param self The matrix to operate on.
 * @param row The row to multiply
 * @param multiplier The scalar to multiply the row by.
 */
void Matrix_MultiplyRow(Matrix *self, size_t row, Scalar multiplier);

/**
 * Adds a multiple of a row in place such that `rowB` = `rowB` + `multiplier` * `rowA` .
 * 
 * i.e. `Matrix(&A, 3, 0, 2)` would be "add 3 times the zeroth row of `A` to the second row of `A`".
 * 
 * @param self The matrix to operate on.
 * @param multiplier The scalar to multiply `rowA` by.
 * @param rowA The row to add to `rowB`.
 * @param rowB The row that will be summed with `rowA * multiplier`.
 */
void Matrix_AddMultipleOfRow(Matrix *self, Scalar multiplier, size_t rowA, size_t rowB);

/**
 * Augments two matrices into one.
 * 
 * @param left The matrix to augment on the left.
 * @param right The matrix to augment on the right.
 * 
 * @returns The two matrices augmented.
 */
Matrix Matrix_Augment(Matrix left, Matrix right);

// TODO: make this not assume full storage matrix only
size_t Matrix_CellToIndex(Matrix *self, size_t row, size_t col);

/**
 * Prints a matrix.
 * 
 * @param self The matrix to print
 * @param specifier The `printf` specifier to use for each cell.
 */
void Matrix_Print(Matrix *self, const char *specifier);

#endif // LA_MATRIX_H_