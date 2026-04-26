#include <stdio.h>
#include <string.h>
#include <ctype.h>

char stack[100]; int top = -1;

void push(char c) { stack[++top] = c; }
char pop()        { return stack[top--]; }
char peek()       { return stack[top]; }

int precedence(char c) {
    if (c == '^')         return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}

int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

void infixToPostfix(char* infix, char* postfix) {
    int j = 0;
    for (int i = 0; infix[i]; i++) {
        char c = infix[i];
        if (isalnum(c)) {
            postfix[j++] = c;
        } else if (c == '(') {
            push(c);
        } else if (c == ')') {
            while (top != -1 && peek() != '(')
                postfix[j++] = pop();
            pop(); // Remove '('
        } else if (isOperator(c)) {
            while (top != -1 && precedence(peek()) >= precedence(c))
                postfix[j++] = pop();
            push(c);
        }
    }
    while (top != -1) postfix[j++] = pop();
    postfix[j] = '\0';
}

int main() {
    char infix[]   = "a+b*(c-d)/e";
    char postfix[100];
    infixToPostfix(infix, postfix);
    printf("Infix:   %s\n", infix);
    printf("Postfix: %s\n", postfix);
    return 0;
}
// Output:
// Infix:   a+b*(c-d)/e
// Postfix: abcd-*e/+
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int evalRPN(char** tokens, int tokensSize) {
    int stack[tokensSize];
    int top = -1;

    for (int i = 0; i < tokensSize; i++) {
        char* t = tokens[i];
        if (strcmp(t,"+") == 0 || strcmp(t,"-") == 0 ||
            strcmp(t,"*") == 0 || strcmp(t,"/") == 0) {
            int b = stack[top--];
            int a = stack[top--];
            if      (strcmp(t,"+") == 0) stack[++top] = a + b;
            else if (strcmp(t,"-") == 0) stack[++top] = a - b;
            else if (strcmp(t,"*") == 0) stack[++top] = a * b;
            else                         stack[++top] = a / b;
        } else {
            stack[++top] = atoi(t);
        }
    }
    return stack[top];
}

int main() {
    char* tokens[] = {"2","1","+","3","*"};
    int size = 5;
    printf("RPN Result: %d\n", evalRPN(tokens, size)); // (2+1)*3 = 9

    char* tokens2[] = {"4","13","5","/","+"};
    printf("RPN Result: %d\n", evalRPN(tokens2, 5));   // 4+(13/5) = 6
    return 0;
}
// Output:
// RPN Result: 9
// RPN Result: 6

