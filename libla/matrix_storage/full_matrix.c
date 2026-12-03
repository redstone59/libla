#include "full_matrix.h"

#include <string.h>

#include "libla/common.h"

static Scalar FullMatrix_GetAtIndex(Matrix *self, uint64_t index) {
    return self->cells.asStatic[index];
}

static Scalar FullMatrix_GetCell(Matrix *self, uint64_t row, uint64_t col) {
    return FullMatrix_GetAtIndex(self, Matrix_CellToIndex(self, row, col));
}

static void FullMatrix_SetIndex(Matrix *self, uint64_t index, Scalar value) {
    self->cells.asStatic[index] = value;
}

static void FullMatrix_SetCell(Matrix *self, uint64_t row, uint64_t col, Scalar value) {
    FullMatrix_SetIndex(self, Matrix_CellToIndex(self, row, col), value);
}

static void FullMatrix_SwapRows(Matrix *self, uint64_t rowA, uint64_t rowB) {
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

Matrix FullMatrix_New(uint64_t rows, uint64_t cols, Scalar *cells)
{
    return (Matrix){
        .rows = rows,
        .cols = cols,
        .count = rows * cols,
        .kind = LA_MATKIND_FULL,
        .cells.asStatic = cells,

        .methods = &fullMethods
    };
}