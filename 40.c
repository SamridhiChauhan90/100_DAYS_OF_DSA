#include <stdio.h>

void heapify(int arr[], int n, int i) {
    int largest = i;
    int left    = 2 * i + 1;
    int right   = 2 * i + 2;

    if (left  < n && arr[left]  > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;

    if (largest != i) {
        int tmp = arr[i]; arr[i] = arr[largest]; arr[largest] = tmp;
        heapify(arr, n, largest); // Recursively fix subtree
    }
}

void heapSort(int arr[], int n) {
    // Step 1: Build max-heap (bottom-up)
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    // Step 2: Extract max one by one
    for (int i = n - 1; i > 0; i--) {
        int tmp = arr[0]; arr[0] = arr[i]; arr[i] = tmp; // Move max to end
        heapify(arr, i, 0); // Heapify reduced heap
    }
}

int main() {
    int arr[] = {12, 11, 13, 5, 6, 7};
    int n = 6;
    printf("Before: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    heapSort(arr, n);
    printf("\nAfter:  ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
    return 0;
}
// Output:
// Before: 12 11 13 5 6 7
// After:  5 6 7 11 12 13

#include <stdio.h>
#include <stdlib.h>

// Monotonic decreasing stack stores indices
int* dailyTemperatures(int* temps, int n, int* returnSize) {
    int* result = (int*)calloc(n, sizeof(int));
    int* stack  = (int*)malloc(n * sizeof(int));
    int  top    = -1;
    *returnSize = n;

    for (int i = 0; i < n; i++) {
        // Pop all days that found a warmer temperature today
        while (top >= 0 && temps[stack[top]] < temps[i]) {
            int idx = stack[top--];
            result[idx] = i - idx; // Days to wait
        }
        stack[++top] = i;
    }
    free(stack);
    return result;
}

int main() {
    int temps[] = {73, 74, 75, 71, 69, 72, 76, 73};
    int n = 8, returnSize;
    int* res = dailyTemperatures(temps, n, &returnSize);
    printf("Temperatures:    ");
    for (int i = 0; i < n; i++) printf("%d ", temps[i]);
    printf("\nDays to warmer:  ");
    for (int i = 0; i < returnSize; i++) printf("%d ", res[i]);
    printf("\n");
    free(res);
    return 0;
}
// Output:
// Temperatures:   73 74 75 71 69 72 76 73
// Days to warmer:  1  1  4  2  1  1  0  0