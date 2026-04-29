#include <stdio.h>
#include <string.h>
#define MAXV 8

int adj[MAXV][MAXV];
int inDegree[MAXV];
int V;

void kahnTopSort() {
    int queue[MAXV], front = 0, rear = 0;
    int order[MAXV], idx = 0;

    // Enqueue all nodes with in-degree 0
    for (int i = 0; i < V; i++)
        if (inDegree[i] == 0) queue[rear++] = i;

    while (front < rear) {
        int v = queue[front++];
        order[idx++] = v;

        // Reduce in-degree of all neighbours
        for (int i = 0; i < V; i++) {
            if (adj[v][i]) {
                inDegree[i]--;
                if (inDegree[i] == 0) queue[rear++] = i;
            }
        }
    }

    if (idx != V) { printf("Cycle detected!\n"); return; }
    printf("Kahn's Topological Order: ");
    for (int i = 0; i < idx; i++) printf("%d ", order[i]);
    printf("\n");
}

void addEdge(int s, int d) {
    adj[s][d] = 1;
    inDegree[d]++;
}

int main() {
    V = 6;
    memset(adj,      0, sizeof(adj));
    memset(inDegree, 0, sizeof(inDegree));

    addEdge(5,2); addEdge(5,0);
    addEdge(4,0); addEdge(4,1);
    addEdge(2,3); addEdge(3,1);

    kahnTopSort();
    return 0;
}
// Output: Kahn's Topological Order: 4 5 0 2 3 1

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#define MAXC 26

int  adj[MAXC][MAXC];
int  inDegree[MAXC];
bool present[MAXC];

char* alienOrder(char** words, int wordsSize) {
    memset(adj,      0, sizeof(adj));
    memset(inDegree, 0, sizeof(inDegree));
    memset(present,  0, sizeof(present));

    // Mark all characters that appear
    for (int i = 0; i < wordsSize; i++)
        for (int j = 0; words[i][j]; j++)
            present[words[i][j] - 'a'] = true;

    // Compare adjacent words to extract ordering
    for (int i = 0; i < wordsSize - 1; i++) {
        char* w1 = words[i], *w2 = words[i+1];
        int len = strlen(w1) < strlen(w2)
                  ? strlen(w1) : strlen(w2);
        bool found = false;
        for (int j = 0; j < len; j++) {
            if (w1[j] != w2[j]) {
                int u = w1[j]-'a', v = w2[j]-'a';
                if (!adj[u][v]) {
                    adj[u][v] = 1;
                    inDegree[v]++;
                }
                found = true; break;
            }
        }
        // Invalid: prefix word comes after longer word
        if (!found && strlen(w1) > strlen(w2)) return "";
    }

    // Kahn's BFS
    int queue[MAXC], front = 0, rear = 0;
    for (int i = 0; i < MAXC; i++)
        if (present[i] && inDegree[i] == 0)
            queue[rear++] = i;

    static char result[MAXC + 1];
    int idx = 0;
    while (front < rear) {
        int v = queue[front++];
        result[idx++] = 'a' + v;
        for (int i = 0; i < MAXC; i++) {
            if (adj[v][i]) {
                inDegree[i]--;
                if (inDegree[i] == 0 && present[i])
                    queue[rear++] = i;
            }
        }
    }

    int total = 0;
    for (int i = 0; i < MAXC; i++) if (present[i]) total++;
    if (idx != total) return ""; // Cycle detected
    result[idx] = '\0';
    return result;
}

int main() {
    char* words1[] = {"wrt","wrf","er","ett","rftt"};
    printf("Alien Order: %s\n",
           alienOrder(words1, 5)); // "wertf"

    char* words2[] = {"z","x","z"};
    char* res = alienOrder(words2, 3);
    printf("Alien Order: %s\n",
           res[0] ? res : "(invalid - cycle)"); // invalid
    return 0;
}
// Output:
// Alien Order: wertf
// Alien Order: (invalid - cycle)

