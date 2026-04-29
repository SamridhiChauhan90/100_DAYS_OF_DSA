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

// Find index of val in inorder array
int findIndex(int* inorder, int start, int end, int val) {
    for (int i = start; i <= end; i++)
        if (inorder[i] == val) return i;
    return -1;
}

int preIdx = 0; // Global preorder index

TreeNode* buildTree(int* preorder, int* inorder,
                    int inStart, int inEnd) {
    if (inStart > inEnd) return NULL;

    // Next root is always preorder[preIdx]
    TreeNode* root = newNode(preorder[preIdx++]);

    // Find root in inorder — splits left and right subtrees
    int inIdx = findIndex(inorder, inStart, inEnd, root->val);

    // Left subtree has (inIdx - inStart) nodes
    root->left  = buildTree(preorder, inorder, inStart,    inIdx - 1);
    root->right = buildTree(preorder, inorder, inIdx + 1,  inEnd);
    return root;
}

void inorderPrint(TreeNode* root) {
    if (!root) return;
    inorderPrint(root->left);
    printf("%d ", root->val);
    inorderPrint(root->right);
}

int main() {
    int preorder[] = {3, 9, 20, 15, 7};
    int inorder[]  = {9, 3, 15, 20, 7};
    int n = 5;
    preIdx = 0;

    TreeNode* root = buildTree(preorder, inorder, 0, n - 1);
    printf("Inorder verification: ");
    inorderPrint(root);
    printf("\n");
    return 0;
}
// Output: Inorder verification: 9 3 15 20 7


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

int findIdx(int* arr, int start, int end, int val) {
    for (int i = start; i <= end; i++)
        if (arr[i] == val) return i;
    return -1;
}

// preStart/preEnd: current window in preorder
// inStart/inEnd:   current window in inorder
TreeNode* build(int* pre, int preStart, int preEnd,
                int* in,  int inStart,  int inEnd) {
    if (preStart > preEnd || inStart > inEnd) return NULL;

    TreeNode* root = newNode(pre[preStart]);
    int inIdx = findIdx(in, inStart, inEnd, pre[preStart]);
    int leftSize = inIdx - inStart; // Nodes in left subtree

    root->left = build(pre, preStart + 1,
                            preStart + leftSize,
                       in,  inStart,
                            inIdx - 1);

    root->right = build(pre, preStart + leftSize + 1,
                             preEnd,
                        in,  inIdx + 1,
                             inEnd);
    return root;
}

TreeNode* buildTree(int* preorder, int preSize,
                    int* inorder,  int inSize) {
    return build(preorder, 0, preSize - 1,
                 inorder,  0, inSize  - 1);
}

void levelPrint(TreeNode* root) {
    TreeNode* q[100]; int f = 0, r = 0;
    q[r++] = root;
    printf("Level order: ");
    while (f < r) {
        TreeNode* c = q[f++];
        printf("%d ", c->val);
        if (c->left)  q[r++] = c->left;
        if (c->right) q[r++] = c->right;
    }
    printf("\n");
}

int main() {
    int preorder[] = {3, 9, 20, 15, 7};
    int inorder[]  = {9, 3, 15, 20, 7};
    int n = 5;

    TreeNode* root = buildTree(preorder, n, inorder, n);
    levelPrint(root);
    return 0;
}
// Output: Level order: 3 9 20 15 7
