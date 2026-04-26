#include <stdio.h>

void findMinMax(int arr[], int n, int* minVal, int* maxVal) {
    *minVal = arr[0];
    *maxVal = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < *minVal) *minVal = arr[i];
        if (arr[i] > *maxVal) *maxVal = arr[i];
    }
}

int main() {
    int arr[] = {3, 1, 7, 2, 9, 4, 6};
    int n = 7, minVal, maxVal;
    findMinMax(arr, n, &minVal, &maxVal);
    printf("Minimum: %d\n", minVal);
    printf("Maximum: %d\n", maxVal);
    return 0;
}
// Output:
// Minimum: 1
// Maximum: 9


#include <stdio.h>

int maxSubArray(int* nums, int n) {
    int maxSum     = nums[0];
    int currentSum = nums[0];

    for (int i = 1; i < n; i++) {
        // Either extend current subarray or start fresh
        if (currentSum + nums[i] < nums[i])
            currentSum = nums[i];
        else
            currentSum += nums[i];

        if (currentSum > maxSum)
            maxSum = currentSum;
    }
    return maxSum;
}

int main() {
    int nums[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int n = 9;
    printf("Maximum Subarray Sum: %d\n", maxSubArray(nums, n));
    return 0;
}
// Output: Maximum Subarray Sum: 6  (subarray: [4,-1,2,1])