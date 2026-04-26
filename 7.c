#include <stdio.h>

int fibonacci(int n) {
    if (n <= 0) return 0;
    if (n == 1) return 1;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main() {
    int n = 10;
    printf("Fibonacci sequence up to %d terms:\n", n);
    for (int i = 0; i < n; i++)
        printf("%d ", fibonacci(i));
    return 0;
}
// Output: 0 1 1 2 3 5 8 13 21 34



#include <stdio.h>

int fib(int n) {
    if (n <= 0) return 0;
    if (n == 1) return 1;
    return fib(n - 1) + fib(n - 2);
}

int main() {
    printf("fib(6)  = %d\n", fib(6));   // 8
    printf("fib(10) = %d\n", fib(10));  // 55
    printf("fib(0)  = %d\n", fib(0));   // 0
    return 0;
}
// Output:
// fib(6)  = 8
// fib(10) = 55
// fib(0)  = 0