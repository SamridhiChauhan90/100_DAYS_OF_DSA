#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

void pairClosestToZero(int arr[], int n) {
    qsort(arr, n, sizeof(int), compare);
    int left = 0, right = n - 1;
    int bestSum = arr[left] + arr[right];
    int bestL = left, bestR = right;

    while (left < right) {
        int sum = arr[left] + arr[right];
        if (abs(sum) < abs(bestSum)) {
            bestSum = sum;
            bestL = left;
            bestR = right;
        }
        if (sum < 0)       left++;
        else if (sum > 0)  right--;
        else break; // sum == 0, perfect
    }
    printf("Pair: (%d, %d) with sum = %d\n",
           arr[bestL], arr[bestR], bestSum);
}

int main() {
    int arr[] = {1, 60, -10, 70, -80, 85};
    int n = 6;
    pairClosestToZero(arr, n);
    return 0;
}
// Output: Pair: (-80, 85) with sum = 5


#include <stdio.h>

int maxSubarraySum(int* nums, int n) {
    // Kadane's for max
    int maxSum = nums[0], curMax = nums[0];
    for (int i = 1; i < n; i++) {
        curMax = (curMax + nums[i] > nums[i]) ? curMax + nums[i] : nums[i];
        if (curMax > maxSum) maxSum = curMax;
    }
    return maxSum;
}

int maxSubarraySumCircular(int* nums, int n) {
    // Case 1: max subarray is non-circular → Kadane's
    int maxKadane = maxSubarraySum(nums, n);

    // Case 2: max subarray is circular
    // = totalSum - min subarray sum (Kadane's on negated array)
    int totalSum = 0;
    int minSum = nums[0], curMin = nums[0];
    for (int i = 0; i < n; i++) {
        totalSum += nums[i];
        if (i > 0) {
            curMin = (curMin + nums[i] < nums[i]) ? curMin + nums[i] : nums[i];
            if (curMin < minSum) minSum = curMin;
        }
    }

    int maxCircular = totalSum - minSum;

    // If all elements are negative, maxCircular = 0 (invalid), return maxKadane
    if (maxCircular == 0) return maxKadane;
    return maxKadane > maxCircular ? maxKadane : maxCircular;
}

int main() {
    int nums1[] = {1, -2, 3, -2};
    int nums2[] = {5, -3, 5};
    printf("Max Circular Sum 1: %d\n", maxSubarraySumCircular(nums1, 4));
    printf("Max Circular Sum 2: %d\n", maxSubarraySumCircular(nums2, 3));
    return 0;
}
// Output:
// Max Circular Sum 1: 3
// Max Circular Sum 2: 10