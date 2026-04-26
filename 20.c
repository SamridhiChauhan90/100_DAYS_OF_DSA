#include <stdio.h>
#include <stdlib.h>

// Uses prefix sum + hash map concept via sorting
int countZeroSumSubarrays(int arr[], int n) {
    int count = 0;
    int prefix[n + 1];
    prefix[0] = 0;
    for (int i = 1; i <= n; i++)
        prefix[i] = prefix[i - 1] + arr[i - 1];

    // Count pairs (i,j) where prefix[i] == prefix[j]
    for (int i = 0; i <= n; i++)
        for (int j = i + 1; j <= n; j++)
            if (prefix[i] == prefix[j])
                count++;
    return count;
}

int main() {
    int arr[] = {3, 4, -7, 3, 1, 3, 1, -4, -2, -2};
    int n = 10;
    printf("Number of zero-sum subarrays: %d\n",
           countZeroSumSubarrays(arr, n));
    return 0;
}
// Output: Number of zero-sum subarrays: 6


#include <stdio.h>
#include <stdlib.h>

int compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

void threeSum(int* nums, int n) {
    qsort(nums, n, sizeof(int), compare);
    printf("Triplets with sum 0:\n");

    for (int i = 0; i < n - 2; i++) {
        // Skip duplicate values for first element
        if (i > 0 && nums[i] == nums[i - 1]) continue;

        int left = i + 1, right = n - 1;
        while (left < right) {
            int sum = nums[i] + nums[left] + nums[right];
            if (sum == 0) {
                printf("[%d, %d, %d]\n", nums[i], nums[left], nums[right]);
                // Skip duplicates for second and third elements
                while (left < right && nums[left]  == nums[left + 1])  left++;
                while (left < right && nums[right] == nums[right - 1]) right--;
                left++; right--;
            } else if (sum < 0) left++;
            else                right--;
        }
    }
}

int main() {
    int nums[] = {-1, 0, 1, 2, -1, -4};
    int n = 6;
    threeSum(nums, n);
    return 0;
}
// Output:
// Triplets with sum 0:
// [-1, -1, 2]
// [-1,  0, 1]