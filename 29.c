#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* rotateRight(Node* head, int k) {
    if (!head || !head->next || k == 0) return head;

    // Step 1: Find length and tail
    int len = 1;
    Node* tail = head;
    while (tail->next) { tail = tail->next; len++; }

    // Step 2: Effective rotation
    k = k % len;
    if (k == 0) return head;

    // Step 3: Find new tail (len-k-1 steps from head)
    Node* newTail = head;
    for (int i = 0; i < len - k - 1; i++)
        newTail = newTail->next;

    // Step 4: Relink
    Node* newHead = newTail->next;
    newTail->next = NULL;
    tail->next = head;
    return newHead;
}

void printList(Node* h) {
    while (h) { printf("%d -> ", h->data); h = h->next; }
    printf("NULL\n");
}

Node* createNode(int d) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->data = d; n->next = NULL; return n;
}

int main() {
    Node* head = createNode(1);
    head->next = createNode(2);
    head->next->next = createNode(3);
    head->next->next->next = createNode(4);
    head->next->next->next->next = createNode(5);

    printf("Original:    "); printList(head);
    head = rotateRight(head, 2);
    printf("Rotated by 2: "); printList(head);
    return 0;
}
// Output:
// Original:     1 -> 2 -> 3 -> 4 -> 5 -> NULL
// Rotated by 2: 4 -> 5 -> 1 -> 2 -> 3 -> NULL


#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* addTwoNumbers(Node* l1, Node* l2) {
    Node dummy; dummy.next = NULL;
    Node* curr = &dummy;
    int carry = 0;

    while (l1 || l2 || carry) {
        int sum = carry;
        if (l1) { sum += l1->data; l1 = l1->next; }
        if (l2) { sum += l2->data; l2 = l2->next; }
        carry = sum / 10;
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->data = sum % 10;
        newNode->next = NULL;
        curr->next = newNode;
        curr = curr->next;
    }
    return dummy.next;
}

void printList(Node* h) {
    while (h) { printf("%d -> ", h->data); h = h->next; }
    printf("NULL\n");
}

Node* createNode(int d) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->data = d; n->next = NULL; return n;
}

int main() {
    // 342 stored as 2->4->3
    Node* l1 = createNode(2);
    l1->next = createNode(4);
    l1->next->next = createNode(3);

    // 465 stored as 5->6->4
    Node* l2 = createNode(5);
    l2->next = createNode(6);
    l2->next->next = createNode(4);

    printf("L1: "); printList(l1);
    printf("L2: "); printList(l2);
    Node* result = addTwoNumbers(l1, l2);
    printf("Sum (807 as 7->0->8): "); printList(result);
    return 0;
}
// Output:
// L1: 2 -> 4 -> 3 -> NULL
// L2: 5 -> 6 -> 4 -> NULL
// Sum: 7 -> 0 -> 8 -> NULL