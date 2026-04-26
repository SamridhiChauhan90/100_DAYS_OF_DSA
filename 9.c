#include <stdio.h>
#include <string.h>

void mirrorCodeName(char* name) {
    int len = strlen(name);
    // Print original + reversed
    printf("%s", name);
    for (int i = len - 1; i >= 0; i--)
        printf("%c", name[i]);
    printf("\n");
}

int main() {
    char name[] = "AGENT";
    mirrorCodeName(name);

    char name2[] = "CODE";
    mirrorCodeName(name2);
    return 0;
}
// Output:
// AGENTNEGGA
// CODEEDOC

#include <stdio.h>

void reverseString(char* s, int sSize) {
    int left = 0, right = sSize - 1;
    while (left < right) {
        char temp = s[left];
        s[left]   = s[right];
        s[right]  = temp;
        left++;
        right--;
    }
}

int main() {
    char s[] = {'h', 'e', 'l', 'l', 'o'};
    int n = 5;
    reverseString(s, n);
    for (int i = 0; i < n; i++)
        printf("%c", s[i]);
    printf("\n");
    return 0;
}
// Output: olleh