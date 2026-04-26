#include <stdio.h>

int diagonalSum(int matrix[3][3], int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += matrix[i][i];           // Primary diagonal
        sum += matrix[i][n - 1 - i];  // Secondary diagonal
    }
    // If n is odd, center element is counted twice — subtract it
    if (n % 2 != 0)
        sum -= matrix[n / 2][n / 2];
    return sum;
}

int main() {
    int matrix[3][3] = {{1,2,3},{4,5,6},{7,8,9}};
    printf("Diagonal Sum: %d\n", diagonalSum(matrix, 3));
    return 0;
}
// Output: Diagonal Sum: 25  (1+5+9 + 3+5+7 - 5)

#include <stdio.h>
#include <stdbool.h>

#define ROWS 3
#define COLS 3

void setZeroes(int matrix[ROWS][COLS]) {
    bool zeroRow[ROWS] = {false};
    bool zeroCol[COLS] = {false};

    // Mark rows and cols that contain zero
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            if (matrix[i][j] == 0) {
                zeroRow[i] = true;
                zeroCol[j] = true;
            }

    // Set entire row/col to zero
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            if (zeroRow[i] || zeroCol[j])
                matrix[i][j] = 0;
}

void printMatrix(int m[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++)
            printf("%3d", m[i][j]);
        printf("\n");
    }
}

int main() {
    int matrix[ROWS][COLS] = {{1,1,1},{1,0,1},{1,1,1}};
    printf("Before:\n"); printMatrix(matrix);
    setZeroes(matrix);
    printf("After:\n");  printMatrix(matrix);
    return 0;
}
// Output:
// Before: 1 1 1 / 1 0 1 / 1 1 1
// After:  1 0 1 / 0 0 0 / 1 0 1