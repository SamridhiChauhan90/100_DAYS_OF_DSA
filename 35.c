#include <stdio.h>
#define MAX 100

typedef struct {
    int arr[MAX];
    int front, rear, size;
} Queue;

void initQueue(Queue* q) { q->front = 0; q->rear = -1; q->size = 0; }
int  isEmpty(Queue* q)   { return q->size == 0; }
int  isFull(Queue* q)    { return q->size == MAX; }

void enqueue(Queue* q, int val) {
    if (isFull(q)) { printf("Queue Full\n"); return; }
    q->rear = (q->rear + 1) % MAX;
    q->arr[q->rear] = val;
    q->size++;
}

int dequeue(Queue* q) {
    if (isEmpty(q)) { printf("Queue Empty\n"); return -1; }
    int val = q->arr[q->front];
    q->front = (q->front + 1) % MAX;
    q->size--;
    return val;
}

void printQueue(Queue* q) {
    printf("Queue (front->rear): ");
    for (int i = 0; i < q->size; i++)
        printf("%d ", q->arr[(q->front + i) % MAX]);
    printf("\n");
}

int main() {
    Queue q; initQueue(&q);
    enqueue(&q, 10); enqueue(&q, 20); enqueue(&q, 30);
    printQueue(&q);
    printf("Dequeued: %d\n", dequeue(&q));
    printQueue(&q);
    return 0;
}
// Output:
// Queue (front->rear): 10 20 30
// Dequeued: 10
// Queue (front->rear): 20 30

#include <stdio.h>
#include <stdlib.h>
#define MAX 100

typedef struct {
    int s1[MAX], s2[MAX]; // s1=inbox, s2=outbox
    int top1, top2;
} MyQueue;

MyQueue* myQueueCreate() {
    MyQueue* q = (MyQueue*)malloc(sizeof(MyQueue));
    q->top1 = -1; q->top2 = -1;
    return q;
}

void myQueuePush(MyQueue* q, int x) {
    q->s1[++q->top1] = x;
}

int myQueuePop(MyQueue* q) {
    if (q->top2 == -1)
        while (q->top1 >= 0)
            q->s2[++q->top2] = q->s1[q->top1--];
    return q->s2[q->top2--];
}

int myQueuePeek(MyQueue* q) {
    if (q->top2 == -1)
        while (q->top1 >= 0)
            q->s2[++q->top2] = q->s1[q->top1--];
    return q->s2[q->top2];
}

int myQueueEmpty(MyQueue* q) { return q->top1 == -1 && q->top2 == -1; }

int main() {
    MyQueue* q = myQueueCreate();
    myQueuePush(q, 1);
    myQueuePush(q, 2);
    myQueuePush(q, 3);
    printf("Peek: %d\n", myQueuePeek(q)); // 1
    printf("Pop:  %d\n", myQueuePop(q));  // 1
    printf("Pop:  %d\n", myQueuePop(q));  // 2
    printf("Empty: %s\n", myQueueEmpty(q) ? "Yes" : "No");
    free(q);
    return 0;
}
// Output:
// Peek: 1
// Pop:  1
// Pop:  2
// Empty: No

