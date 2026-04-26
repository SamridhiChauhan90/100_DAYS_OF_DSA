#include <stdio.h>
#include <stdlib.h>
#define MAX 100

typedef struct {
    int arr[MAX];
    int top;
} Stack;

void initStack(Stack* s)      { s->top = -1; }
int  isEmpty(Stack* s)        { return s->top == -1; }
int  isFull(Stack* s)         { return s->top == MAX - 1; }

void push(Stack* s, int val) {
    if (isFull(s)) { printf("Stack Overflow\n"); return; }
    s->arr[++s->top] = val;
}

int pop(Stack* s) {
    if (isEmpty(s)) { printf("Stack Underflow\n"); return -1; }
    return s->arr[s->top--];
}

int peek(Stack* s) {
    if (isEmpty(s)) return -1;
    return s->arr[s->top];
}

void printStack(Stack* s) {
    printf("Stack (top->bottom): ");
    for (int i = s->top; i >= 0; i--)
        printf("%d ", s->arr[i]);
    printf("\n");
}

int main() {
    Stack s;
    initStack(&s);
    push(&s, 10); push(&s, 20); push(&s, 30);
    printStack(&s);
    printf("Peek: %d\n", peek(&s));
    printf("Pop:  %d\n", pop(&s));
    printStack(&s);
    return 0;
}
// Output:
// Stack (top->bottom): 30 20 10
// Peek: 30
// Pop:  30
// Stack (top->bottom): 20 10


#include <stdio.h>
#include <string.h>
#include <stdbool.h>

bool isValid(char* s) {
    int len = strlen(s);
    char stack[len + 1];
    int top = -1;

    for (int i = 0; i < len; i++) {
        char c = s[i];
        if (c == '(' || c == '{' || c == '[') {
            stack[++top] = c;
        } else {
            if (top == -1) return false;
            char prev = stack[top--];
            if (c == ')' && prev != '(') return false;
            if (c == '}' && prev != '{') return false;
            if (c == ']' && prev != '[') return false;
        }
    }
    return top == -1;
}

int main() {
    char s1[] = "()[]{}";
    char s2[] = "(]";
    char s3[] = "{[()]}";
    printf("\"%s\" -> %s\n", s1, isValid(s1) ? "Valid" : "Invalid");
    printf("\"%s\" -> %s\n", s2, isValid(s2) ? "Valid" : "Invalid");
    printf("\"%s\" -> %s\n", s3, isValid(s3) ? "Valid" : "Invalid");
    return 0;
}
// Output:
// "()[]{}" -> Valid
// "(]"     -> Invalid
// "{[()]}" -> Valid
