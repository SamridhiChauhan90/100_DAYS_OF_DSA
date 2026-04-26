#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* deleteKey(Node* head, int key) {
    if (!head) return NULL;
    // Key is at head
    if (head->data == key) {
        Node* temp = head;
        head = head->next;
        free(temp);
        return head;
    }
    Node* curr = head;
    while (curr->next && curr->next->data != key)
        curr = curr->next;
    if (curr->next) {
        Node* temp = curr->next;
        curr->next = temp->next;
        free(temp);
    }
    return head;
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
    Node* head = createNode(10);
    head->next = createNode(20);
    head->next->next = createNode(30);
    head->next->next->next = createNode(20);
    head->next->next->next->next = createNode(40);

    printf("Before: "); printList(head);
    head = deleteKey(head, 20);
    printf("After deleting 20: "); printList(head);
    return 0;
}
// Output:
// Before: 10 -> 20 -> 30 -> 20 -> 40 -> NULL
// After:  10 -> 30 -> 20 -> 40 -> NULL

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Remove ALL occurrences of val
Node* removeElements(Node* head, int val) {
    Node dummy;
    dummy.next = head;
    Node* curr = &dummy;
    while (curr->next) {
        if (curr->next->data == val) {
            Node* temp = curr->next;
            curr->next = temp->next;
            free(temp);
        } else {
            curr = curr->next;
        }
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
    // List: 1->2->6->3->4->5->6
    Node* head = createNode(1);
    head->next = createNode(2);
    head->next->next = createNode(6);
    head->next->next->next = createNode(3);
    head->next->next->next->next = createNode(4);
    head->next->next->next->next->next = createNode(5);
    head->next->next->next->next->next->next = createNode(6);

    printf("Before: "); printList(head);
    head = removeElements(head, 6);
    printf("After removing 6: "); printList(head);
    return 0;
}
// Output:
// Before:           1 -> 2 -> 6 -> 3 -> 4 -> 5 -> 6 -> NULL
// After removing 6: 1 -> 2 -> 3 -> 4 -> 5 -> NULL