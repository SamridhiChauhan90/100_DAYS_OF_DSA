#include <stdio.h>
#include <string.h>

// Two-pass approach using frequency array
char firstNonRepeating(char* str) {
    int freq[256] = {0};
    int len = strlen(str);

    // First pass: count frequencies
    for (int i = 0; i < len; i++)
        freq[(unsigned char)str[i]]++;

    // Second pass: find first with frequency 1
    for (int i = 0; i < len; i++)
        if (freq[(unsigned char)str[i]] == 1)
            return str[i];

    return '\0'; // All characters repeat
}

// LeetCode variant: return index (-1 if none)
int firstUniqueCharIndex(char* s) {
    int freq[26] = {0};
    int len = strlen(s);
    for (int i = 0; i < len; i++) freq[s[i]-'a']++;
    for (int i = 0; i < len; i++)
        if (freq[s[i]-'a'] == 1) return i;
    return -1;
}

int main() {
    char s1[] = "geeksforgeeks";
    char s2[] = "racecar";
    char s3[] = "aabbcc";
    char s4[] = "leetcode";

    printf("First non-repeating in \"%s\": ", s1);
    char r = firstNonRepeating(s1);
    r ? printf("'%c'\n", r) : printf("None\n");  // 'f'

    printf("First non-repeating in \"%s\": ", s2);
    r = firstNonRepeating(s2);
    r ? printf("'%c'\n", r) : printf("None\n");  // 'e'

    printf("First non-repeating in \"%s\": ", s3);
    r = firstNonRepeating(s3);
    r ? printf("'%c'\n", r) : printf("None\n");  // None

    printf("\nLeetCode variant (return index):\n");
    printf("\"%s\" -> index %d\n", s4,
           firstUniqueCharIndex(s4));              // 0
    printf("\"%s\" -> index %d\n", "loveleetcode",
           firstUniqueCharIndex("loveleetcode"));  // 2
    return 0;
}
// Output:
// First non-repeating in "geeksforgeeks": 'f'
// First non-repeating in "racecar":       'e'
// First non-repeating in "aabbcc":        None
// LeetCode variant:
// "leetcode"     -> index 0
// "loveleetcode" -> index 2

#include <stdio.h>
#define MAX 1001

// Union-Find (Disjoint Set Union)
int parent[MAX];
int rank[MAX];

void initUF(int n) {
    for (int i = 0; i <= n; i++) {
        parent[i] = i;
        rank[i]   = 0;
    }
}

// Path compression
int find(int x) {
    if (parent[x] != x)
        parent[x] = find(parent[x]);
    return parent[x];
}

// Union by rank; returns false if already connected (cycle!)
int unionFind(int x, int y) {
    int px = find(x), py = find(y);
    if (px == py) return 0; // Already in same component

    if (rank[px] < rank[py])      parent[px] = py;
    else if (rank[px] > rank[py]) parent[py] = px;
    else { parent[py] = px; rank[px]++; }
    return 1;
}

// Returns the redundant edge that creates a cycle
int* findRedundantConnection(int** edges, int edgesSize,
                             int* colSize,
                             int* returnSize) {
    int n = edgesSize;
    initUF(n);
    *returnSize = 2;

    for (int i = 0; i < edgesSize; i++) {
        int u = edges[i][0], v = edges[i][1];
        if (!unionFind(u, v))
            return edges[i]; // This edge creates a cycle
    }
    return NULL;
}

int main() {
    // edges = [[1,2],[1,3],[2,3]] -> [2,3]
    int e1[3][2] = {{1,2},{1,3},{2,3}};
    int* edges1[3] = {e1[0], e1[1], e1[2]};
    int cs1[3] = {2,2,2}, rs1;
    int* res1 = findRedundantConnection(edges1, 3, cs1, &rs1);
    printf("Redundant edge: [%d, %d]\n", res1[0], res1[1]);

    // edges = [[1,2],[2,3],[3,4],[1,4],[1,5]] -> [1,4]
    int e2[5][2] = {{1,2},{2,3},{3,4},{1,4},{1,5}};
    int* edges2[5] = {e2[0],e2[1],e2[2],e2[3],e2[4]};
    int cs2[5] = {2,2,2,2,2}, rs2;
    int* res2 = findRedundantConnection(edges2, 5, cs2, &rs2);
    printf("Redundant edge: [%d, %d]\n", res2[0], res2[1]);
    return 0;
}
// Output:
// Redundant edge: [2, 3]
// Redundant edge: [1, 4]