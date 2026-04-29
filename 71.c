#include <stdio.h>
#include <string.h>
#define TABLE_SIZE 11  // Prime number for better distribution
#define EMPTY      -1
#define DELETED    -2

typedef struct {
    int keys[TABLE_SIZE];
    int size;
} HashTable;

void initHashTable(HashTable* ht) {
    ht->size = 0;
    for (int i = 0; i < TABLE_SIZE; i++)
        ht->keys[i] = EMPTY;
}

int hashFunction(int key) {
    return key % TABLE_SIZE;
}

// Insert using quadratic probing: h(k,i) = (h(k) + i^2) % TABLE_SIZE
int insert(HashTable* ht, int key) {
    if (ht->size == TABLE_SIZE) {
        printf("Hash table is full!\n");
        return -1;
    }
    int idx = hashFunction(key);
    for (int i = 0; i < TABLE_SIZE; i++) {
        int probe = (idx + i * i) % TABLE_SIZE;
        if (ht->keys[probe] == EMPTY ||
            ht->keys[probe] == DELETED) {
            ht->keys[probe] = key;
            ht->size++;
            printf("Inserted %d at index %d\n", key, probe);
            return probe;
        }
    }
    printf("Insertion failed for key %d\n", key);
    return -1;
}

// Search returns index or -1 if not found
int search(HashTable* ht, int key) {
    int idx = hashFunction(key);
    for (int i = 0; i < TABLE_SIZE; i++) {
        int probe = (idx + i * i) % TABLE_SIZE;
        if (ht->keys[probe] == EMPTY)   return -1;
        if (ht->keys[probe] == key)     return probe;
    }
    return -1;
}

// Delete marks slot as DELETED (lazy deletion)
int delete(HashTable* ht, int key) {
    int idx = search(ht, key);
    if (idx == -1) { printf("Key %d not found\n", key); return -1; }
    ht->keys[idx] = DELETED;
    ht->size--;
    printf("Deleted %d from index %d\n", key, idx);
    return idx;
}

void printTable(HashTable* ht) {
    printf("\nHash Table (Quadratic Probing):\n");
    printf("%-6s %-10s\n", "Index", "Value");
    printf("------------------\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        if      (ht->keys[i] == EMPTY)   printf("%-6d EMPTY\n",   i);
        else if (ht->keys[i] == DELETED) printf("%-6d DELETED\n", i);
        else                             printf("%-6d %d\n", i, ht->keys[i]);
    }
}

int main() {
    HashTable ht;
    initHashTable(&ht);

    int keys[] = {10, 21, 32, 43, 54, 65};
    printf("=== Insertions ===\n");
    for (int i = 0; i < 6; i++) insert(&ht, keys[i]);
    printTable(&ht);

    printf("\n=== Search ===\n");
    int idx = search(&ht, 32);
    printf("Search 32: %s (index %d)\n",
           idx != -1 ? "Found" : "Not Found", idx);

    printf("\n=== Delete ===\n");
    delete(&ht, 21);
    printTable(&ht);

    printf("\n=== Search after delete ===\n");
    idx = search(&ht, 21);
    printf("Search 21: %s\n", idx != -1 ? "Found" : "Not Found");
    return 0;
}
// Output:
// Inserted 10 at index 10
// Inserted 21 at index 10 (quadratic probed to next slot)
// ...Hash Table shows filled slots with probing


#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define MAX_POINTS 1001
#define INF        0x7fffffff

// Prim's Algorithm: grow MST greedily
// Manhattan distance = |x1-x2| + |y1-y2|
int minCostConnectPoints(int** points, int pointsSize,
                         int* colSize) {
    int n = pointsSize;
    int minDist[MAX_POINTS]; // Min distance to MST
    int inMST[MAX_POINTS];
    for (int i = 0; i < n; i++) {
        minDist[i] = INF;
        inMST[i]   = 0;
    }
    minDist[0] = 0;
    int totalCost = 0;

    for (int iter = 0; iter < n; iter++) {
        // Pick vertex with minimum distance not yet in MST
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!inMST[i] && (u == -1 || minDist[i] < minDist[u]))
                u = i;

        inMST[u]    = 1;
        totalCost  += minDist[u];

        // Update distances of remaining vertices
        for (int v = 0; v < n; v++) {
            if (!inMST[v]) {
                int dist = abs(points[u][0] - points[v][0])
                         + abs(points[u][1] - points[v][1]);
                if (dist < minDist[v]) minDist[v] = dist;
            }
        }
    }
    return totalCost;
}

int main() {
    // Points: [[0,0],[2,2],[3,10],[5,2],[7,0]]
    int p0[] = {0,0}, p1[] = {2,2}, p2[] = {3,10},
        p3[] = {5,2}, p4[] = {7,0};
    int* pts[5] = {p0, p1, p2, p3, p4};
    int cs[5]   = {2,2,2,2,2};

    printf("Min cost to connect all points: %d\n",
           minCostConnectPoints(pts, 5, cs)); // 20

    // Points: [[3,12],[-2,5],[-4,1]]
    int q0[] = {3,12}, q1[] = {-2,5}, q2[] = {-4,1};
    int* pts2[3] = {q0, q1, q2};
    int cs2[3]   = {2,2,2};

    printf("Min cost to connect all points: %d\n",
           minCostConnectPoints(pts2, 3, cs2)); // 18
    return 0;
}
// Output:
// Min cost to connect all points: 20
// Min cost to connect all points: 18
