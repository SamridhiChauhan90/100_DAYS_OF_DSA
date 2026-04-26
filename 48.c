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

int countLeaves(TreeNode* root) {
    if (!root) return 0;
    // A leaf has no children
    if (!root->left && !root->right) return 1;
    return countLeaves(root->left) + countLeaves(root->right);
}

int main() {
    //        1
    //       / \
    //      2   3
    //     / \ / \
    //    4  5 6  7
    TreeNode* root         = newNode(1);
    root->left             = newNode(2);
    root->right            = newNode(3);
    root->left->left       = newNode(4);
    root->left->right      = newNode(5);
    root->right->left      = newNode(6);
    root->right->right     = newNode(7);

    printf("Leaf nodes count: %d\n", countLeaves(root)); // 4
    return 0;
}
// Output: Leaf nodes count: 4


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

int sumOfLeftLeaves(TreeNode* root) {
    if (!root) return 0;
    int sum = 0;
    // Check if left child is a leaf
    if (root->left && !root->left->left && !root->left->right)
        sum += root->left->val;
    else
        sum += sumOfLeftLeaves(root->left);
    sum += sumOfLeftLeaves(root->right);
    return sum;
}

int main() {
    //     3
    //    / \
    //   9  20
    //      / \
    //     15   7
    TreeNode* root       = newNode(3);
    root->left           = newNode(9);   // Left leaf
    root->right          = newNode(20);
    root->right->left    = newNode(15);  // Left leaf
    root->right->right   = newNode(7);

    printf("Sum of left leaves: %d\n", sumOfLeftLeaves(root)); // 9 + 15 = 24
    return 0;
}
// Output: Sum of left leaves: 24