#include <stdio.h>

void frequencyCount(int arr[], int n) {
    int visited[100] = {0};
    printf("Element : Frequency\n");
    for (int i = 0; i < n; i++) {
        if (visited[i]) continue;
        int count = 1;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] == arr[i]) {
                count++;
                visited[j] = 1;
            }
        }
        printf("   %d    :    %d\n", arr[i], count);
    }
}

int main() {
    int arr[] = {4, 2, 4, 3, 2, 4, 1, 3};
    int n = 8;
    frequencyCount(arr, n);
    return 0;
}
// Output:
// Element : Frequency
//    4    :    3
//    2    :    2
//    3    :    2
//    1    :    1

#include <stdio.h>

void reverse(int* arr, int left, int right) {
    while (left < right) {
        int temp  = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;
        left++; right--;
    }
}

// Rotate right by k steps using triple reverse trick
void rotate(int* nums, int n, int k) {
    k = k % n;
    reverse(nums, 0, n - 1);     // Reverse whole array
    reverse(nums, 0, k - 1);     // Reverse first k elements
    reverse(nums, k, n - 1);     // Reverse rest
}

int main() {
    int nums[] = {1, 2, 3, 4, 5, 6, 7};
    int n = 7, k = 3;
    rotate(nums, n, k);
    printf("Rotated by %d: ", k);
    for (int i = 0; i < n; i++)
        printf("%d ", nums[i]);
    return 0;
}
// Output: Rotated by 3: 5 6 7 1 2 3 4