#include <stdio.h>
#include <string.h>
#define MAX 10001

// Uses prefix sum + hash map to find largest zero-sum subarray
// Hash map: stores first occurrence index of each prefix sum
typedef struct {
    int key;    // prefix sum value
    int index;  // first occurrence index
} Entry;

#define HASH_SIZE 20003

Entry hashMap[HASH_SIZE];
int   used[HASH_SIZE];

void initMap() {
    memset(used, 0, sizeof(used));
}

int hashKey(int key) {
    return ((key % HASH_SIZE) + HASH_SIZE) % HASH_SIZE;
}

// Returns -2 if key not found, otherwise returns stored index
int getMap(int key) {
    int idx = hashKey(key);
    while (used[idx]) {
        if (hashMap[idx].key == key)
            return hashMap[idx].index;
        idx = (idx + 1) % HASH_SIZE;
    }
    return -2;
}

void putMap(int key, int index) {
    int idx = hashKey(key);
    while (used[idx] && hashMap[idx].key != key)
        idx = (idx + 1) % HASH_SIZE;
    hashMap[idx].key   = key;
    hashMap[idx].index = index;
    used[idx] = 1;
}

int largestZeroSumSubarray(int* arr, int n) {
    initMap();
    putMap(0, -1); // prefix sum 0 seen before index 0

    int prefixSum = 0;
    int maxLen    = 0;
    int startIdx  = -1, endIdx = -1;

    for (int i = 0; i < n; i++) {
        prefixSum += arr[i];

        int prevIdx = getMap(prefixSum);
        if (prevIdx != -2) {
            // Subarray from prevIdx+1 to i has sum 0
            int len = i - prevIdx;
            if (len > maxLen) {
                maxLen   = len;
                startIdx = prevIdx + 1;
                endIdx   = i;
            }
        } else {
            putMap(prefixSum, i);
        }
    }

    if (maxLen == 0) {
        printf("No zero-sum subarray found\n");
        return 0;
    }

    printf("Largest zero-sum subarray: [");
    for (int i = startIdx; i <= endIdx; i++) {
        printf("%d", arr[i]);
        if (i < endIdx) printf(", ");
    }
    printf("] (length %d)\n", maxLen);
    return maxLen;
}

int main() {
    int arr1[] = {15, -2, 2, -8, 1, 7, 10, 23};
    int n1 = 8;
    printf("Array 1: ");
    for (int i = 0; i < n1; i++) printf("%d ", arr1[i]);
    printf("\n");
    largestZeroSumSubarray(arr1, n1);    // [-2,2,-8,1,7] len=5

    printf("\n");
    int arr2[] = {1, 2, -3, 3};
    int n2 = 4;
    printf("Array 2: ");
    for (int i = 0; i < n2; i++) printf("%d ", arr2[i]);
    printf("\n");
    largestZeroSumSubarray(arr2, n2);    // [1,2,-3] len=3

    printf("\n");
    int arr3[] = {1, 2, 3};
    int n3 = 3;
    printf("Array 3: ");
    for (int i = 0; i < n3; i++) printf("%d ", arr3[i]);
    printf("\n");
    largestZeroSumSubarray(arr3, n3);    // None
    return 0;
}
// Output:
// Array 1: 15 -2 2 -8 1 7 10 23
// Largest zero-sum subarray: [-2, 2, -8, 1, 7] (length 5)
//
// Array 2: 1 2 -3 3
// Largest zero-sum subarray: [1, 2, -3] (length 3)
//
// Array 3: 1 2 3
// No zero-sum subarray found
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#define MAXV 100

// BFS coloring: try to 2-color the graph
// If any two adjacent nodes share a color -> not bipartite
bool bfsCheck(int** graph, int* colSize,
              int src, int* color) {
    int queue[MAXV];
    int front = 0, rear = 0;
    color[src] = 0;
    queue[rear++] = src;

    while (front < rear) {
        int v = queue[front++];
        for (int i = 0; i < colSize[v]; i++) {
            int u = graph[v][i];
            if (color[u] == -1) {
                // Assign opposite color
                color[u] = 1 - color[v];
                queue[rear++] = u;
            } else if (color[u] == color[v]) {
                return false; // Same color = not bipartite
            }
        }
    }
    return true;
}

bool isBipartite(int** graph, int n, int* colSize) {
    int color[MAXV];
    memset(color, -1, sizeof(color));

    // Handle disconnected graphs
    for (int i = 0; i < n; i++)
        if (color[i] == -1)
            if (!bfsCheck(graph, colSize, i, color))
                return false;
    return true;
}

int main() {
    // Graph 1: [[1,2,3],[0,2],[0,1,3],[0,2]] - NOT bipartite
    int r0[] = {1,2,3}, r1[] = {0,2},
        r2[] = {0,1,3}, r3[] = {0,2};
    int* g1[4]  = {r0, r1, r2, r3};
    int  cs1[4] = {3, 2, 3, 2};
    printf("Graph 1 Bipartite: %s\n",
           isBipartite(g1, 4, cs1) ? "true" : "false"); // false

    // Graph 2: [[1,3],[0,2],[1,3],[0,2]] - IS bipartite
    int s0[] = {1,3}, s1[] = {0,2},
        s2[] = {1,3}, s3[] = {0,2};
    int* g2[4]  = {s0, s1, s2, s3};
    int  cs2[4] = {2, 2, 2, 2};
    printf("Graph 2 Bipartite: %s\n",
           isBipartite(g2, 4, cs2) ? "true" : "false"); // true
    return 0;
}
// Output:
// Graph 1 Bipartite: false
// Graph 2 Bipartite: true