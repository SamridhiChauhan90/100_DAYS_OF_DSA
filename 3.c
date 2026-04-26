#include <stdio.h>

int linearSearch(int arr[], int n, int target, int *comparisons) {
    *comparisons = 0;
    for (int i = 0; i < n; i++) {
        (*comparisons)++;
        if (arr[i] == target)
            return i;
    }
    return -1;
}

int main() {
    int arr[] = {5, 3, 8, 1, 9, 2};
    int n = 6, comparisons;
    int target = 9;
    int idx = linearSearch(arr, n, target, &comparisons);
    if (idx != -1)
        printf("Found %d at index %d after %d comparisons\n", target, idx, comparisons);
    else
        printf("Not found after %d comparisons\n", comparisons);
    return 0;
}




#include <stdio.h>

int missingNumber(int arr[], int n) {
    // Sum formula: expected sum of 1 to n is n*(n+1)/2
    int expectedSum = n * (n + 1) / 2;
    int actualSum = 0;
    for (int i = 0; i < n - 1; i++)
        actualSum += arr[i];
    return expectedSum - actualSum;
}

int main() {
    // Array has n-1 elements, range is 1 to n
    int arr[] = {1, 2, 4, 5, 6};
    int n = 6; // numbers should be 1 to 6
    printf("Missing number: %d\n", missingNumber(arr, n));
    return 0;
}
// Output: Missing number: 3