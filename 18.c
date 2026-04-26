#include <stdio.h>

void reverseArr(int* arr, int left, int right) {
    while (left < right) {
        int temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;
        left++; right--;
    }
}

// Left rotation by k positions
void rotateByK(int* arr, int n, int k) {
    k = k % n;
    reverseArr(arr, 0, k - 1);    // Reverse first k
    reverseArr(arr, k, n - 1);    // Reverse rest
    reverseArr(arr, 0, n - 1);    // Reverse all
}

int main() {
    int arr[] = {1, 2, 3, 4, 5, 6, 7};
    int n = 7, k = 2;
    rotateByK(arr, n, k);
    printf("Left rotated by %d: ", k);
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    return 0;
}
// Output: Left rotated by 2: 3 4 5 6 7 1 2


#include <stdio.h>
#include <stdlib.h>

int* productExceptSelf(int* nums, int n, int* returnSize) {
    int* result = (int*)malloc(n * sizeof(int));
    *returnSize = n;

    // Left pass: result[i] = product of all elements to the left
    result[0] = 1;
    for (int i = 1; i < n; i++)
        result[i] = result[i - 1] * nums[i - 1];

    // Right pass: multiply with product of all elements to the right
    int right = 1;
    for (int i = n - 1; i >= 0; i--) {
        result[i] *= right;
        right *= nums[i];
    }
    return result;
}

int main() {
    int nums[] = {1, 2, 3, 4};
    int n = 4, returnSize;
    int* res = productExceptSelf(nums, n, &returnSize);
    printf("Product except self: ");
    for (int i = 0; i < returnSize; i++)
        printf("%d ", res[i]);
    free(res);
    return 0;
}
// Output: Product except self: 24 12 8 6