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

int height(TreeNode* root) {
    if (!root) return 0;
    int leftH  = height(root->left);
    int rightH = height(root->right);
    return 1 + (leftH > rightH ? leftH : rightH);
}

int main() {
    //        1
    //       / \
    //      2   3
    //     / \
    //    4   5
    //   /
    //  6
    TreeNode* root          = newNode(1);
    root->left              = newNode(2);
    root->right             = newNode(3);
    root->left->left        = newNode(4);
    root->left->right       = newNode(5);
    root->left->left->left  = newNode(6);

    printf("Height of tree: %d\n", height(root)); // 4
    return 0;
}
// Output: Height of tree: 4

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

int maxDepth(TreeNode* root) {
    if (!root) return 0;
    int l = maxDepth(root->left);
    int r = maxDepth(root->right);
    return 1 + (l > r ? l : r);
}

int main() {
    //     3
    //    / \
    //   9  20
    //      / \
    //     15   7
    TreeNode* root       = newNode(3);
    root->left           = newNode(9);
    root->right          = newNode(20);
    root->right->left    = newNode(15);
    root->right->right   = newNode(7);

    printf("Max Depth: %d\n", maxDepth(root)); // 3
    return 0;
}
// Output: Max Depth: 3