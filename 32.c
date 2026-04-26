#include <stdio.h>
#define MAX 10

int stack[MAX], top = -1;

void push(int val) {
    if (top == MAX - 1) { printf("Overflow! Cannot push %d\n", val); return; }
    stack[++top] = val;
    printf("Pushed: %d | Stack size: %d\n", val, top + 1);
}

int pop() {
    if (top == -1) { printf("Underflow! Stack is empty\n"); return -1; }
    int val = stack[top--];
    printf("Popped: %d | Stack size: %d\n", val, top + 1);
    return val;
}

void display() {
    if (top == -1) { printf("Stack is empty\n"); return; }
    printf("Stack: ");
    for (int i = 0; i <= top; i++) printf("%d ", stack[i]);
    printf("<- top\n");
}

int main() {
    push(5); push(10); push(15); push(20);
    display();
    pop(); pop();
    display();
    return 0;
}
// Output:
// Pushed: 5  | Stack size: 1
// Pushed: 10 | Stack size: 2
// Pushed: 15 | Stack size: 3
// Pushed: 20 | Stack size: 4
// Stack: 5 10 15 20 <- top
// Popped: 20 | Stack size: 3
// Popped: 15 | Stack size: 2
// Stack: 5 10 <- top
#include <stdio.h>
#include <stdlib.h>
#define MAX 1000

typedef struct {
    int data[MAX];
    int minData[MAX]; // Parallel stack tracking minimums
    int top;
} MinStack;

MinStack* minStackCreate() {
    MinStack* s = (MinStack*)malloc(sizeof(MinStack));
    s->top = -1;
    return s;
}

void minStackPush(MinStack* s, int val) {
    s->top++;
    s->data[s->top] = val;
    if (s->top == 0)
        s->minData[s->top] = val;
    else {
        int prevMin = s->minData[s->top - 1];
        s->minData[s->top] = val < prevMin ? val : prevMin;
    }
}

void minStackPop(MinStack* s) {
    if (s->top >= 0) s->top--;
}

int minStackTop(MinStack* s)    { return s->data[s->top]; }
int minStackGetMin(MinStack* s) { return s->minData[s->top]; }

int main() {
    MinStack* s = minStackCreate();
    minStackPush(s, -2);
    minStackPush(s, 0);
    minStackPush(s, -3);
    printf("Min: %d\n", minStackGetMin(s)); // -3
    minStackPop(s);
    printf("Top: %d\n", minStackTop(s));    //  0
    printf("Min: %d\n", minStackGetMin(s)); // -2
    free(s);
    return 0;
}
// Output:
// Min: -3
// Top: 0
// Min: -2
