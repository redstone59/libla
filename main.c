#include <stdio.h>

#include "libla/gc/gc.h"

#include "libla/matrix.h"
#include "libla/arithmetic.h"
#include "libla/algorithms/algorithms.h"

int main(int argc, char** argv) {
    GC_Init(256);

    // Create matrix-vector problem.
    Matrix A = Matrix_New(3, 3, (Scalar[9]) {
         1,  1,  1,
        -3, -1,  2,
         0,  4, -1
    });
    Matrix b = Matrix_New(3, 1, (Scalar[3]) {
        6,
        1,
        5
    });

    Matrix Ab = Matrix_Augment(A, b);
    printf("[A|b] =\n");
    Matrix_Print(&Ab, "%.0f");
    
    // Perform Gaussian elimination and backward substitution to solve.
    Matrix Uz = Matrix_Copy(Ab);
    GaussianElimination(&Uz);
    printf("[U|z] =\n");
    Matrix_Print(&Uz, "%.0f");

    Matrix x = BackwardSubstitutionAugmented(Uz, 1);
    printf("x =\n");
    Matrix_Print(&x, "%.0f");

    // Check that A * x is equal to b.
    Matrix check = Matrix_Multiply(A, x);
    printf("A * x =\n");
    Matrix_Print(&check, "%.0f");

    printf("det(A) = %f\n", Matrix_Det(A));

    Matrix insuranceP = Matrix_New(5, 5, (Scalar[25]) {
        0.25,   0.75,     0,    0,    0,
        0.25,      0,  0.75,    0,    0,
        0.125, 0.125,     0, 0.75,    0,
        0.125,     0, 0.125,    0, 0.75,
        0.125,     0, 0.125,    0, 0.75
    });

    Matrix pn = Matrix_Copy(insuranceP);    
    for (int i = 0; i < 1000000; i++) {
        if (i % 100 == 0) {
            printf("At iteration %d\n", i);
        }
        pn = Matrix_Multiply(pn, insuranceP);
    }
    Matrix_Print(&pn, "%f");
    
    GC_Destroy();
    return 0;
}