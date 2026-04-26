#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

bool isPalindrome(char* s) {
    int left = 0, right = strlen(s) - 1;
    while (left < right) {
        // Skip non-alphanumeric characters
        while (left < right && !isalnum(s[left]))  left++;
        while (left < right && !isalnum(s[right])) right--;
        if (tolower(s[left]) != tolower(s[right]))
            return false;
        left++;
        right--;
    }
    return true;
}

int main() {
    char s1[] = "racecar";
    char s2[] = "hello";
    char s3[] = "A man a plan a canal Panama";

    printf("\"%s\" -> %s\n", s1, isPalindrome(s1) ? "Palindrome" : "Not Palindrome");
    printf("\"%s\" -> %s\n", s2, isPalindrome(s2) ? "Palindrome" : "Not Palindrome");
    printf("\"%s\" -> %s\n", s3, isPalindrome(s3) ? "Palindrome" : "Not Palindrome");
    return 0;
}
// Output:
// "racecar" -> Palindrome
// "hello"   -> Not Palindrome
// "A man a plan a canal Panama" -> Palindrome


#include <stdio.h>
#include <stdlib.h>

// Helper: check if element exists in array
int contains(int* arr, int size, int val) {
    for (int i = 0; i < size; i++)
        if (arr[i] == val) return 1;
    return 0;
}

int* intersection(int* nums1, int nums1Size,
                  int* nums2, int nums2Size,
                  int* returnSize) {
    int* result = (int*)malloc(nums1Size * sizeof(int));
    *returnSize = 0;
    for (int i = 0; i < nums1Size; i++) {
        // Must exist in nums2 AND not already in result
        if (contains(nums2, nums2Size, nums1[i]) &&
            !contains(result, *returnSize, nums1[i])) {
            result[(*returnSize)++] = nums1[i];
        }
    }
    return result;
}

int main() {
    int nums1[] = {1, 2, 2, 1};
    int nums2[] = {2, 2};
    int returnSize;
    int* res = intersection(nums1, 4, nums2, 2, &returnSize);
    printf("Intersection: ");
    for (int i = 0; i < returnSize; i++)
        printf("%d ", res[i]);
    free(res);
    return 0;
}
// Output: Intersection: 2