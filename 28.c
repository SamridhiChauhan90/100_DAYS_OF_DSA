#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* createCircular(int arr[], int n) {
    if (n == 0) return NULL;
    Node* head = (Node*)malloc(sizeof(Node));
    head->data = arr[0]; head->next = head; // Points to itself
    Node* tail = head;
    for (int i = 1; i < n; i++) {
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->data = arr[i];
        newNode->next = head; // Always points back to head
        tail->next = newNode;
        tail = newNode;
    }
    return head;
}

void traverseCircular(Node* head) {
    if (!head) return;
    Node* temp = head;
    printf("Circular: ");
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("(back to %d)\n", head->data);
}

int main() {
    int arr[] = {10, 20, 30, 40, 50};
    Node* head = createCircular(arr, 5);
    traverseCircular(head);
    return 0;
}
// Output: Circular: 10 -> 20 -> 30 -> 40 -> 50 -> (back to 10)

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* reverseList(Node* head) {
    Node* prev = NULL, *curr = head;
    while (curr) {
        Node* nxt = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nxt;
    }
    return prev;
}

bool isPalindrome(Node* head) {
    if (!head || !head->next) return true;

    // Step 1: Find middle using slow/fast
    Node* slow = head, *fast = head;
    while (fast->next && fast->next->next) {
        slow = slow->next;
        fast = fast->next->next;
    }

    // Step 2: Reverse second half
    Node* secondHalf = reverseList(slow->next);
    Node* p1 = head, *p2 = secondHalf;

    // Step 3: Compare both halves
    bool result = true;
    while (p2) {
        if (p1->data != p2->data) { result = false; break; }
        p1 = p1->next;
        p2 = p2->next;
    }

    // Restore list (optional)
    slow->next = reverseList(secondHalf);
    return result;
}

Node* createNode(int d) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->data = d; n->next = NULL; return n;
}

int main() {
    // 1->2->3->2->1
    Node* head = createNode(1);
    head->next = createNode(2);
    head->next->next = createNode(3);
    head->next->next->next = createNode(2);
    head->next->next->next->next = createNode(1);

    printf("Is Palindrome: %s\n", isPalindrome(head) ? "Yes" : "No");

    // 1->2->3->4
    Node* head2 = createNode(1);
    head2->next = createNode(2);
    head2->next->next = createNode(3);
    head2->next->next->next = createNode(4);

    printf("Is Palindrome: %s\n", isPalindrome(head2) ? "Yes" : "No");
    return 0;
}
// Output:
// Is Palindrome: Yes
// Is Palindrome: No

