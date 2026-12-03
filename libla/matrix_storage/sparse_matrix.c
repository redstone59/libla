#include "sparse_matrix.h"

#include <stdio.h>
#include "libla/common.h"
#include "libla/gc/gc.h"

#define LA_SPARSE_ROW_VEC_INDEX 0
#define LA_SPARSE_COL_VEC_INDEX 1
#define LA_SPARSE_VAL_VEC_INDEX 2

static void SparseMatrix__GetVecs(Matrix *self, ValueArray **rowVec, ValueArray **colVec, ValueArray **valVec) {
    *rowVec = &self->cells.asArrays[LA_SPARSE_ROW_VEC_INDEX];
    *colVec = &self->cells.asArrays[LA_SPARSE_COL_VEC_INDEX];
    *valVec = &self->cells.asArrays[LA_SPARSE_VAL_VEC_INDEX];
}

static void SparseMatrix__Destroy(Matrix *self) {
    ValueArray *rowVec, *colVec, *valVec;
    SparseMatrix__GetVecs(self, &rowVec, &colVec, &valVec);

    Array_Free(*rowVec);
    Array_Free(*colVec);
    Array_Free(*valVec);

    GC_Free(self->cells.asArrays);
}

static void SparseMatrix__Mark(Matrix *self) {
    ValueArray *rowVec, *colVec, *valVec;
    SparseMatrix__GetVecs(self, &rowVec, &colVec, &valVec);

    GC_Mark(&rowVec->elements);
    GC_Mark(&colVec->elements);
    GC_Mark(&valVec->elements);

    GC_Mark(self->cells.asArrays);
}

static Scalar SparseMatrix_GetCell(Matrix *self, uint64_t row, uint64_t col) {
    ValueArray *rowVec, *colVec, *valVec;
    SparseMatrix__GetVecs(self, &rowVec, &colVec, &valVec);

    // TODO: change to binary search/other search alg
    //       for speed
    for (int i = 0; i < self->count; i++) {
        if (Array_Get(*rowVec, i) == row && Array_Get(*colVec, i) == col) {
            return Array_Get(*valVec, i);
        }
    }

    return 0;
}

static Scalar SparseMatrix_GetAtIndex(Matrix *self, uint64_t index) {
    uint64_t row = index / self->cols;
    uint64_t col = index % self->cols;
    
    return SparseMatrix_GetCell(self, row, col);
}

static void SparseMatrix_SetCell(Matrix *self, uint64_t row, uint64_t col, Scalar value) {
    ValueArray *rowVec, *colVec, *valVec;
    SparseMatrix__GetVecs(self, &rowVec, &colVec, &valVec);

    // TODO: change to binary search/other search alg
    //       for speed
    for (int i = 0; i < self->count; i++) {
        Scalar currentRow = Array_Get(*rowVec, i);
        Scalar currentCol = Array_Get(*colVec, i);
        // If we're overwriting a non-zero cell, then overwrite it.
        if (currentRow == row && currentCol == col) {
            if (value == 0) {
                Array_RemoveAt(*rowVec, i);
                Array_RemoveAt(*colVec, i);
                Array_RemoveAt(*valVec, i);
                self->count--;
            } else {
                Array_Set(*valVec, i, value);
            }
            return;
        }
        
        // Otherwise, insert new element before element that comes after it.
        if (currentRow > row || (currentRow == row && currentCol > col)) {
            if (value != 0) {
                Array_Insert(*rowVec, i, row);
                Array_Insert(*colVec, i, col);
                Array_Insert(*valVec, i, value);
                self->count++;
            }
            return;
        }
    }

    return;
}

static void SparseMatrix_SetIndex(Matrix *self, uint64_t index, Scalar value) {
    uint64_t row = index / self->cols;
    uint64_t col = index % self->cols;
    
    SparseMatrix_SetCell(self, row, col, value);
}

static void SparseMatrix_SwapRows(Matrix *self, uint64_t rowA, uint64_t rowB) {
    ValueArray *rowVec, *colVec, *valVec;
    SparseMatrix__GetVecs(self, &rowVec, &colVec, &valVec);

    for (size_t i = 0; i < rowVec->count; i++) {
        Scalar row = Array_Get(*rowVec, i);
        if (row == rowA) {
            Array_Set(*rowVec, i, rowB);
            continue;
        }

        if (row == rowB) {
            Array_Set(*rowVec, i, rowA);
            continue;
        }
    }

    // TODO: sort row, col, val vec to be in row, column order
}

static MatrixVTable sparseMethods = {
    .Destroy = SparseMatrix__Destroy,
    .Mark = SparseMatrix__Mark,

    .GetAtIndex = SparseMatrix_GetAtIndex,
    .GetCell = SparseMatrix_GetCell,
    .SetIndex = SparseMatrix_SetIndex,
    .SetCell = SparseMatrix_SetCell,

    .SwapRows = SparseMatrix_SwapRows
};

Matrix SparseMatrix_New(uint64_t rows, uint64_t cols, Scalar **vecs, size_t nz, size_t capacity)
{
    // NOTE: maybe pull out this initialisation code into own function SparseMatrix__InitVecs()?
    ValueArray rowArr = {0};
    Array_Reserve(rowArr, capacity);
    ValueArray colArr = {0};
    Array_Reserve(colArr, capacity);
    ValueArray valArr = {0};
    Array_Reserve(valArr, capacity);

    Scalar *rowVec = vecs[LA_SPARSE_ROW_VEC_INDEX];
    Scalar *colVec = vecs[LA_SPARSE_COL_VEC_INDEX];
    Scalar *valVec = vecs[LA_SPARSE_VAL_VEC_INDEX];

    for (size_t i = 0; i < nz; i++) {
        Array_Push(rowArr, rowVec[i]);
        Array_Push(colArr, colVec[i]);
        Array_Push(valArr, valVec[i]);
    }

    ValueArray *arrays = GC_Alloc(3 * sizeof(ValueArray));
    arrays[LA_SPARSE_ROW_VEC_INDEX] = rowArr;
    arrays[LA_SPARSE_COL_VEC_INDEX] = colArr;
    arrays[LA_SPARSE_VAL_VEC_INDEX] = valArr;

    return (Matrix){
        .rows = rows,
        .cols = cols,
        
        .count = nz,

        .kind = LA_MATKIND_SPARSE,
        .cells.asArrays = arrays,

        .methods = &sparseMethods
    };
}