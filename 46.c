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

void levelOrder(TreeNode* root) {
    if (!root) return;
    TreeNode* queue[100];
    int front = 0, rear = 0;
    queue[rear++] = root;

    while (front < rear) {
        int levelSize = rear - front;
        printf("Level: ");
        for (int i = 0; i < levelSize; i++) {
            TreeNode* curr = queue[front++];
            printf("%d ", curr->val);
            if (curr->left)  queue[rear++] = curr->left;
            if (curr->right) queue[rear++] = curr->right;
        }
        printf("\n");
    }
}

int main() {
    //        1
    //       / \
    //      2   3
    //     / \ / \
    //    4  5 6  7
    TreeNode* root          = newNode(1);
    root->left              = newNode(2);
    root->right             = newNode(3);
    root->left->left        = newNode(4);
    root->left->right       = newNode(5);
    root->right->left       = newNode(6);
    root->right->right      = newNode(7);

    printf("Level Order:\n");
    levelOrder(root);
    return 0;
}
// Output:
// Level: 1
// Level: 2 3
// Level: 4 5 6 7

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

// Returns 2D array; levelSizes[i] = count of nodes at level i
int** levelOrderTraversal(TreeNode* root, int* returnSize,
                          int** columnSizes) {
    if (!root) { *returnSize = 0; return NULL; }

    int**       result     = (int**)malloc(1000 * sizeof(int*));
    int*        colSizes   = (int*)malloc(1000 * sizeof(int));
    TreeNode*   queue[1000];
    int front = 0, rear = 0, level = 0;
    queue[rear++] = root;

    while (front < rear) {
        int sz = rear - front;
        result[level]   = (int*)malloc(sz * sizeof(int));
        colSizes[level] = sz;
        for (int i = 0; i < sz; i++) {
            TreeNode* curr = queue[front++];
            result[level][i] = curr->val;
            if (curr->left)  queue[rear++] = curr->left;
            if (curr->right) queue[rear++] = curr->right;
        }
        level++;
    }
    *returnSize  = level;
    *columnSizes = colSizes;
    return result;
}

int main() {
    TreeNode* root          = newNode(3);
    root->left              = newNode(9);
    root->right             = newNode(20);
    root->right->left       = newNode(15);
    root->right->right      = newNode(7);

    int returnSize, *colSizes;
    int** res = levelOrderTraversal(root, &returnSize, &colSizes);

    printf("Level Order (LeetCode format):\n[[");
    for (int i = 0; i < returnSize; i++) {
        for (int j = 0; j < colSizes[i]; j++) {
            printf("%d", res[i][j]);
            if (j < colSizes[i]-1) printf(",");
        }
        if (i < returnSize-1) printf("],[");
    }
    printf("]]\n");
    return 0;
}
// Output: [[3],[9,20],[15,7]]