#include "lu.h"

#include "libla/common.h"

void Decompose_LU(Matrix a, Matrix *l, Matrix *u) {
    panic_if(a.rows != a.cols, "Tried to LU decompose non-square matrix!");

    *l = Matrix_NewEmpty(a.rows, a.cols);
    *u = Matrix_NewEmpty(a.rows, a.cols);

    Matrix inPlace = Matrix_Copy(a);

    for (size_t col = 0; col < a.cols - 1; col++) {
        for (size_t row = col + 1; row < a.rows; row++) {
            Matrix_SetCell(
                &inPlace, 
                row, col,
                Matrix_GetCell(&inPlace, row, col) / Matrix_GetCell(&inPlace, col, col)
            );

            for (size_t j = col + 1; j < a.cols; j++) {
                Matrix_SetCell(
                    &inPlace, 
                    row, j,
                    Matrix_GetCell(&inPlace, row, j) - Matrix_GetCell(&inPlace, row, col) * Matrix_GetCell(&inPlace, col, j)
                );
            }
        }
    }

    for (size_t row = 0; row < a.rows; row++) {
        Matrix_SetCell(l, row, row, 1);
        for (size_t col = 0; col < a.cols; col++) {
            Matrix_SetCell(
                row > col ? l : u,
                row, col,
                Matrix_GetCell(&inPlace, row, col)
            );
        }
    }

    Matrix_Destroy(&inPlace);
}