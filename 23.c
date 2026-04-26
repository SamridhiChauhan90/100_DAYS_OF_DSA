#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* mergeSorted(Node* l1, Node* l2) {
    // Use a dummy head to simplify logic
    Node dummy;
    Node* tail = &dummy;
    dummy.next = NULL;

    while (l1 && l2) {
        if (l1->data <= l2->data) {
            tail->next = l1;
            l1 = l1->next;
        } else {
            tail->next = l2;
            l2 = l2->next;
        }
        tail = tail->next;
    }
    tail->next = l1 ? l1 : l2;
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
    // List 1: 1->3->5->7
    Node* l1 = createNode(1);
    l1->next = createNode(3);
    l1->next->next = createNode(5);
    l1->next->next->next = createNode(7);

    // List 2: 2->4->6->8
    Node* l2 = createNode(2);
    l2->next = createNode(4);
    l2->next->next = createNode(6);
    l2->next->next->next = createNode(8);

    Node* merged = mergeSorted(l1, l2);
    printf("Merged: "); printList(merged);
    return 0;
}
// Output: Merged: 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> NULL


#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Floyd's cycle detection algorithm
bool hasCycle(Node* head) {
    Node* slow = head;
    Node* fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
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
    head->next->next->next->next = head->next; // Cycle: 4 -> 2

    printf("Cycle detected: %s\n", hasCycle(head) ? "Yes" : "No");
    return 0;
}
// Output: Cycle detected: Yes