#include <stdio.h>
#include <stdbool.h>

#define N 3

bool isIdentity(int matrix[N][N]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            if (i == j && matrix[i][j] != 1) return false;
            if (i != j && matrix[i][j] != 0) return false;
        }
    return true;
}

int main() {
    int m1[N][N] = {{1,0,0},{0,1,0},{0,0,1}};
    int m2[N][N] = {{1,0,0},{0,2,0},{0,0,1}};

    printf("m1 is identity: %s\n", isIdentity(m1) ? "Yes" : "No");
    printf("m2 is identity: %s\n", isIdentity(m2) ? "Yes" : "No");
    return 0;
}
// Output:
// m1 is identity: Yes
// m2 is identity: No

#include <stdio.h>

#define N 3

// Step 1: Transpose, Step 2: Reverse each row
void rotate(int matrix[N][N]) {
    // Transpose
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++) {
            int temp = matrix[i][j];
            matrix[i][j] = matrix[j][i];
            matrix[j][i] = temp;
        }
    // Reverse each row
    for (int i = 0; i < N; i++) {
        int left = 0, right = N - 1;
        while (left < right) {
            int temp = matrix[i][left];
            matrix[i][left] = matrix[i][right];
            matrix[i][right] = temp;
            left++; right--;
        }
    }
}

void printMatrix(int matrix[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf("%3d", matrix[i][j]);
        printf("\n");
    }
}

int main() {
    int matrix[N][N] = {{1,2,3},{4,5,6},{7,8,9}};
    printf("Before rotation:\n");
    printMatrix(matrix);
    rotate(matrix);
    printf("After 90° clockwise rotation:\n");
    printMatrix(matrix);
    return 0;
}
// Output:
// Before:  1 2 3 / 4 5 6 / 7 8 9
// After:   7 4 1 / 8 5 2 / 9 6 3