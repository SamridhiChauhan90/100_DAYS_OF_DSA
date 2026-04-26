#include <stdio.h>

void insertElement(int arr[], int *n, int element, int pos) {
    for (int i = *n; i > pos; i--)
        arr[i] = arr[i - 1];
    arr[pos] = element;
    (*n)++;
}

int main() {
    int arr[100] = {10, 20, 30, 40, 50};
    int n = 5;
    insertElement(arr, &n, 99, 2); // Insert 99 at index 2
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    return 0;
}


#include <stdio.h>
#include <stdlib.h>

int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    int* result = (int*)malloc(2 * sizeof(int));
    *returnSize = 2;
    for (int i = 0; i < numsSize; i++) {
        for (int j = i + 1; j < numsSize; j++) {
            if (nums[i] + nums[j] == target) {
                result[0] = i;
                result[1] = j;
                return result;
            }
        }
    }
    return NULL;
}

int main() {
    int nums[] = {2, 7, 11, 15};
    int target = 9;
    int returnSize;
    int* ans = twoSum(nums, 4, target, &returnSize);
    printf("Indices: [%d, %d]\n", ans[0], ans[1]);
    free(ans);
    return 0;
}
