#include <stdio.h>

void boundaryToCenter(int matrix[4][4], int n) {
    int top = 0, bottom = n - 1;
    int left = 0, right = n - 1;

    while (top <= bottom && left <= right) {
        // Top row: left → right
        for (int i = left; i <= right; i++)
            printf("%d ", matrix[top][i]);
        top++;

        // Right col: top → bottom
        for (int i = top; i <= bottom; i++)
            printf("%d ", matrix[i][right]);
        right--;

        // Bottom row: right → left
        if (top <= bottom) {
            for (int i = right; i >= left; i--)
                printf("%d ", matrix[bottom][i]);
            bottom--;
        }

        // Left col: bottom → top
        if (left <= right) {
            for (int i = bottom; i >= top; i--)
                printf("%d ", matrix[i][left]);
            left++;
        }
    }
    printf("\n");
}

int main() {
    int matrix[4][4] = {
        { 1,  2,  3,  4},
        { 5,  6,  7,  8},
        { 9, 10, 11, 12},
        {13, 14, 15, 16}
    };
    printf("Boundary-to-Center Walk:\n");
    boundaryToCenter(matrix, 4);
    return 0;
}
// Output: 1 2 3 4 8 12 16 15 14 13 9 5 6 7 11 10

#include <stdio.h>
#include <stdlib.h>

int* spiralOrder(int** matrix, int matrixSize,
                 int* matrixColSize, int* returnSize) {
    int rows = matrixSize, cols = matrixColSize[0];
    *returnSize = rows * cols;
    int* result = (int*)malloc(*returnSize * sizeof(int));
    int top = 0, bottom = rows - 1;
    int left = 0, right = cols - 1;
    int idx = 0;

    while (top <= bottom && left <= right) {
        for (int i = left; i <= right; i++)
            result[idx++] = matrix[top][i];
        top++;

        for (int i = top; i <= bottom; i++)
            result[idx++] = matrix[i][right];
        right--;

        if (top <= bottom) {
            for (int i = right; i >= left; i--)
                result[idx++] = matrix[bottom][i];
            bottom--;
        }

        if (left <= right) {
            for (int i = bottom; i >= top; i--)
                result[idx++] = matrix[i][left];
            left++;
        }
    }
    return result;
}

int main() {
    int rows = 3, cols = 3;
    int data[3][3] = {{1,2,3},{4,5,6},{7,8,9}};
    int** matrix = (int**)malloc(rows * sizeof(int*));
    int colSize[3] = {cols, cols, cols};
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int*)malloc(cols * sizeof(int));
        for (int j = 0; j < cols; j++)
            matrix[i][j] = data[i][j];
    }
    int returnSize;
    int* res = spiralOrder(matrix, rows, colSize, &returnSize);
    printf("Spiral: ");
    for (int i = 0; i < returnSize; i++)
        printf("%d ", res[i]);
    free(res);
    return 0;
}
// Output: Spiral: 1 2 3 6 9 8 7 4 5
