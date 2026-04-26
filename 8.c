#include <stdio.h>

double power(double base, int exp) {
    if (exp == 0) return 1;
    if (exp < 0) return 1.0 / power(base, -exp);
    if (exp % 2 == 0) {
        double half = power(base, exp / 2);
        return half * half; // fast exponentiation
    }
    return base * power(base, exp - 1);
}

int main() {
    printf("2^10  = %.0f\n", power(2, 10));   // 1024
    printf("3^4   = %.0f\n", power(3, 4));    // 81
    printf("2^-3  = %.4f\n", power(2, -3));   // 0.1250
    return 0;
}
// Output:
// 2^10  = 1024
// 3^4   = 81
// 2^-3  = 0.1250

#include <stdio.h>
#include <stdbool.h>

bool isPowerOfTwo(int n) {
    if (n <= 0) return false;
    // A power of 2 has exactly one bit set
    // n & (n-1) clears the lowest set bit
    return (n & (n - 1)) == 0;
}

int main() {
    printf("%d\n", isPowerOfTwo(1));   // 1 (true)  — 2^0
    printf("%d\n", isPowerOfTwo(16));  // 1 (true)  — 2^4
    printf("%d\n", isPowerOfTwo(3));   // 0 (false)
    printf("%d\n", isPowerOfTwo(0));   // 0 (false)
    return 0;
}
// Output: 1 1 0 0