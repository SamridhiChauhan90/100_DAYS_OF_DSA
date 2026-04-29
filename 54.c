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

void zigzagTraversal(TreeNode* root) {
    if (!root) return;
    TreeNode* queue[1000];
    int front = 0, rear = 0;
    queue[rear++] = root;
    int leftToRight = 1; // Direction flag

    while (front < rear) {
        int levelSz = rear - front;
        int* level  = (int*)malloc(levelSz * sizeof(int));

        for (int i = 0; i < levelSz; i++) {
            TreeNode* curr = queue[front++];
            // Fill level array based on direction
            int idx = leftToRight ? i : (levelSz - 1 - i);
            level[idx] = curr->val;
            if (curr->left)  queue[rear++] = curr->left;
            if (curr->right) queue[rear++] = curr->right;
        }
        printf("Level: ");
        for (int i = 0; i < levelSz; i++) printf("%d ", level[i]);
        printf("\n");
        free(level);
        leftToRight = !leftToRight; // Flip direction
    }
}

int main() {
    //         1
    //        / \
    //       2   3
    //      / \ / \
    //     4  5 6  7
    TreeNode* root          = newNode(1);
    root->left              = newNode(2);
    root->right             = newNode(3);
    root->left->left        = newNode(4);
    root->left->right       = newNode(5);
    root->right->left       = newNode(6);
    root->right->right      = newNode(7);

    printf("Zigzag Traversal:\n");
    zigzagTraversal(root);
    return 0;
}
// Output:
// Level: 1          (left  → right)
// Level: 3 2        (right → left)
// Level: 4 5 6 7    (left  → right)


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

// Returns 2D array; columnSizes[i] = nodes at level i
int** zigzagLevelOrder(TreeNode* root, int* returnSize,
                       int** columnSizes) {
    *returnSize = 0;
    if (!root) return NULL;

    int**     result   = (int**)malloc(2000 * sizeof(int*));
    int*      colSizes = (int*)malloc(2000  * sizeof(int));
    TreeNode* queue[2000];
    int front = 0, rear = 0;
    int leftToRight = 1;
    queue[rear++] = root;

    while (front < rear) {
        int levelSz = rear - front;
        result[*returnSize]   = (int*)malloc(levelSz * sizeof(int));
        colSizes[*returnSize] = levelSz;

        for (int i = 0; i < levelSz; i++) {
            TreeNode* curr = queue[front++];
            // Place value at correct index based on direction
            int idx = leftToRight ? i : (levelSz - 1 - i);
            result[*returnSize][idx] = curr->val;
            if (curr->left)  queue[rear++] = curr->left;
            if (curr->right) queue[rear++] = curr->right;
        }
        (*returnSize)++;
        leftToRight = !leftToRight;
    }
    *columnSizes = colSizes;
    return result;
}

int main() {
    //         3
    //        / \
    //       9  20
    //          / \
    //         15   7
    TreeNode* root       = newNode(3);
    root->left           = newNode(9);
    root->right          = newNode(20);
    root->right->left    = newNode(15);
    root->right->right   = newNode(7);

    int returnSize, *colSizes;
    int** res = zigzagLevelOrder(root, &returnSize, &colSizes);

    printf("Zigzag Level Order:\n[[");
    for (int i = 0; i < returnSize; i++) {
        for (int j = 0; j < colSizes[i]; j++) {
            printf("%d", res[i][j]);
            if (j < colSizes[i] - 1) printf(",");
        }
        if (i < returnSize - 1) printf("],[");
        free(res[i]);
    }
    printf("]]\n");
    free(res); free(colSizes);
    return 0;
}
// Output: [[3],[20,9],[15,7]]