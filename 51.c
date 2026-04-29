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

TreeNode* insertBST(TreeNode* root, int val) {
    if (!root) return newNode(val);
    if (val < root->val) root->left  = insertBST(root->left,  val);
    else                 root->right = insertBST(root->right, val);
    return root;
}

// In BST: if both p and q are less than root -> go left
//         if both p and q are greater than root -> go right
//         else root is the LCA
TreeNode* lcaBST(TreeNode* root, int p, int q) {
    if (!root) return NULL;

    // Both nodes are in left subtree
    if (p < root->val && q < root->val)
        return lcaBST(root->left, p, q);

    // Both nodes are in right subtree
    if (p > root->val && q > root->val)
        return lcaBST(root->right, p, q);

    // Nodes are on different sides — root is the LCA
    return root;
}

int main() {
    //         6
    //        / \
    //       2   8
    //      / \ / \
    //     0  4 7  9
    //       / \
    //      3   5
    int vals[] = {6, 2, 8, 0, 4, 7, 9, 3, 5};
    TreeNode* root = NULL;
    for (int i = 0; i < 9; i++)
        root = insertBST(root, vals[i]);

    TreeNode* lca1 = lcaBST(root, 2, 8);
    TreeNode* lca2 = lcaBST(root, 2, 4);
    TreeNode* lca3 = lcaBST(root, 3, 5);

    printf("LCA(2, 8) = %d\n", lca1->val); // 6
    printf("LCA(2, 4) = %d\n", lca2->val); // 2
    printf("LCA(3, 5) = %d\n", lca3->val); // 4
    return 0;
}
// Output:
// LCA(2, 8) = 6
// LCA(2, 4) = 2
// LCA(3, 5) = 4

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

// Iterative version — LeetCode signature uses TreeNode* p and *q
TreeNode* lowestCommonAncestor(TreeNode* root,
                                TreeNode* p,
                                TreeNode* q) {
    while (root) {
        if (p->val < root->val && q->val < root->val)
            root = root->left;          // Both in left subtree
        else if (p->val > root->val && q->val > root->val)
            root = root->right;         // Both in right subtree
        else
            return root;                // Split point = LCA
    }
    return NULL;
}

int main() {
    //         6
    //        / \
    //       2   8
    //      / \ / \
    //     0  4 7  9
    //       / \
    //      3   5
    TreeNode* root              = newNode(6);
    root->left                  = newNode(2);
    root->right                 = newNode(8);
    root->left->left            = newNode(0);
    root->left->right           = newNode(4);
    root->right->left           = newNode(7);
    root->right->right          = newNode(9);
    root->left->right->left     = newNode(3);
    root->left->right->right    = newNode(5);

    TreeNode* p = root->left;               // node 2
    TreeNode* q = root->right;              // node 8
    TreeNode* lca = lowestCommonAncestor(root, p, q);
    printf("LCA(2, 8) = %d\n", lca->val);  // 6

    p = root->left;                         // node 2
    q = root->left->right;                  // node 4
    lca = lowestCommonAncestor(root, p, q);
    printf("LCA(2, 4) = %d\n", lca->val);  // 2
    return 0;
}
// Output:
// LCA(2, 8) = 6
// LCA(2, 4) = 2