#include <stdio.h>
#define MAX 100

typedef struct {
    int arr[MAX];
    int front, rear, size;
} Deque;

void initDeque(Deque* d) { d->front = MAX/2; d->rear = MAX/2 - 1; d->size = 0; }
int  dequeEmpty(Deque* d) { return d->size == 0; }

void pushFront(Deque* d, int val) {
    if (d->front == 0) { printf("Deque Full (front)\n"); return; }
    d->arr[--d->front] = val; d->size++;
    printf("PushFront(%d)\n", val);
}

void pushRear(Deque* d, int val) {
    if (d->rear == MAX-1) { printf("Deque Full (rear)\n"); return; }
    d->arr[++d->rear] = val; d->size++;
    printf("PushRear(%d)\n", val);
}

int popFront(Deque* d) {
    if (dequeEmpty(d)) { printf("Deque Empty\n"); return -1; }
    d->size--;
    return d->arr[d->front++];
}

int popRear(Deque* d) {
    if (dequeEmpty(d)) { printf("Deque Empty\n"); return -1; }
    d->size--;
    return d->arr[d->rear--];
}

void printDeque(Deque* d) {
    printf("Deque: [Front] ");
    for (int i = d->front; i <= d->rear; i++)
        printf("%d ", d->arr[i]);
    printf("[Rear]\n");
}

int main() {
    Deque d; initDeque(&d);
    pushRear(&d,  10); pushRear(&d,  20);
    pushFront(&d, 5);  pushFront(&d, 1);
    printDeque(&d);
    printf("PopFront: %d\n", popFront(&d));
    printf("PopRear:  %d\n", popRear(&d));
    printDeque(&d);
    return 0;
}
// Output:
// PushRear(10) PushRear(20) PushFront(5) PushFront(1)
// Deque: [Front] 1 5 10 20 [Rear]
// PopFront: 1
// PopRear:  20
// Deque: [Front] 5 10 [Rear]

#include <stdio.h>
#include <stdlib.h>

// Monotonic deque stores indices (decreasing values)
int* maxSlidingWindow(int* nums, int n, int k, int* returnSize) {
    *returnSize = n - k + 1;
    int* result = (int*)malloc(*returnSize * sizeof(int));
    int* deq    = (int*)malloc(n * sizeof(int)); // stores indices
    int  front  = 0, rear = -1;
    int  idx    = 0;

    for (int i = 0; i < n; i++) {
        // Remove elements outside window
        if (front <= rear && deq[front] < i - k + 1) front++;

        // Remove smaller elements from rear (maintain decreasing order)
        while (front <= rear && nums[deq[rear]] <= nums[i]) rear--;

        deq[++rear] = i;

        // Window is fully formed
        if (i >= k - 1) result[idx++] = nums[deq[front]];
    }
    free(deq);
    return result;
}

int main() {
    int nums[] = {1, 3, -1, -3, 5, 3, 6, 7};
    int n = 8, k = 3, returnSize;
    int* res = maxSlidingWindow(nums, n, k, &returnSize);
    printf("Sliding Window Maximums (k=%d): ", k);
    for (int i = 0; i < returnSize; i++) printf("%d ", res[i]);
    printf("\n");
    free(res);
    return 0;
}
// Output: Sliding Window Maximums (k=3): 3 3 5 5 6 7