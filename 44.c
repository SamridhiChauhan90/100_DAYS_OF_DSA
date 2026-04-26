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

void inorder(TreeNode* r) {
    if (!r) return;
    inorder(r->left); printf("%d ", r->val); inorder(r->right);
}

void preorder(TreeNode* r) {
    if (!r) return;
    printf("%d ", r->val); preorder(r->left); preorder(r->right);
}

void postorder(TreeNode* r) {
    if (!r) return;
    postorder(r->left); postorder(r->right); printf("%d ", r->val);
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

    printf("Inorder   (L-Root-R): "); inorder(root);   printf("\n");
    printf("Preorder  (Root-L-R): "); preorder(root);  printf("\n");
    printf("Postorder (L-R-Root): "); postorder(root); printf("\n");
    return 0;
}
// Output:
// Inorder   (L-Root-R): 4 2 5 1 6 3 7
// Preorder  (Root-L-R): 1 2 4 5 3 6 7
// Postorder (L-R-Root): 4 5 2 6 7 3 1
#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

// Iterative preorder using stack
int* preorderTraversal(TreeNode* root, int* returnSize) {
    int* result = (int*)malloc(200 * sizeof(int));
    TreeNode** stack = (TreeNode**)malloc(200 * sizeof(TreeNode*));
    int top = -1, idx = 0;
    if (root) stack[++top] = root;

    while (top >= 0) {
        TreeNode* curr = stack[top--];
        result[idx++] = curr->val;
        // Push right first so left is processed first
        if (curr->right) stack[++top] = curr->right;
        if (curr->left)  stack[++top] = curr->left;
    }
    *returnSize = idx;
    free(stack);
    return result;
}

TreeNode* newNode(int v) {
    TreeNode* n = (TreeNode*)malloc(sizeof(TreeNode));
    n->val = v; n->left = n->right = NULL; return n;
}

int main() {
    TreeNode* root         = newNode(1);
    root->left             = newNode(2);
    root->right            = newNode(3);
    root->left->left       = newNode(4);
    root->left->right      = newNode(5);

    int returnSize;
    int* res = preorderTraversal(root, &returnSize);
    printf("Preorder: ");
    for (int i = 0; i < returnSize; i++) printf("%d ", res[i]);
    printf("\n");
    free(res);
    return 0;
}
// Output: Preorder: 1 2 4 5 3
