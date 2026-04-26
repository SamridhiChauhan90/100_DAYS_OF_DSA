#include <stdio.h>

#define ROWS 3
#define COLS 3

void addMatrices(int A[ROWS][COLS], int B[ROWS][COLS],
                 int C[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            C[i][j] = A[i][j] + B[i][j];
}

void printMatrix(int M[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++)
            printf("%4d", M[i][j]);
        printf("\n");
    }
}

int main() {
    int A[ROWS][COLS] = {{1, 2, 3},
                         {4, 5, 6},
                         {7, 8, 9}};

    int B[ROWS][COLS] = {{9, 8, 7},
                         {6, 5, 4},
                         {3, 2, 1}};

    int C[ROWS][COLS];
    addMatrices(A, B, C);

    printf("Matrix A + B =\n");
    printMatrix(C);
    return 0;
}
// Output:
// Matrix A + B =
//   10  10  10
//   10  10  10
//   10  10  10


#include <stdio.h>
#include <stdlib.h>

int** transpose(int** matrix, int matrixSize,
                int* matrixColSize, int* returnSize,
                int** returnColumnSizes) {
    int rows = matrixSize;
    int cols = matrixColSize[0];

    // Allocate result: cols x rows
    int** result = (int**)malloc(cols * sizeof(int*));
    *returnColumnSizes = (int*)malloc(cols * sizeof(int));
    for (int i = 0; i < cols; i++) {
        result[i] = (int*)malloc(rows * sizeof(int));
        (*returnColumnSizes)[i] = rows;
    }
    *returnSize = cols;

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            result[j][i] = matrix[i][j];

    return result;
}

int main() {
    int rows = 3, cols = 3;

    // Build matrix {{1,2,3},{4,5,6},{7,8,9}}
    int** matrix = (int**)malloc(rows * sizeof(int*));
    int colSizes[3] = {cols, cols, cols};
    int data[3][3] = {{1,2,3},{4,5,6},{7,8,9}};
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int*)malloc(cols * sizeof(int));
        for (int j = 0; j < cols; j++)
            matrix[i][j] = data[i][j];
    }

    int returnSize;
    int* returnColSizes;
    int** result = transpose(matrix, rows, colSizes,
                             &returnSize, &returnColSizes);

    printf("Transposed Matrix:\n");
    for (int i = 0; i < returnSize; i++) {
        for (int j = 0; j < returnColSizes[i]; j++)
            printf("%d ", result[i][j]);
        printf("\n");
    }
    return 0;
}
// Output:
// Transposed Matrix:
// 1 4 7
// 2 5 8
// 3 6 9