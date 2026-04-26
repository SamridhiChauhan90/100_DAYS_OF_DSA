#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

TreeNode* newNode(int val) {
    TreeNode* n = (TreeNode*)malloc(sizeof(TreeNode));
    n->val = val; n->left = n->right = NULL;
    return n;
}

// Build tree from level-order array (-1 = NULL)
TreeNode* buildTree(int* arr, int n) {
    if (n == 0 || arr[0] == -1) return NULL;
    TreeNode** queue = (TreeNode**)malloc(n * sizeof(TreeNode*));
    int front = 0, rear = 0;
    TreeNode* root = newNode(arr[0]);
    queue[rear++] = root;
    int i = 1;
    while (front < rear && i < n) {
        TreeNode* curr = queue[front++];
        if (i < n && arr[i] != -1) {
            curr->left = newNode(arr[i]);
            queue[rear++] = curr->left;
        }
        i++;
        if (i < n && arr[i] != -1) {
            curr->right = newNode(arr[i]);
            queue[rear++] = curr->right;
        }
        i++;
    }
    free(queue);
    return root;
}

void inorder(TreeNode* root) {
    if (!root) return;
    inorder(root->left);
    printf("%d ", root->val);
    inorder(root->right);
}

int main() {
    int arr[] = {1, 2, 3, 4, 5, 6, 7};
    int n = 7;
    TreeNode* root = buildTree(arr, n);
    printf("Tree built! Inorder: ");
    inorder(root);
    printf("\n");
    return 0;
}
// Output:
// Tree built! Inorder: 4 2 5 1 6 3 7

#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

// Iterative inorder using explicit stack
int* inorderTraversal(TreeNode* root, int* returnSize) {
    int* result = (int*)malloc(100 * sizeof(int));
    TreeNode** stack = (TreeNode**)malloc(100 * sizeof(TreeNode*));
    int top = -1, idx = 0;
    TreeNode* curr = root;

    while (curr || top >= 0) {
        while (curr) { stack[++top] = curr; curr = curr->left; }
        curr = stack[top--];
        result[idx++] = curr->val;
        curr = curr->right;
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
    //       1
    //      / \
    //     2   3
    //    / \
    //   4   5
    TreeNode* root   = newNode(1);
    root->left       = newNode(2);
    root->right      = newNode(3);
    root->left->left  = newNode(4);
    root->left->right = newNode(5);

    int returnSize;
    int* res = inorderTraversal(root, &returnSize);
    printf("Inorder: ");
    for (int i = 0; i < returnSize; i++) printf("%d ", res[i]);
    printf("\n");
    free(res);
    return 0;
}
// Output: Inorder: 4 2 5 1 3

