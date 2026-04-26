#include <stdio.h>
#define MAX 5

typedef struct {
    int arr[MAX];
    int front, rear, size;
} CircularQueue;

void initCQ(CircularQueue* q) { q->front = 0; q->rear = -1; q->size = 0; }
int  isCQEmpty(CircularQueue* q) { return q->size == 0; }
int  isCQFull(CircularQueue* q)  { return q->size == MAX; }

void cqEnqueue(CircularQueue* q, int val) {
    if (isCQFull(q)) { printf("Circular Queue Full\n"); return; }
    q->rear = (q->rear + 1) % MAX;
    q->arr[q->rear] = val;
    q->size++;
    printf("Enqueued: %d\n", val);
}

int cqDequeue(CircularQueue* q) {
    if (isCQEmpty(q)) { printf("Circular Queue Empty\n"); return -1; }
    int val = q->arr[q->front];
    q->front = (q->front + 1) % MAX;
    q->size--;
    return val;
}

void printCQ(CircularQueue* q) {
    printf("Circular Queue: ");
    for (int i = 0; i < q->size; i++)
        printf("%d ", q->arr[(q->front + i) % MAX]);
    printf("\n");
}

int main() {
    CircularQueue q; initCQ(&q);
    cqEnqueue(&q, 10); cqEnqueue(&q, 20);
    cqEnqueue(&q, 30); cqEnqueue(&q, 40);
    cqEnqueue(&q, 50); // Full
    cqEnqueue(&q, 60); // Overflow
    printCQ(&q);
    printf("Dequeued: %d\n", cqDequeue(&q));
    cqEnqueue(&q, 60); // Now fits after dequeue
    printCQ(&q);
    return 0;
}
// Output:
// Enqueued: 10 20 30 40 50
// Circular Queue Full
// Circular Queue: 10 20 30 40 50
// Dequeued: 10
// Enqueued: 60
// Circular Queue: 20 30 40 50 60


#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define MAX 1001

typedef struct {
    int arr[MAX];
    int front, rear, size, capacity;
} MyCircularDeque;

MyCircularDeque* myCircularDequeCreate(int k) {
    MyCircularDeque* d = (MyCircularDeque*)malloc(sizeof(MyCircularDeque));
    d->front = 0; d->rear = k - 1;
    d->size = 0; d->capacity = k;
    return d;
}

bool myCircularDequeIsEmpty(MyCircularDeque* d) { return d->size == 0; }
bool myCircularDequeIsFull(MyCircularDeque* d)  { return d->size == d->capacity; }

bool myCircularDequeInsertFront(MyCircularDeque* d, int val) {
    if (myCircularDequeIsFull(d)) return false;
    d->front = (d->front - 1 + d->capacity) % d->capacity;
    d->arr[d->front] = val;
    d->size++;
    return true;
}

bool myCircularDequeInsertLast(MyCircularDeque* d, int val) {
    if (myCircularDequeIsFull(d)) return false;
    d->rear = (d->rear + 1) % d->capacity;
    d->arr[d->rear] = val;
    d->size++;
    return true;
}

bool myCircularDequeDeleteFront(MyCircularDeque* d) {
    if (myCircularDequeIsEmpty(d)) return false;
    d->front = (d->front + 1) % d->capacity;
    d->size--;
    return true;
}

bool myCircularDequeDeleteLast(MyCircularDeque* d) {
    if (myCircularDequeIsEmpty(d)) return false;
    d->rear = (d->rear - 1 + d->capacity) % d->capacity;
    d->size--;
    return true;
}

int myCircularDequeGetFront(MyCircularDeque* d) {
    if (myCircularDequeIsEmpty(d)) return -1;
    return d->arr[d->front];
}

int myCircularDequeGetRear(MyCircularDeque* d) {
    if (myCircularDequeIsEmpty(d)) return -1;
    return d->arr[d->rear];
}

int main() {
    MyCircularDeque* d = myCircularDequeCreate(3);
    printf("%d\n", myCircularDequeInsertLast(d, 1));  // true
    printf("%d\n", myCircularDequeInsertLast(d, 2));  // true
    printf("%d\n", myCircularDequeInsertFront(d, 3)); // true
    printf("%d\n", myCircularDequeInsertFront(d, 4)); // false (full)
    printf("Rear:  %d\n", myCircularDequeGetRear(d)); // 2
    printf("IsFull: %d\n", myCircularDequeIsFull(d)); // 1
    printf("%d\n", myCircularDequeDeleteLast(d));      // true
    printf("%d\n", myCircularDequeInsertFront(d, 4)); // true
    printf("Front: %d\n", myCircularDequeGetFront(d));// 4
    free(d);
    return 0;
}
// Output:
// 1 1 1 0
// Rear: 2 | IsFull: 1
// 1 1
// Front: 4

