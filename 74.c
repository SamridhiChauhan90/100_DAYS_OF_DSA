#include <stdio.h>
#include <string.h>
#define MAX_CANDIDATES 50
#define MAX_NAME_LEN   30

typedef struct {
    char name[MAX_NAME_LEN];
    int  votes;
} Candidate;

// Hash function for candidate name
int hashName(char* name, int tableSize) {
    int hash = 0;
    for (int i = 0; name[i]; i++)
        hash = (hash * 31 + name[i]) % tableSize;
    return hash;
}

void findWinner(char votes[][MAX_NAME_LEN], int n) {
    Candidate table[MAX_CANDIDATES];
    int        tableSize = MAX_CANDIDATES;
    memset(table, 0, sizeof(table));

    // Count votes using hash-based frequency map
    for (int i = 0; i < n; i++) {
        int idx = hashName(votes[i], tableSize);
        // Linear probe for collision resolution
        while (table[idx].name[0] != '\0' &&
               strcmp(table[idx].name, votes[i]) != 0)
            idx = (idx + 1) % tableSize;

        if (table[idx].name[0] == '\0')
            strcpy(table[idx].name, votes[i]);
        table[idx].votes++;
    }

    // Find winner (most votes; tie -> last candidate alphabetically)
    int   maxVotes  = 0;
    char  winner[MAX_NAME_LEN] = "";

    printf("Vote Tally:\n");
    for (int i = 0; i < tableSize; i++) {
        if (table[i].name[0] == '\0') continue;
        printf("  %-15s : %d votes\n",
               table[i].name, table[i].votes);
        if (table[i].votes > maxVotes ||
           (table[i].votes == maxVotes &&
            strcmp(table[i].name, winner) > 0)) {
            maxVotes = table[i].votes;
            strcpy(winner, table[i].name);
        }
    }
    printf("Winner: %s with %d votes\n", winner, maxVotes);
}

int main() {
    char votes1[][MAX_NAME_LEN] = {
        "Alice","Bob","Alice","Charlie",
        "Bob","Alice","Charlie","Bob","Alice"
    };
    printf("=== Election 1 ===\n");
    findWinner(votes1, 9);

    char votes2[][MAX_NAME_LEN] = {
        "John","Johnny","Jack","John",
        "Jack","John","Johnny","Johnny"
    };
    printf("\n=== Election 2 ===\n");
    findWinner(votes2, 8);
    return 0;
}
// Output:
// === Election 1 ===
// Alice   : 4 votes
// Bob     : 3 votes
// Charlie : 2 votes
// Winner: Alice with 4 votes
//
// === Election 2 ===
// John    : 3 votes
// Johnny  : 3 votes
// Jack    : 2 votes
// Winner: Johnny with 3 votes (tie -> alphabetically later)

#include <stdio.h>
#define MAX 2001

int parent[MAX];
int rnk[MAX];

void initUF(int n) {
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        rnk[i]    = 0;
    }
}

int find(int x) {
    if (parent[x] != x) parent[x] = find(parent[x]);
    return parent[x];
}

// Returns 1 if merged (different components), 0 if same
int unite(int x, int y) {
    int px = find(x), py = find(y);
    if (px == py) return 0;
    if      (rnk[px] < rnk[py]) parent[px] = py;
    else if (rnk[px] > rnk[py]) parent[py] = px;
    else { parent[py] = px; rnk[px]++; }
    return 1;
}

int countComponents(int n, int** edges,
                    int edgesSize, int* colSize) {
    initUF(n);
    int components = n;

    for (int i = 0; i < edgesSize; i++)
        if (unite(edges[i][0], edges[i][1]))
            components--; // Merging reduces component count

    return components;
}

int main() {
    // n=5, edges=[[0,1],[1,2],[3,4]]
    int e1[3][2] = {{0,1},{1,2},{3,4}};
    int* edges1[3] = {e1[0], e1[1], e1[2]};
    int cs1[3] = {2,2,2};
    printf("Components (n=5): %d\n",
           countComponents(5, edges1, 3, cs1)); // 2

    // n=5, edges=[[0,1],[1,2],[2,3],[3,4]]
    int e2[4][2] = {{0,1},{1,2},{2,3},{3,4}};
    int* edges2[4] = {e2[0],e2[1],e2[2],e2[3]};
    int cs2[4] = {2,2,2,2};
    printf("Components (n=5): %d\n",
           countComponents(5, edges2, 4, cs2)); // 1
    return 0;
}
// Output:
// Components (n=5): 2
// Components (n=5): 1