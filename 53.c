#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

TreeNode* newNode(int v) {
    TreeNode* n = (TreeNode*)malloc(sizeof(TreeNode));
    n->val = v; n->left = n->right = NULL; return n;
}

// BFS with horizontal distance (hd) tracking
// hd: root = 0, left child = hd-1, right child = hd+1
typedef struct {
    TreeNode* node;
    int hd; // horizontal distance
} QueueItem;

void verticalOrder(TreeNode* root) {
    if (!root) return;

    // Collect all (node, hd) pairs via BFS
    QueueItem bfsQueue[1000];
    int front = 0, rear = 0;
    bfsQueue[rear++] = (QueueItem){root, 0};

    // Store nodes per hd in a sorted map (simulated with arrays)
    int   hdArr[1000];
    int   valArr[1000];
    int   total = 0;
    int   minHD = 0, maxHD = 0;

    while (front < rear) {
        QueueItem item = bfsQueue[front++];
        TreeNode* curr = item.node;
        int hd         = item.hd;

        hdArr[total]  = hd;
        valArr[total] = curr->val;
        total++;

        if (hd < minHD) minHD = hd;
        if (hd > maxHD) maxHD = hd;

        if (curr->left)
            bfsQueue[rear++] = (QueueItem){curr->left,  hd - 1};
        if (curr->right)
            bfsQueue[rear++] = (QueueItem){curr->right, hd + 1};
    }

    // Print column by column from minHD to maxHD
    printf("Vertical Order Traversal:\n");
    for (int col = minHD; col <= maxHD; col++) {
        printf("Column %2d: ", col);
        for (int i = 0; i < total; i++)
            if (hdArr[i] == col)
                printf("%d ", valArr[i]);
        printf("\n");
    }
}

int main() {
    //          1
    //         / \
    //        2   3
    //       / \ / \
    //      4  5 6  7
    //            \
    //             8
    TreeNode* root              = newNode(1);
    root->left                  = newNode(2);
    root->right                 = newNode(3);
    root->left->left            = newNode(4);
    root->left->right           = newNode(5);
    root->right->left           = newNode(6);
    root->right->right          = newNode(7);
    root->right->left->right    = newNode(8);

    verticalOrder(root);
    return 0;
}
// Output:
// Vertical Order Traversal:
// Column -2: 4
// Column -1: 2
// Column  0: 1 5 6
// Column  1: 3 8
// Column  2: 7


#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

TreeNode* newNode(int v) {
    TreeNode* n = (TreeNode*)malloc(sizeof(TreeNode));
    n->val = v; n->left = n->right = NULL; return n;
}

// Returns 2D array where result[i] = array of values at level i
// *returnSize     = number of levels
// *columnSizes[i] = number of nodes at level i
int** levelOrder(TreeNode* root, int* returnSize, int** columnSizes) {
    *returnSize = 0;
    if (!root) return NULL;

    int**     result   = (int**)malloc(2000 * sizeof(int*));
    int*      colSizes = (int*)malloc(2000  * sizeof(int));
    TreeNode* queue[2000];
    int front = 0, rear = 0;
    queue[rear++] = root;

    while (front < rear) {
        int levelSz = rear - front; // Nodes in current level
        result[*returnSize]   = (int*)malloc(levelSz * sizeof(int));
        colSizes[*returnSize] = levelSz;

        for (int i = 0; i < levelSz; i++) {
            TreeNode* curr = queue[front++];
            result[*returnSize][i] = curr->val;
            if (curr->left)  queue[rear++] = curr->left;
            if (curr->right) queue[rear++] = curr->right;
        }
        (*returnSize)++;
    }
    *columnSizes = colSizes;
    return result;
}

// Pretty printer for the 2D result
void printLevelOrder(int** result, int returnSize, int* colSizes) {
    printf("[\n");
    for (int i = 0; i < returnSize; i++) {
        printf("  Level %d: [", i + 1);
        for (int j = 0; j < colSizes[i]; j++) {
            printf("%d", result[i][j]);
            if (j < colSizes[i] - 1) printf(", ");
        }
        printf("]\n");
    }
    printf("]\n");
}

int main() {
    //         3
    //        / \
    //       9  20
    //          / \
    //         15   7
    TreeNode* root1         = newNode(3);
    root1->left             = newNode(9);
    root1->right            = newNode(20);
    root1->right->left      = newNode(15);
    root1->right->right     = newNode(7);

    printf("Tree 1:\n");
    int returnSize1, *colSizes1;
    int** res1 = levelOrder(root1, &returnSize1, &colSizes1);
    printLevelOrder(res1, returnSize1, colSizes1);

    //         1
    //        / \
    //       2   3
    //      / \ / \
    //     4  5 6  7
    TreeNode* root2         = newNode(1);
    root2->left             = newNode(2);
    root2->right            = newNode(3);
    root2->left->left       = newNode(4);
    root2->left->right      = newNode(5);
    root2->right->left      = newNode(6);
    root2->right->right     = newNode(7);

    printf("\nTree 2:\n");
    int returnSize2, *colSizes2;
    int** res2 = levelOrder(root2, &returnSize2, &colSizes2);
    printLevelOrder(res2, returnSize2, colSizes2);

    // Cleanup
    for (int i = 0; i < returnSize1; i++) free(res1[i]);
    free(res1); free(colSizes1);
    for (int i = 0; i < returnSize2; i++) free(res2[i]);
    free(res2); free(colSizes2);
    return 0;
}
// Output:
// Tree 1:
// [
//   Level 1: [3]
//   Level 2: [9, 20]
//   Level 3: [15, 7]
// ]
//
// Tree 2:
// [
//   Level 1: [1]
//   Level 2: [2, 3]
//   Level 3: [4, 5, 6, 7]
// ]

