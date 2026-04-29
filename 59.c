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

int postIdx; // Starts at last index, decrements

// Postorder: last element = root; build RIGHT subtree first
TreeNode* buildFromPost(int* post, int* in,
                        int inStart, int inEnd) {
    if (inStart > inEnd) return NULL;

    TreeNode* root = newNode(post[postIdx--]);
    int inIdx = findIdx(in, inStart, inEnd, root->val);

    // Build RIGHT first (postorder reads right before left when reversed)
    root->right = buildFromPost(post, in, inIdx + 1, inEnd);
    root->left  = buildFromPost(post, in, inStart,   inIdx - 1);
    return root;
}

void inorderPrint(TreeNode* root) {
    if (!root) return;
    inorderPrint(root->left);
    printf("%d ", root->val);
    inorderPrint(root->right);
}

int main() {
    int inorder[]   = {9, 3, 15, 20, 7};
    int postorder[] = {9, 15, 7, 20, 3};
    int n = 5;
    postIdx = n - 1;

    TreeNode* root = buildFromPost(postorder, inorder, 0, n - 1);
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

int findIdx(int* arr, int s, int e, int val) {
    for (int i = s; i <= e; i++) if (arr[i] == val) return i;
    return -1;
}

TreeNode* build(int* post, int postStart, int postEnd,
                int* in,   int inStart,   int inEnd) {
    if (postStart > postEnd || inStart > inEnd) return NULL;

    // Last element of postorder window is the root
    TreeNode* root = newNode(post[postEnd]);
    int inIdx      = findIdx(in, inStart, inEnd, post[postEnd]);
    int leftSize   = inIdx - inStart;

    root->left  = build(post, postStart,
                              postStart + leftSize - 1,
                        in,   inStart,
                              inIdx - 1);

    root->right = build(post, postStart + leftSize,
                              postEnd - 1,
                        in,   inIdx + 1,
                              inEnd);
    return root;
}

TreeNode* buildTree(int* inorder,   int inSize,
                    int* postorder, int postSize) {
    return build(postorder, 0, postSize - 1,
                 inorder,   0, inSize   - 1);
}

void preorderPrint(TreeNode* r) {
    if (!r) return;
    printf("%d ", r->val);
    preorderPrint(r->left);
    preorderPrint(r->right);
}

int main() {
    int inorder[]   = {9, 3, 15, 20, 7};
    int postorder[] = {9, 15, 7, 20, 3};
    int n = 5;

    TreeNode* root = buildTree(inorder, n, postorder, n);
    printf("Preorder: ");
    preorderPrint(root);
    printf("\n");
    return 0;
}
// Output: Preorder: 3 9 20 15 7