#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

int countOccurrences(Node* head, int key) {
    int count = 0;
    while (head) {
        if (head->data == key) count++;
        head = head->next;
    }
    return count;
}

Node* createNode(int d) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->data = d; n->next = NULL; return n;
}

int main() {
    Node* head = createNode(1);
    head->next = createNode(2);
    head->next->next = createNode(2);
    head->next->next->next = createNode(3);
    head->next->next->next->next = createNode(2);

    printf("Occurrences of 2: %d\n", countOccurrences(head, 2));
    return 0;
}
// Output: Occurrences of 2: 3


#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Returns the node where cycle begins, or NULL
Node* detectCycleStart(Node* head) {
    Node* slow = head;
    Node* fast = head;

    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            // Reset slow to head; move both one step at a time
            slow = head;
            while (slow != fast) {
                slow = slow->next;
                fast = fast->next;
            }
            return slow; // Cycle start
        }
    }
    return NULL;
}

Node* createNode(int d) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->data = d; n->next = NULL; return n;
}

int main() {
    Node* head = createNode(3);
    head->next = createNode(2);       // <- cycle start
    head->next->next = createNode(0);
    head->next->next->next = createNode(-4);
    head->next->next->next->next = head->next; // -4 -> 2

    Node* cycleNode = detectCycleStart(head);
    if (cycleNode)
        printf("Cycle starts at node with value: %d\n", cycleNode->data);
    else
        printf("No cycle\n");
    return 0;
}
// Output: Cycle starts at node with value: 2