#include "scalar_matrix.h"

static Scalar ScalarMatrix_GetAtIndex(Matrix *self, size_t index) {
    return *self->cells.asStatic;
}

static Scalar ScalarMatrix_GetCell(Matrix *self, size_t row, size_t col) {
    return *self->cells.asStatic;
}

static void ScalarMatrix_SetIndex(Matrix *self, size_t index, Scalar value) {
    return;
}

static void ScalarMatrix_SetCell(Matrix *self, size_t row, size_t col, Scalar value) {
    return;
}

static void ScalarMatrix_SwapRows(Matrix *self, size_t rowA, size_t rowB) {
    return;
}

static MatrixVTable scalarMethods = (MatrixVTable) {
    .Destroy = Matrix_DestroyScalarVec,
    .Mark = Matrix_MarkScalarVec,
    
    .GetAtIndex = ScalarMatrix_GetAtIndex,
    .SetIndex = ScalarMatrix_SetIndex,
    .GetCell = ScalarMatrix_GetCell,
    .SetCell = ScalarMatrix_SetCell,

    .SwapRows = ScalarMatrix_SwapRows
};

Matrix ScalarMatrix_New(size_t rows, size_t cols, Scalar *value, bool onHeap) {
    return (Matrix) {
        .rows = rows,
        .cols = cols,
        .count = 1,
        .isOnHeap = onHeap,
        .kind = LA_MATKIND_SCALAR,
        .cells.asStatic = value,

        .methods = &scalarMethods
    };
}