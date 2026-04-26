#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* front;
    Node* rear;
} Queue;

void initQueue(Queue* q) { q->front = q->rear = NULL; }
int  isEmpty(Queue* q)   { return q->front == NULL; }

void enqueue(Queue* q, int val) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = val; newNode->next = NULL;
    if (q->rear) q->rear->next = newNode;
    q->rear = newNode;
    if (!q->front) q->front = newNode;
    printf("Enqueued: %d\n", val);
}

int dequeue(Queue* q) {
    if (isEmpty(q)) { printf("Queue Empty\n"); return -1; }
    Node* temp = q->front;
    int val = temp->data;
    q->front = q->front->next;
    if (!q->front) q->rear = NULL;
    free(temp);
    return val;
}

void printQueue(Queue* q) {
    Node* temp = q->front;
    printf("Queue (front->rear): ");
    while (temp) { printf("%d -> ", temp->data); temp = temp->next; }
    printf("NULL\n");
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
// Enqueued: 10, 20, 30
// Queue: 10 -> 20 -> 30 -> NULL
// Dequeued: 10
// Queue: 20 -> 30 -> NULL
#include <stdio.h>
#include <string.h>

int taskScheduler(char* tasks, int n, int cooldown) {
    int freq[26] = {0};
    int len = strlen(tasks);
    for (int i = 0; i < len; i++) freq[tasks[i] - 'A']++;

    // Find max frequency
    int maxFreq = 0;
    for (int i = 0; i < 26; i++)
        if (freq[i] > maxFreq) maxFreq = freq[i];

    // Count tasks with max frequency
    int maxCount = 0;
    for (int i = 0; i < 26; i++)
        if (freq[i] == maxFreq) maxCount++;

    // Formula: max of (actual tasks) vs (slots needed with cooldown)
    int slots = (maxFreq - 1) * (cooldown + 1) + maxCount;
    return slots > len ? slots : len;
}

int main() {
    char tasks1[] = "AAABBB";
    printf("Tasks: %s, Cooldown: 2\n", tasks1);
    printf("Min intervals: %d\n\n", taskScheduler(tasks1, 6, 2)); // 8

    char tasks2[] = "AAABBBCC";
    printf("Tasks: %s, Cooldown: 2\n", tasks2);
    printf("Min intervals: %d\n",   taskScheduler(tasks2, 8, 2)); // 8
    return 0;
}
// Output:
// Tasks: AAABBB, Cooldown: 2 -> Min intervals: 8
// Tasks: AAABBBCC, Cooldown: 2 -> Min intervals: 8
