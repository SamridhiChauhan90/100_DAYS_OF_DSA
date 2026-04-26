#include <stdio.h>
#include <stdlib.h>

typedef struct DNode {
    int data;
    struct DNode* prev;
    struct DNode* next;
} DNode;

DNode* createNode(int data) {
    DNode* n = (DNode*)malloc(sizeof(DNode));
    n->data = data; n->prev = NULL; n->next = NULL;
    return n;
}

DNode* insertEnd(DNode* head, int data) {
    DNode* newNode = createNode(data);
    if (!head) return newNode;
    DNode* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = newNode;
    newNode->prev = temp;
    return head;
}

void traverseForward(DNode* head) {
    printf("Forward:  ");
    DNode* temp = head;
    while (temp) { printf("%d <-> ", temp->data); temp = temp->next; }
    printf("NULL\n");
}

void traverseBackward(DNode* head) {
    if (!head) return;
    DNode* temp = head;
    while (temp->next) temp = temp->next;
    printf("Backward: ");
    while (temp) { printf("%d <-> ", temp->data); temp = temp->prev; }
    printf("NULL\n");
}

int main() {
    DNode* head = NULL;
    for (int i = 1; i <= 5; i++)
        head = insertEnd(head, i * 10);
    traverseForward(head);
    traverseBackward(head);
    return 0;
}
// Output:
// Forward:  10 <-> 20 <-> 30 <-> 40 <-> 50 <-> NULL
// Backward: 50 <-> 40 <-> 30 <-> 20 <-> 10 <-> NULL

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int val;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int size;
} MyLinkedList;

MyLinkedList* myLinkedListCreate() {
    MyLinkedList* list = (MyLinkedList*)malloc(sizeof(MyLinkedList));
    list->head = NULL; list->size = 0;
    return list;
}

int myLinkedListGet(MyLinkedList* obj, int index) {
    if (index < 0 || index >= obj->size) return -1;
    Node* curr = obj->head;
    for (int i = 0; i < index; i++) curr = curr->next;
    return curr->val;
}

void myLinkedListAddAtHead(MyLinkedList* obj, int val) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->val = val; n->next = obj->head;
    obj->head = n; obj->size++;
}

void myLinkedListAddAtTail(MyLinkedList* obj, int val) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->val = val; n->next = NULL;
    if (!obj->head) { obj->head = n; obj->size++; return; }
    Node* curr = obj->head;
    while (curr->next) curr = curr->next;
    curr->next = n; obj->size++;
}

void myLinkedListAddAtIndex(MyLinkedList* obj, int index, int val) {
    if (index > obj->size) return;
    if (index <= 0) { myLinkedListAddAtHead(obj, val); return; }
    if (index == obj->size) { myLinkedListAddAtTail(obj, val); return; }
    Node* curr = obj->head;
    for (int i = 0; i < index - 1; i++) curr = curr->next;
    Node* n = (Node*)malloc(sizeof(Node));
    n->val = val; n->next = curr->next;
    curr->next = n; obj->size++;
}

void myLinkedListDeleteAtIndex(MyLinkedList* obj, int index) {
    if (index < 0 || index >= obj->size) return;
    Node* temp;
    if (index == 0) {
        temp = obj->head;
        obj->head = obj->head->next;
        free(temp); obj->size--; return;
    }
    Node* curr = obj->head;
    for (int i = 0; i < index - 1; i++) curr = curr->next;
    temp = curr->next;
    curr->next = temp->next;
    free(temp); obj->size--;
}

int main() {
    MyLinkedList* list = myLinkedListCreate();
    myLinkedListAddAtHead(list, 1);
    myLinkedListAddAtTail(list, 3);
    myLinkedListAddAtIndex(list, 1, 2); // 1->2->3
    printf("Get index 1: %d\n", myLinkedListGet(list, 1)); // 2
    myLinkedListDeleteAtIndex(list, 1);                    // 1->3
    printf("Get index 1: %d\n", myLinkedListGet(list, 1)); // 3
    return 0;
}
// Output:
// Get index 1: 2
// Get index 1: 3