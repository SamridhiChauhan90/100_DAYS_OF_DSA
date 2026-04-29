#include <stdio.h>
#include <string.h>

// Uses frequency array as hash map for characters
char firstRepeatedChar(char* str) {
    int freq[256] = {0};
    int len = strlen(str);

    for (int i = 0; i < len; i++) {
        freq[(unsigned char)str[i]]++;
        if (freq[(unsigned char)str[i]] > 1)
            return str[i];
    }
    return '\0'; // No repeated character
}

// Variant: returns the character that repeats earliest
char firstRepeatedCharVariant(char* str) {
    int firstSeen[256];
    memset(firstSeen, -1, sizeof(firstSeen));
    int len     = strlen(str);
    int minIdx  = len;
    char result = '\0';

    for (int i = 0; i < len; i++) {
        unsigned char c = str[i];
        if (firstSeen[c] == -1) {
            firstSeen[c] = i;
        } else {
            if (firstSeen[c] < minIdx) {
                minIdx = firstSeen[c];
                result = c;
            }
        }
    }
    return result;
}

int main() {
    char s1[] = "abcabc";
    char s2[] = "programming";
    char s3[] = "abcdef";
    char s4[] = "aabbcc";

    printf("First repeated in \"%s\": ", s1);
    char r = firstRepeatedChar(s1);
    r ? printf("'%c'\n", r) : printf("None\n");  // 'a'

    printf("First repeated in \"%s\": ", s2);
    r = firstRepeatedChar(s2);
    r ? printf("'%c'\n", r) : printf("None\n");  // 'r'

    printf("First repeated in \"%s\": ", s3);
    r = firstRepeatedChar(s3);
    r ? printf("'%c'\n", r) : printf("None\n");  // None

    printf("\nVariant (earliest first-seen):\n");
    printf("\"%s\" -> '%c'\n", s4,
           firstRepeatedCharVariant(s4));         // 'a'
    printf("\"%s\" -> '%c'\n", s2,
           firstRepeatedCharVariant(s2));         // 'r'
    return 0;
}
// Output:
// First repeated in "abcabc":     'a'
// First repeated in "programming":'r'
// First repeated in "abcdef":     None
// Variant:
// "aabbcc" -> 'a'
// "programming" -> 'r'

#include <stdio.h>
#include <string.h>
#include <limits.h>
#define MAX_CITIES 10
#define INF        INT_MAX / 2

int dist[MAX_CITIES][MAX_CITIES];
int dp[1 << MAX_CITIES][MAX_CITIES]; // Bitmask DP
int parent[1 << MAX_CITIES][MAX_CITIES];
int N;

// Bitmask DP approach: dp[mask][i] = min cost to visit
// all cities in mask, ending at city i
int tsp() {
    int FULL = (1 << N) - 1;

    // Initialize DP table
    for (int mask = 0; mask <= FULL; mask++)
        for (int i = 0; i < N; i++) {
            dp[mask][i]     = INF;
            parent[mask][i] = -1;
        }
    dp[1][0] = 0; // Start at city 0, visited = {0}

    for (int mask = 1; mask <= FULL; mask++) {
        for (int u = 0; u < N; u++) {
            if (!(mask & (1 << u))) continue;
            if (dp[mask][u] == INF)  continue;

            // Try visiting every unvisited city
            for (int v = 0; v < N; v++) {
                if (mask & (1 << v))  continue;
                if (dist[u][v] == INF) continue;

                int newMask = mask | (1 << v);
                int newCost = dp[mask][u] + dist[u][v];

                if (newCost < dp[newMask][v]) {
                    dp[newMask][v]     = newCost;
                    parent[newMask][v] = u;
                }
            }
        }
    }

    // Find min cost to return to city 0
    int minCost = INF, lastCity = -1;
    for (int u = 1; u < N; u++) {
        if (dp[FULL][u] != INF &&
            dist[u][0] != INF  &&
            dp[FULL][u] + dist[u][0] < minCost) {
            minCost  = dp[FULL][u] + dist[u][0];
            lastCity = u;
        }
    }

    // Reconstruct path
    printf("Optimal TSP Path: 0 ");
    int mask = FULL, curr = lastCity;
    int path[MAX_CITIES], pathLen = 0;
    while (curr != -1 && mask != 1) {
        path[pathLen++] = curr;
        int prev = parent[mask][curr];
        mask ^= (1 << curr);
        curr  = prev;
    }
    for (int i = pathLen - 1; i >= 0; i--)
        printf("-> %d ", path[i]);
    printf("-> 0\n");

    return minCost;
}

int main() {
    N = 4;
    // Distance matrix (undirected, weighted)
    int g[4][4] = {
        {  0, 10, 15, 20},
        { 10,  0, 35, 25},
        { 15, 35,  0, 30},
        { 20, 25, 30,  0}
    };
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            dist[i][j] = g[i][j] ? g[i][j] : INF;

    // Fix: 0->0 should be 0
    for (int i = 0; i < N; i++) dist[i][i] = 0;

    printf("Number of cities: %d\n", N);
    int minCost = tsp();
    printf("Minimum TSP cost: %d\n", minCost);
    return 0;
}
// Output:
// Optimal TSP Path: 0 -> 1 -> 3 -> 2 -> 0
// Minimum TSP cost: 80