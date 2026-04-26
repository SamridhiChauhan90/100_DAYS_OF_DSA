#include <stdio.h>
#include <ctype.h>

int stack[100]; int top = -1;

void push(int v) { stack[++top] = v; }
int  pop()       { return stack[top--]; }

int evaluatePostfix(char* exp) {
    for (int i = 0; exp[i]; i++) {
        char c = exp[i];
        if (isdigit(c)) {
            push(c - '0'); // Convert char digit to int
        } else {
            int b = pop(), a = pop();
            if      (c == '+') push(a + b);
            else if (c == '-') push(a - b);
            else if (c == '*') push(a * b);
            else if (c == '/') push(a / b);
        }
    }
    return pop();
}

int main() {
    char exp1[] = "23+5*";   // (2+3)*5 = 25
    char exp2[] = "53+82-*"; // (5+3)*(8-2) = 48
    printf("Postfix \"%s\" = %d\n", exp1, evaluatePostfix(exp1));
    printf("Postfix \"%s\" = %d\n", exp2, evaluatePostfix(exp2));
    return 0;
}
// Output:
// Postfix "23+5*"   = 25
// Postfix "53+82-*" = 48


#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

int calculate(char* s) {
    int len = strlen(s);
    int* stack = (int*)malloc(len * sizeof(int));
    int top = -1;
    int num = 0;
    char op = '+'; // Start with implicit '+'

    for (int i = 0; i < len; i++) {
        char c = s[i];
        if (isdigit(c)) num = num * 10 + (c - '0');

        if ((!isdigit(c) && c != ' ') || i == len - 1) {
            if      (op == '+') stack[++top] =  num;
            else if (op == '-') stack[++top] = -num;
            else if (op == '*') stack[top]  *= num;
            else if (op == '/') stack[top]  /= num;
            op = c;
            num = 0;
        }
    }
    int result = 0;
    for (int i = 0; i <= top; i++) result += stack[i];
    free(stack);
    return result;
}

int main() {
    char s1[] = "3+2*2";
    char s2[] = " 3/2 ";
    char s3[] = "14-3/2";
    printf("\"%s\" = %d\n", s1, calculate(s1)); // 7
    printf("\"%s\" = %d\n", s2, calculate(s2)); // 1
    printf("\"%s\" = %d\n", s3, calculate(s3)); // 13
    return 0;
}
// Output:
// "3+2*2"   = 7
// " 3/2 "   = 1
// "14-3/2"  = 13