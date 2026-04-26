#include <stdio.h>
#define MAX 100

typedef struct {
    int arr[MAX];
    int size;
} MinHeap;

void initMinHeap(MinHeap* h) { h->size = 0; }

void minHeapInsert(MinHeap* h, int val) {
    if (h->size == MAX) return;
    h->arr[h->size++] = val;
    int i = h->size - 1;
    // Bubble up
    while (i > 0 && h->arr[(i-1)/2] > h->arr[i]) {
        int tmp = h->arr[i]; h->arr[i] = h->arr[(i-1)/2]; h->arr[(i-1)/2] = tmp;
        i = (i - 1) / 2;
    }
}

int extractMin(MinHeap* h) {
    if (h->size == 0) return -1;
    int min = h->arr[0];
    h->arr[0] = h->arr[--h->size];
    // Bubble down
    int i = 0;
    while (1) {
        int l = 2*i+1, r = 2*i+2, smallest = i;
        if (l < h->size && h->arr[l] < h->arr[smallest]) smallest = l;
        if (r < h->size && h->arr[r] < h->arr[smallest]) smallest = r;
        if (smallest == i) break;
        int tmp = h->arr[i]; h->arr[i] = h->arr[smallest]; h->arr[smallest] = tmp;
        i = smallest;
    }
    return min;
}

void printHeap(MinHeap* h) {
    printf("Heap array: ");
    for (int i = 0; i < h->size; i++) printf("%d ", h->arr[i]);
    printf("\n");
}

int main() {
    MinHeap h; initMinHeap(&h);
    int vals[] = {10, 4, 15, 1, 7, 3};
    for (int i = 0; i < 6; i++) minHeapInsert(&h, vals[i]);
    printHeap(&h);
    printf("Extract mins: ");
    while (h.size > 0) printf("%d ", extractMin(&h));
    printf("\n");
    return 0;
}
// Output:
// Heap array: 1 4 3 10 7 15
// Extract mins: 1 3 4 7 10 15

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { int val, freq; } Pair;

int cmpDesc(const void* a, const void* b) {
    return ((Pair*)b)->freq - ((Pair*)a)->freq;
}

int* topKFrequent(int* nums, int n, int k, int* returnSize) {
    // Count frequencies
    int maxVal = 0, minVal = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] > maxVal) maxVal = nums[i];
        if (nums[i] < minVal) minVal = nums[i];
    }

    // Use a simple pair array for counting
    Pair* pairs = (Pair*)calloc(n, sizeof(Pair));
    int   pSize = 0;

    for (int i = 0; i < n; i++) {
        int found = 0;
        for (int j = 0; j < pSize; j++) {
            if (pairs[j].val == nums[i]) { pairs[j].freq++; found = 1; break; }
        }
        if (!found) { pairs[pSize].val = nums[i]; pairs[pSize++].freq = 1; }
    }

    qsort(pairs, pSize, sizeof(Pair), cmpDesc);

    *returnSize = k;
    int* result = (int*)malloc(k * sizeof(int));
    for (int i = 0; i < k; i++) result[i] = pairs[i].val;
    free(pairs);
    return result;
}

int main() {
    int nums[] = {1, 1, 1, 2, 2, 3};
    int n = 6, k = 2, returnSize;
    int* res = topKFrequent(nums, n, k, &returnSize);
    printf("Top %d frequent elements: ", k);
    for (int i = 0; i < returnSize; i++) printf("%d ", res[i]);
    printf("\n");
    free(res);
    return 0;
}
// Output: Top 2 frequent elements: 1 2
