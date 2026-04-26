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

// Recursive BST search
TreeNode* searchBST(TreeNode* root, int val) {
    if (!root || root->val == val) return root;
    if (val < root->val) return searchBST(root->left,  val);
    else                 return searchBST(root->right, val);
}

TreeNode* insertBST(TreeNode* root, int val) {
    if (!root) return newNode(val);
    if (val < root->val) root->left  = insertBST(root->left,  val);
    else                 root->right = insertBST(root->right, val);
    return root;
}

int main() {
    int vals[] = {5, 3, 7, 1, 4, 6, 8};
    TreeNode* root = NULL;
    for (int i = 0; i < 7; i++) root = insertBST(root, vals[i]);

    int targets[] = {4, 9, 7, 0};
    for (int i = 0; i < 4; i++) {
        TreeNode* found = searchBST(root, targets[i]);
        printf("Search %d: %s\n", targets[i], found ? "Found" : "Not Found");
    }
    return 0;
}
// Output:
// Search 4: Found
// Search 9: Not Found
// Search 7: Found
// Search 0: Not Found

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

// Iterative BST search (LeetCode version)
TreeNode* searchBST(TreeNode* root, int val) {
    while (root) {
        if      (val == root->val) return root;
        else if (val <  root->val) root = root->left;
        else                       root = root->right;
    }
    return NULL;
}

void inorder(TreeNode* r) {
    if (!r) return;
    inorder(r->left); printf("%d ", r->val); inorder(r->right);
}

int main() {
    //      4
    //     / \
    //    2   7
    //   / \
    //  1   3
    TreeNode* root       = newNode(4);
    root->left           = newNode(2);
    root->right          = newNode(7);
    root->left->left     = newNode(1);
    root->left->right    = newNode(3);

    TreeNode* res = searchBST(root, 2);
    if (res) {
        printf("Found subtree rooted at %d: ", res->val);
        inorder(res); printf("\n");
    }

    res = searchBST(root, 5);
    printf("Search 5: %s\n", res ? "Found" : "Not Found");
    return 0;
}
// Output:
// Found subtree rooted at 2: 1 2 3
// Search 5: Not Found

