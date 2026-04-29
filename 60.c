#include <stdio.h>
#include <stdbool.h>

// A min-heap stored as array satisfies:
// For every node i: arr[i] <= arr[2i+1] and arr[i] <= arr[2i+2]
bool isMinHeap(int* arr, int n) {
    // Check all non-leaf nodes
    for (int i = 0; i <= (n - 2) / 2; i++) {
        int left  = 2 * i + 1;
        int right = 2 * i + 2;
        // Left child must be >= parent
        if (left < n && arr[i] > arr[left])   return false;
        // Right child must be >= parent
        if (right < n && arr[i] > arr[right]) return false;
    }
    return true;
}

void printArr(int* arr, int n) {
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr1[] = {1, 3, 5, 7, 9, 8, 6};  // Valid min-heap
    int arr2[] = {1, 3, 5, 7, 9, 2, 6};  // Invalid: 2 < parent 5
    int arr3[] = {10, 20, 30, 40, 50};    // Valid min-heap
    int arr4[] = {5, 10, 3, 20, 15};      // Invalid: 3 < parent 5

    printf("Array 1: "); printArr(arr1, 7);
    printf("Is Min-Heap: %s\n\n", isMinHeap(arr1, 7) ? "Yes" : "No");

    printf("Array 2: "); printArr(arr2, 7);
    printf("Is Min-Heap: %s\n\n", isMinHeap(arr2, 7) ? "Yes" : "No");

    printf("Array 3: "); printArr(arr3, 5);
    printf("Is Min-Heap: %s\n\n", isMinHeap(arr3, 5) ? "Yes" : "No");

    printf("Array 4: "); printArr(arr4, 5);
    printf("Is Min-Heap: %s\n",   isMinHeap(arr4, 5) ? "Yes" : "No");
    return 0;
}
// Output:
// Array 1: 1 3 5 7 9 8 6  -> Is Min-Heap: Yes
// Array 2: 1 3 5 7 9 2 6  -> Is Min-Heap: No
// Array 3: 10 20 30 40 50 -> Is Min-Heap: Yes
// Array 4: 5 10 3 20 15   -> Is Min-Heap: No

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

// State of each node:
// 0 = Not covered (needs coverage from parent)
// 1 = Has camera
// 2 = Covered (by child's camera)
int cameras = 0;

int dfs(TreeNode* node) {
    if (!node) return 2; // NULL nodes are considered covered

    int left  = dfs(node->left);
    int right = dfs(node->right);

    // If any child is not covered — place camera here
    if (left == 0 || right == 0) {
        cameras++;
        return 1; // This node has a camera
    }

    // If any child has a camera — this node is covered
    if (left == 1 || right == 1)
        return 2; // Covered by child

    // Both children are covered but have no camera — signal parent
    return 0; // Not covered — ask parent to cover
}

int minCameraCover(TreeNode* root) {
    cameras = 0;
    // If root itself is not covered, place a camera on it
    if (dfs(root) == 0) cameras++;
    return cameras;
}

int main() {
    // Test 1: 0->0->null->0->null
    //   0
    //    \
    //     0
    //    /
    //   0
    TreeNode* root1          = newNode(0);
    root1->left              = newNode(0);
    root1->left->left        = newNode(0);
    printf("Test 1 - Min cameras: %d\n",
           minCameraCover(root1)); // 1

    // Test 2:
    //       0
    //      / \
    //     0   0
    //    / \
    //   0   0
    TreeNode* root2          = newNode(0);
    root2->left              = newNode(0);
    root2->right             = newNode(0);
    root2->left->left        = newNode(0);
    root2->left->right       = newNode(0);
    printf("Test 2 - Min cameras: %d\n",
           minCameraCover(root2)); // 2

    // Test 3: Linear chain of 5 nodes
    TreeNode* root3 = newNode(0);
    root3->left     = newNode(0);
    root3->left->left     = newNode(0);
    root3->left->left->left     = newNode(0);
    root3->left->left->left->left = newNode(0);
    printf("Test 3 - Min cameras: %d\n",
           minCameraCover(root3)); // 2
    return 0;
}
// Output:
// Test 1 - Min cameras: 1
// Test 2 - Min cameras: 2
// Test 3 - Min cameras: 2
