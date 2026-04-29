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

// Helper: find path from root to target node
bool findPath(TreeNode* root, int target, int* path, int* pathLen) {
    if (!root) return false;
    path[(*pathLen)++] = root->val;

    if (root->val == target) return true;

    if (findPath(root->left,  target, path, pathLen)) return true;
    if (findPath(root->right, target, path, pathLen)) return true;

    (*pathLen)--; // Backtrack
    return false;
}

int lcaBinaryTree(TreeNode* root, int p, int q) {
    int pathP[100], pathQ[100];
    int lenP = 0, lenQ = 0;

    findPath(root, p, pathP, &lenP);
    findPath(root, q, pathQ, &lenQ);

    // Find last common node in both paths
    int lca = -1;
    for (int i = 0; i < lenP && i < lenQ; i++) {
        if (pathP[i] == pathQ[i]) lca = pathP[i];
        else break;
    }
    return lca;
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

    printf("LCA(4, 5) = %d\n", lcaBinaryTree(root, 4, 5)); // 2
    printf("LCA(4, 6) = %d\n", lcaBinaryTree(root, 4, 6)); // 1
    printf("LCA(3, 7) = %d\n", lcaBinaryTree(root, 3, 7)); // 3
    printf("LCA(2, 4) = %d\n", lcaBinaryTree(root, 2, 4)); // 2
    return 0;
}
// Output:
// LCA(4, 5) = 2
// LCA(4, 6) = 1
// LCA(3, 7) = 3
// LCA(2, 4) = 2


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

// Key insight:
// - If root matches p or q, root itself is the LCA
// - If p found in left and q in right (or vice versa), root is LCA
// - Otherwise, LCA is whichever subtree returned non-NULL
TreeNode* lowestCommonAncestor(TreeNode* root,
                                TreeNode* p,
                                TreeNode* q) {
    // Base case: empty tree or found one of the nodes
    if (!root || root == p || root == q) return root;

    TreeNode* left  = lowestCommonAncestor(root->left,  p, q);
    TreeNode* right = lowestCommonAncestor(root->right, p, q);

    // p and q are in different subtrees — root is LCA
    if (left && right) return root;

    // Both in same subtree — return the found one
    return left ? left : right;
}

int main() {
    //         3
    //        / \
    //       5   1
    //      / \ / \
    //     6  2 0  8
    //       / \
    //      7   4
    TreeNode* root                  = newNode(3);
    root->left                      = newNode(5);
    root->right                     = newNode(1);
    root->left->left                = newNode(6);
    root->left->right               = newNode(2);
    root->right->left               = newNode(0);
    root->right->right              = newNode(8);
    root->left->right->left         = newNode(7);
    root->left->right->right        = newNode(4);

    // Test 1: LCA of 5 and 1
    TreeNode* lca1 = lowestCommonAncestor(root,
                        root->left,         // node 5
                        root->right);       // node 1
    printf("LCA(5, 1) = %d\n", lca1->val); // 3

    // Test 2: LCA of 5 and 4
    TreeNode* lca2 = lowestCommonAncestor(root,
                        root->left,                         // node 5
                        root->left->right->right);          // node 4
    printf("LCA(5, 4) = %d\n", lca2->val); // 5

    // Test 3: LCA of 6 and 4
    TreeNode* lca3 = lowestCommonAncestor(root,
                        root->left->left,           // node 6
                        root->left->right->right);  // node 4
    printf("LCA(6, 4) = %d\n", lca3->val); // 5
    return 0;
}
// Output:
// LCA(5, 1) = 3
// LCA(5, 4) = 5
// LCA(6, 4) = 5

