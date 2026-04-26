#include <stdio.h>
#include <stdlib.h>
#define MAX 100

// Queue using array
int queue[MAX], qFront = 0, qRear = -1, qSize = 0;
void enqueue(int v) { queue[++qRear] = v; qSize++; }
int  dequeue()      { qSize--; return queue[qFront++]; }
int  qEmpty()       { return qSize == 0; }

// Stack using array
int stack[MAX], top = -1;
void push(int v) { stack[++top] = v; }
int  pop()       { return stack[top--]; }
int  sEmpty()    { return top == -1; }

void reverseQueue() {
    // Step 1: Dequeue all into stack
    while (!qEmpty()) push(dequeue());
    // Step 2: Pop all back into queue
    qFront = 0; qRear = -1; qSize = 0;
    while (!sEmpty()) enqueue(pop());
}

void printQueue() {
    printf("Queue: ");
    for (int i = qFront; i <= qRear; i++) printf("%d ", queue[i]);
    printf("\n");
}

int main() {
    for (int i = 1; i <= 5; i++) enqueue(i * 10);
    printf("Before: "); printQueue();
    reverseQueue();
    printf("After:  "); printQueue();
    return 0;
}
// Output:
// Before: 10 20 30 40 50
// After:  50 40 30 20 10
#include <stdio.h>
#include <stdlib.h>
#define MAX 10000

// Max-heap (lower half) + Min-heap (upper half)
int maxHeap[MAX], minHeap[MAX];
int maxSize = 0, minSize = 0;

void maxHeapPush(int val) {
    maxHeap[maxSize++] = val;
    int i = maxSize - 1;
    while (i > 0 && maxHeap[(i-1)/2] < maxHeap[i]) {
        int t = maxHeap[i]; maxHeap[i] = maxHeap[(i-1)/2]; maxHeap[(i-1)/2] = t;
        i = (i-1)/2;
    }
}

int maxHeapPop() {
    int top = maxHeap[0];
    maxHeap[0] = maxHeap[--maxSize];
    int i = 0;
    while (1) {
        int l = 2*i+1, r = 2*i+2, lg = i;
        if (l < maxSize && maxHeap[l] > maxHeap[lg]) lg = l;
        if (r < maxSize && maxHeap[r] > maxHeap[lg]) lg = r;
        if (lg == i) break;
        int t = maxHeap[i]; maxHeap[i] = maxHeap[lg]; maxHeap[lg] = t; i = lg;
    }
    return top;
}

void minHeapPush(int val) {
    minHeap[minSize++] = val;
    int i = minSize - 1;
    while (i > 0 && minHeap[(i-1)/2] > minHeap[i]) {
        int t = minHeap[i]; minHeap[i] = minHeap[(i-1)/2]; minHeap[(i-1)/2] = t;
        i = (i-1)/2;
    }
}

int minHeapPop() {
    int top = minHeap[0];
    minHeap[0] = minHeap[--minSize];
    int i = 0;
    while (1) {
        int l = 2*i+1, r = 2*i+2, sm = i;
        if (l < minSize && minHeap[l] < minHeap[sm]) sm = l;
        if (r < minSize && minHeap[r] < minHeap[sm]) sm = r;
        if (sm == i) break;
        int t = minHeap[i]; minHeap[i] = minHeap[sm]; minHeap[sm] = t; i = sm;
    }
    return top;
}

void addNum(int num) {
    maxHeapPush(num);
    // Balance: all maxHeap elements <= all minHeap elements
    if (minSize > 0 && maxHeap[0] > minHeap[0])
        minHeapPush(maxHeapPop());
    // Balance sizes (maxHeap can have at most 1 extra)
    if (maxSize > minSize + 1) minHeapPush(maxHeapPop());
    if (minSize > maxSize)     maxHeapPush(minHeapPop());
}

double findMedian() {
    if (maxSize > minSize) return maxHeap[0];
    return (maxHeap[0] + minHeap[0]) / 2.0;
}

int main() {
    addNum(1); printf("Median: %.1f\n", findMedian()); // 1.0
    addNum(2); printf("Median: %.1f\n", findMedian()); // 1.5
    addNum(3); printf("Median: %.1f\n", findMedian()); // 2.0
    addNum(4); printf("Median: %.1f\n", findMedian()); // 2.5
    addNum(5); printf("Median: %.1f\n", findMedian()); // 3.0
    return 0;
}
// Output:
// Median: 1.0
// Median: 1.5
// Median: 2.0
// Median: 2.5
// Median: 3.0
