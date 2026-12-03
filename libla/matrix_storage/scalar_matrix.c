#include "scalar_matrix.h"

static Scalar ScalarMatrix_GetAtIndex(Matrix *self, uint64_t index) {
    return *self->cells.asStatic;
}

static Scalar ScalarMatrix_GetCell(Matrix *self, uint64_t row, uint64_t col) {
    return *self->cells.asStatic;
}

static void ScalarMatrix_SetIndex(Matrix *self, uint64_t index, Scalar value) {
    return;
}

static void ScalarMatrix_SetCell(Matrix *self, uint64_t row, uint64_t col, Scalar value) {
    return;
}

static void ScalarMatrix_SwapRows(Matrix *self, uint64_t rowA, uint64_t rowB) {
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

Matrix ScalarMatrix_New(uint64_t rows, uint64_t cols, Scalar *value) {
    return (Matrix) {
        .rows = rows,
        .cols = cols,
        .count = 1,
        .kind = LA_MATKIND_SCALAR,
        .cells.asStatic = value,

        .methods = &scalarMethods
    };
}