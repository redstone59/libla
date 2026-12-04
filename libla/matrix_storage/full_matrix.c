#include "full_matrix.h"

#include <string.h>

#include "libla/common.h"

static Scalar FullMatrix_GetAtIndex(Matrix *self, size_t index) {
    return self->cells.asStatic[index];
}

static Scalar FullMatrix_GetCell(Matrix *self, size_t row, size_t col) {
    return FullMatrix_GetAtIndex(self, Matrix_CellToIndex(self, row, col));
}

static void FullMatrix_SetIndex(Matrix *self, size_t index, Scalar value) {
    self->cells.asStatic[index] = value;
}

static void FullMatrix_SetCell(Matrix *self, size_t row, size_t col, Scalar value) {
    FullMatrix_SetIndex(self, Matrix_CellToIndex(self, row, col), value);
}

static void FullMatrix_SwapRows(Matrix *self, size_t rowA, size_t rowB) {
    Scalar *temp[self->cols];
    memset(temp, 0, sizeof(temp));

    size_t rowSize = self->cols * sizeof(Scalar);
    size_t rowAStart = rowA * self->cols;
    size_t rowBStart = rowB * self->cols;

    memcpy(temp, &self->cells.asStatic[rowAStart], rowSize);
    memcpy(&self->cells.asStatic[rowAStart], &self->cells.asStatic[rowBStart], rowSize);
    memcpy(&self->cells.asStatic[rowBStart], temp, rowSize);
}

static MatrixVTable fullMethods = (MatrixVTable) {
    .Destroy = Matrix_DestroyScalarVec,
    .Mark = Matrix_MarkScalarVec,

    .GetAtIndex = FullMatrix_GetAtIndex,
    .GetCell = FullMatrix_GetCell,
    .SetIndex = FullMatrix_SetIndex,
    .SetCell = FullMatrix_SetCell,

    .SwapRows = FullMatrix_SwapRows,
};

Matrix FullMatrix_New(size_t rows, size_t cols, Scalar *cells, bool onHeap)
{
    return (Matrix){
        .rows = rows,
        .cols = cols,
        .count = rows * cols,
        .isOnHeap = onHeap,
        .kind = LA_MATKIND_FULL,
        .cells.asStatic = cells,

        .methods = &fullMethods
    };
}