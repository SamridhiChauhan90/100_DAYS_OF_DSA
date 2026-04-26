#include <stdio.h>
#define MAX 100

typedef struct {
    int arr[MAX];
    int size;
} PriorityQueue;

void initPQ(PriorityQueue* pq) { pq->size = 0; }

// Max-priority: higher value = higher priority
void pqInsert(PriorityQueue* pq, int val) {
    if (pq->size == MAX) { printf("PQ Full\n"); return; }
    int i = pq->size++;
    pq->arr[i] = val;
    // Bubble up
    while (i > 0 && pq->arr[(i-1)/2] < pq->arr[i]) {
        int tmp = pq->arr[i]; pq->arr[i] = pq->arr[(i-1)/2]; pq->arr[(i-1)/2] = tmp;
        i = (i - 1) / 2;
    }
}

int pqExtractMax(PriorityQueue* pq) {
    if (pq->size == 0) return -1;
    int max = pq->arr[0];
    pq->arr[0] = pq->arr[--pq->size];
    // Bubble down
    int i = 0;
    while (1) {
        int l = 2*i+1, r = 2*i+2, largest = i;
        if (l < pq->size && pq->arr[l] > pq->arr[largest]) largest = l;
        if (r < pq->size && pq->arr[r] > pq->arr[largest]) largest = r;
        if (largest == i) break;
        int tmp = pq->arr[i]; pq->arr[i] = pq->arr[largest]; pq->arr[largest] = tmp;
        i = largest;
    }
    return max;
}

int main() {
    PriorityQueue pq; initPQ(&pq);
    int vals[] = {3, 1, 4, 1, 5, 9, 2, 6};
    for (int i = 0; i < 8; i++) pqInsert(&pq, vals[i]);
    printf("Extracting in priority order: ");
    while (pq.size > 0) printf("%d ", pqExtractMax(&pq));
    printf("\n");
    return 0;
}
// Output: Extracting in priority order: 9 6 5 4 3 2 1 1

#include <stdio.h>
#include <stdlib.h>

// Min-heap of size k: root is the kth largest
typedef struct {
    int* heap;
    int  size, capacity;
} MinHeap;

MinHeap* createHeap(int k) {
    MinHeap* h = (MinHeap*)malloc(sizeof(MinHeap));
    h->heap = (int*)malloc(k * sizeof(int));
    h->size = 0; h->capacity = k;
    return h;
}

void heapifyUp(MinHeap* h, int i) {
    while (i > 0 && h->heap[(i-1)/2] > h->heap[i]) {
        int tmp = h->heap[i]; h->heap[i] = h->heap[(i-1)/2]; h->heap[(i-1)/2] = tmp;
        i = (i - 1) / 2;
    }
}

void heapifyDown(MinHeap* h, int i) {
    while (1) {
        int l = 2*i+1, r = 2*i+2, smallest = i;
        if (l < h->size && h->heap[l] < h->heap[smallest]) smallest = l;
        if (r < h->size && h->heap[r] < h->heap[smallest]) smallest = r;
        if (smallest == i) break;
        int tmp = h->heap[i]; h->heap[i] = h->heap[smallest]; h->heap[smallest] = tmp;
        i = smallest;
    }
}

int add(MinHeap* h, int k, int val) {
    if (h->size < k) {
        h->heap[h->size++] = val;
        heapifyUp(h, h->size - 1);
    } else if (val > h->heap[0]) {
        h->heap[0] = val;
        heapifyDown(h, 0);
    }
    return h->heap[0]; // Root = kth largest
}

int main() {
    int k = 3;
    int nums[] = {4, 5, 8, 2};
    MinHeap* h = createHeap(k);
    for (int i = 0; i < 4; i++) add(h, k, nums[i]);

    int stream[] = {3, 5, 10, 9, 4};
    printf("Kth (%d) largest after each add:\n", k);
    for (int i = 0; i < 5; i++)
        printf("Add %2d -> %dth largest = %d\n", stream[i], k, add(h, k, stream[i]));
    free(h->heap); free(h);
    return 0;
}
// Output:
// Add  3 -> 3rd largest = 4
// Add  5 -> 3rd largest = 5
// Add 10 -> 3rd largest = 5
// Add  9 -> 3rd largest = 8
// Add  4 -> 3rd largest = 8

