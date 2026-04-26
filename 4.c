#include <stdio.h>

void reverseArray(int arr[], int n) {
    int left = 0, right = n - 1;
    while (left < right) {
        int temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;
        left++;
        right--;
    }
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int n = 5;
    reverseArray(arr, n);
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    return 0;
}
// Output: 5 4 3 2 1


#include <stdio.h>

int removeElement(int* nums, int numsSize, int val) {
    int k = 0; // pointer for valid elements
    for (int i = 0; i < numsSize; i++) {
        if (nums[i] != val)
            nums[k++] = nums[i];
    }
    return k; // new length
}

int main() {
    int nums[] = {3, 2, 2, 3};
    int val = 3;
    int n = 4;
    int newLen = removeElement(nums, n, val);
    printf("New length: %d\nArray: ", newLen);
    for (int i = 0; i < newLen; i++)
        printf("%d ", nums[i]);
    return 0;
}
// Output: New length: 2
//         Array: 2 2