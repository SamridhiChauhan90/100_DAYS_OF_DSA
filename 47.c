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

// Iterative height using BFS (count levels)
int heightBFS(TreeNode* root) {
    if (!root) return 0;
    TreeNode* queue[1000];
    int front = 0, rear = 0, height = 0;
    queue[rear++] = root;

    while (front < rear) {
        int levelSize = rear - front;
        height++;
        for (int i = 0; i < levelSize; i++) {
            TreeNode* curr = queue[front++];
            if (curr->left)  queue[rear++] = curr->left;
            if (curr->right) queue[rear++] = curr->right;
        }
    }
    return height;
}

int main() {
    TreeNode* root         = newNode(1);
    root->left             = newNode(2);
    root->right            = newNode(3);
    root->left->left       = newNode(4);
    root->left->right      = newNode(5);
    root->left->left->left = newNode(6);

    printf("Height (BFS): %d\n", heightBFS(root)); // 4
    return 0;
}
// Output: Height (BFS): 4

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

// Iterative using explicit stack (DFS)
int maxDepthIterative(TreeNode* root) {
    if (!root) return 0;
    TreeNode* nodeStack[1000];
    int       depthStack[1000];
    int top = -1, maxDep = 0;

    nodeStack[++top]  = root;
    depthStack[top]   = 1;

    while (top >= 0) {
        TreeNode* node = nodeStack[top];
        int        dep = depthStack[top--];
        if (dep > maxDep) maxDep = dep;
        if (node->right) { nodeStack[++top] = node->right; depthStack[top] = dep + 1; }
        if (node->left)  { nodeStack[++top] = node->left;  depthStack[top] = dep + 1; }
    }
    return maxDep;
}

int main() {
    TreeNode* root       = newNode(3);
    root->left           = newNode(9);
    root->right          = newNode(20);
    root->right->left    = newNode(15);
    root->right->right   = newNode(7);

    printf("Max Depth (Iterative): %d\n", maxDepthIterative(root)); // 3
    return 0;
}
// Output: Max Depth (Iterative): 3