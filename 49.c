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
    if (val < root->val)
        root->left  = insertBST(root->left, val);
    else if (val > root->val)
        root->right = insertBST(root->right, val);
    // Duplicate values are ignored
    return root;
}

void inorder(TreeNode* root) {
    if (!root) return;
    inorder(root->left);
    printf("%d ", root->val);
    inorder(root->right);
}

int main() {
    int vals[] = {5, 3, 7, 1, 4, 6, 8};
    TreeNode* root = NULL;
    for (int i = 0; i < 7; i++)
        root = insertBST(root, vals[i]);

    printf("BST Inorder (sorted): ");
    inorder(root);
    printf("\n");

    root = insertBST(root, 2);
    printf("After inserting 2:    ");
    inorder(root);
    printf("\n");
    return 0;
}
// Output:
// BST Inorder (sorted): 1 3 4 5 6 7 8
// After inserting 2:    1 2 3 4 5 6 7 8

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

// Iterative BST insertion
TreeNode* insertIntoBST(TreeNode* root, int val) {
    TreeNode* newN = newNode(val);
    if (!root) return newN;

    TreeNode* curr = root, *parent = NULL;
    while (curr) {
        parent = curr;
        curr = (val < curr->val) ? curr->left : curr->right;
    }
    if (val < parent->val) parent->left  = newN;
    else                   parent->right = newN;
    return root;
}

void inorder(TreeNode* r) {
    if (!r) return;
    inorder(r->left); printf("%d ", r->val); inorder(r->right);
}

int main() {
    // BST: 4->2->7->1->3
    TreeNode* root       = newNode(4);
    root->left           = newNode(2);
    root->right          = newNode(7);
    root->left->left     = newNode(1);
    root->left->right    = newNode(3);

    printf("Before insert: "); inorder(root); printf("\n");
    root = insertIntoBST(root, 5);
    printf("After insert 5: "); inorder(root); printf("\n");
    return 0;
}
// Output:
// Before insert:  1 2 3 4 7
// After insert 5: 1 2 3 4 5 7
