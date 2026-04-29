#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

TreeNode* newNode(int v) {
    TreeNode* n = (TreeNode*)malloc(sizeof(TreeNode));
    n->val = v; n->left = n->right = NULL; return n;
}

// Check if two subtrees are mirrors of each other
bool isMirror(TreeNode* left, TreeNode* right) {
    if (!left && !right) return true;   // Both NULL
    if (!left || !right) return false;  // One NULL
    return (left->val == right->val)
        && isMirror(left->left,  right->right)
        && isMirror(left->right, right->left);
}

bool isSymmetric(TreeNode* root) {
    if (!root) return true;
    return isMirror(root->left, root->right);
}

int main() {
    //       1
    //      / \
    //     2   2
    //    / \ / \
    //   3  4 4  3
    TreeNode* root1             = newNode(1);
    root1->left                 = newNode(2);
    root1->right                = newNode(2);
    root1->left->left           = newNode(3);
    root1->left->right          = newNode(4);
    root1->right->left          = newNode(4);
    root1->right->right         = newNode(3);
    printf("Tree 1 Symmetric: %s\n",
           isSymmetric(root1) ? "Yes" : "No"); // Yes

    //       1
    //      / \
    //     2   2
    //      \   \
    //       3   3
    TreeNode* root2             = newNode(1);
    root2->left                 = newNode(2);
    root2->right                = newNode(2);
    root2->left->right          = newNode(3);
    root2->right->right         = newNode(3);
    printf("Tree 2 Symmetric: %s\n",
           isSymmetric(root2) ? "Yes" : "No"); // No
    return 0;
}
// Output:
// Tree 1 Symmetric: Yes
// Tree 2 Symmetric: No

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

TreeNode* newNode(int v) {
    TreeNode* n = (TreeNode*)malloc(sizeof(TreeNode));
    n->val = v; n->left = n->right = NULL; return n;
}

// Iterative using queue — check pairs simultaneously
bool isSymmetric(TreeNode* root) {
    if (!root) return true;
    TreeNode* queue[1000];
    int front = 0, rear = 0;

    // Enqueue left and right children as pairs
    queue[rear++] = root->left;
    queue[rear++] = root->right;

    while (front < rear) {
        TreeNode* left  = queue[front++];
        TreeNode* right = queue[front++];

        if (!left && !right) continue;
        if (!left || !right) return false;
        if (left->val != right->val) return false;

        // Enqueue in mirror order
        queue[rear++] = left->left;
        queue[rear++] = right->right;
        queue[rear++] = left->right;
        queue[rear++] = right->left;
    }
    return true;
}

int main() {
    //       1
    //      / \
    //     2   2
    //    / \ / \
    //   3  4 4  3
    TreeNode* root1             = newNode(1);
    root1->left                 = newNode(2);
    root1->right                = newNode(2);
    root1->left->left           = newNode(3);
    root1->left->right          = newNode(4);
    root1->right->left          = newNode(4);
    root1->right->right         = newNode(3);
    printf("Symmetric: %s\n", isSymmetric(root1) ? "true" : "false");

    //     1
    //    / \
    //   2   2
    //    \   \
    //     3   3
    TreeNode* root2             = newNode(1);
    root2->left                 = newNode(2);
    root2->right                = newNode(2);
    root2->left->right          = newNode(3);
    root2->right->right         = newNode(3);
    printf("Symmetric: %s\n", isSymmetric(root2) ? "true" : "false");
    return 0;
}
// Output:
// Symmetric: true
// Symmetric: false