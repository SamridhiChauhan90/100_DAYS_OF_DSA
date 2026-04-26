#include <stdio.h>

void mergeSorted(int a[], int m, int b[], int n, int result[]) {
    int i = 0, j = 0, k = 0;
    while (i < m && j < n) {
        if (a[i] <= b[j])
            result[k++] = a[i++];
        else
            result[k++] = b[j++];
    }
    while (i < m) result[k++] = a[i++];
    while (j < n) result[k++] = b[j++];
}

int main() {
    int log1[] = {1, 3, 5, 7};
    int log2[] = {2, 4, 6, 8};
    int m = 4, n = 4;
    int merged[8];
    mergeSorted(log1, m, log2, n, merged);
    printf("Merged arrival log: ");
    for (int i = 0; i < m + n; i++)
        printf("%d ", merged[i]);
    return 0;
}
// Output: Merged arrival log: 1 2 3 4 5 6 7 8



#include <stdio.h>

void merge(int* nums1, int m, int* nums2, int n) {
    // Start merging from the end to avoid overwriting
    int i = m - 1;     // last element of nums1's valid part
    int j = n - 1;     // last element of nums2
    int k = m + n - 1; // last position in nums1

    while (i >= 0 && j >= 0) {
        if (nums1[i] > nums2[j])
            nums1[k--] = nums1[i--];
        else
            nums1[k--] = nums2[j--];
    }
    // Copy remaining elements of nums2 if any
    while (j >= 0)
        nums1[k--] = nums2[j--];
}

int main() {
    int nums1[6] = {1, 2, 3, 0, 0, 0};
    int nums2[] = {2, 5, 6};
    merge(nums1, 3, nums2, 3);
    printf("Merged: ");
    for (int i = 0; i < 6; i++)
        printf("%d ", nums1[i]);
    return 0;
}
// Output: Merged: 1 2 2 3 5 6