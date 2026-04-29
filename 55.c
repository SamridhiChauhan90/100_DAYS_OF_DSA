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

// BFS: last node of each level is visible from the right
void rightView(TreeNode* root) {
    if (!root) return;
    TreeNode* queue[1000];
    int front = 0, rear = 0;
    queue[rear++] = root;

    printf("Right View: ");
    while (front < rear) {
        int levelSz = rear - front;
        for (int i = 0; i < levelSz; i++) {
            TreeNode* curr = queue[front++];
            // Print only the last node of each level
            if (i == levelSz - 1) printf("%d ", curr->val);
            if (curr->left)  queue[rear++] = curr->left;
            if (curr->right) queue[rear++] = curr->right;
        }
    }
    printf("\n");
}

int main() {
    //         1
    //        / \
    //       2   3
    //        \   \
    //         5   4
    //        /
    //       6
    TreeNode* root              = newNode(1);
    root->left                  = newNode(2);
    root->right                 = newNode(3);
    root->left->right           = newNode(5);
    root->right->right          = newNode(4);
    root->left->right->left     = newNode(6);

    rightView(root);
    return 0;
}
// Output: Right View: 1 3 4 6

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

int* rightSideView(TreeNode* root, int* returnSize) {
    *returnSize = 0;
    if (!root) return NULL;

    int*      result = (int*)malloc(1000 * sizeof(int));
    TreeNode* queue[1000];
    int front = 0, rear = 0;
    queue[rear++] = root;

    while (front < rear) {
        int levelSz = rear - front;
        for (int i = 0; i < levelSz; i++) {
            TreeNode* curr = queue[front++];
            // Capture last element of each level
            if (i == levelSz - 1)
                result[(*returnSize)++] = curr->val;
            if (curr->left)  queue[rear++] = curr->left;
            if (curr->right) queue[rear++] = curr->right;
        }
    }
    return result;
}

int main() {
    //      1
    //     / \
    //    2   3
    //     \   \
    //      5   4
    TreeNode* root          = newNode(1);
    root->left              = newNode(2);
    root->right             = newNode(3);
    root->left->right       = newNode(5);
    root->right->right      = newNode(4);

    int returnSize;
    int* res = rightSideView(root, &returnSize);
    printf("Right Side View: ");
    for (int i = 0; i < returnSize; i++) printf("%d ", res[i]);
    printf("\n");
    free(res);
    return 0;
}
// Output: Right Side View: 1 3 4