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

// Swap left and right children at every node
void mirrorTree(TreeNode* root) {
    if (!root) return;
    // Swap children
    TreeNode* temp = root->left;
    root->left     = root->right;
    root->right    = temp;
    // Recurse on both subtrees
    mirrorTree(root->left);
    mirrorTree(root->right);
}

void inorder(TreeNode* root) {
    if (!root) return;
    inorder(root->left);
    printf("%d ", root->val);
    inorder(root->right);
}

void levelPrint(TreeNode* root) {
    if (!root) return;
    TreeNode* q[100]; int f = 0, r = 0;
    q[r++] = root;
    while (f < r) {
        int sz = r - f;
        for (int i = 0; i < sz; i++) {
            TreeNode* c = q[f++];
            printf("%d ", c->val);
            if (c->left)  q[r++] = c->left;
            if (c->right) q[r++] = c->right;
        }
        printf("| ");
    }
    printf("\n");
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

    printf("Before mirror (level order): "); levelPrint(root);
    mirrorTree(root);
    printf("After  mirror (level order): "); levelPrint(root);
    return 0;
}
// Output:
// Before: 1 | 2 3 | 4 5 6 7 |
// After:  1 | 3 2 | 7 6 5 4 |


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

// Morris-traversal inspired: find rightmost of left subtree,
// attach right subtree there, then move left subtree to right
void flatten(TreeNode* root) {
    TreeNode* curr = root;
    while (curr) {
        if (curr->left) {
            // Find the rightmost node of left subtree
            TreeNode* rightmost = curr->left;
            while (rightmost->right) rightmost = rightmost->right;

            // Connect right subtree to rightmost of left subtree
            rightmost->right = curr->right;

            // Move left subtree to right
            curr->right = curr->left;
            curr->left  = NULL;
        }
        curr = curr->right;
    }
}

void printFlattened(TreeNode* root) {
    printf("Flattened: ");
    while (root) {
        printf("%d ", root->val);
        root = root->right;
    }
    printf("\n");
}

int main() {
    //         1
    //        / \
    //       2   5
    //      / \   \
    //     3   4   6
    TreeNode* root          = newNode(1);
    root->left              = newNode(2);
    root->right             = newNode(5);
    root->left->left        = newNode(3);
    root->left->right       = newNode(4);
    root->right->right      = newNode(6);

    flatten(root);
    printFlattened(root);
    return 0;
}
// Output: Flattened: 1 2 3 4 5 6
// (Preorder: 1->2->3->4->5->6 as right-only linked list)