#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Two pointers traverse both lists; they meet at intersection
Node* getIntersection(Node* headA, Node* headB) {
    if (!headA || !headB) return NULL;
    Node* a = headA;
    Node* b = headB;
    while (a != b) {
        a = a ? a->next : headB;
        b = b ? b->next : headA;
    }
    return a;
}

Node* createNode(int d) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->data = d; n->next = NULL; return n;
}

int main() {
    // Common part: 8->10
    Node* common = createNode(8);
    common->next = createNode(10);

    // List A: 3->7->8->10
    Node* headA = createNode(3);
    headA->next = createNode(7);
    headA->next->next = common;

    // List B: 99->8->10
    Node* headB = createNode(99);
    headB->next = common;

    Node* intersection = getIntersection(headA, headB);
    if (intersection)
        printf("Intersection at node: %d\n", intersection->data);
    else
        printf("No intersection\n");
    return 0;
}
// Output: Intersection at node: 8


#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

void removeCycle(Node* head) {
    Node* slow = head;
    Node* fast = head;

    // Step 1: Detect cycle
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) break;
    }
    if (!fast || !fast->next) return; // No cycle

    // Step 2: Find cycle start
    slow = head;
    if (slow == fast) {
        // Cycle starts at head — find last node
        while (fast->next != slow) fast = fast->next;
    } else {
        while (slow->next != fast->next) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    // Step 3: Remove cycle
    fast->next = NULL;
}

void printList(Node* h) {
    int limit = 10;
    while (h && limit--) { printf("%d -> ", h->data); h = h->next; }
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
    head->next->next->next->next->next = head->next->next; // 5->3 (cycle)

    removeCycle(head);
    printf("After removing cycle: "); printList(head);
    return 0;
}
// Output: After removing cycle: 1 -> 2 -> 3 -> 4 -> 5 -> NULL