#include <stdio.h>

int removeDuplicates(int arr[], int n) {
    if (n == 0) return 0;
    int k = 0; // index of last unique element
    for (int i = 1; i < n; i++) {
        if (arr[i] != arr[k])
            arr[++k] = arr[i];
    }
    return k + 1; // new length
}

int main() {
    int arr[] = {1, 1, 2, 3, 3, 4, 5, 5};
    int n = 8;
    int newLen = removeDuplicates(arr, n);
    printf("Array after removing duplicates: ");
    for (int i = 0; i < newLen; i++)
        printf("%d ", arr[i]);
    printf("\nNew length: %d\n", newLen);
    return 0;
}
// Output: Array after removing duplicates: 1 2 3 4 5
//         New length: 5


#include <stdio.h>

void moveZeroes(int* nums, int numsSize) {
    int k = 0; // position for next non-zero element
    // Move all non-zero elements to the front
    for (int i = 0; i < numsSize; i++) {
        if (nums[i] != 0)
            nums[k++] = nums[i];
    }
    // Fill remaining positions with zeros
    while (k < numsSize)
        nums[k++] = 0;
}

int main() {
    int nums[] = {0, 1, 0, 3, 12};
    int n = 5;
    moveZeroes(nums, n);
    printf("Result: ");
    for (int i = 0; i < n; i++)
        printf("%d ", nums[i]);
    return 0;
}
// Output: Result: 1 3 12 0 0