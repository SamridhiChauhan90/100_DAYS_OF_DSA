#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct Term {
    float coeff;
    int exp;
    struct Term* next;
} Term;

Term* createTerm(float coeff, int exp) {
    Term* t = (Term*)malloc(sizeof(Term));
    t->coeff = coeff; t->exp = exp; t->next = NULL;
    return t;
}

Term* insertTerm(Term* head, float coeff, int exp) {
    Term* newTerm = createTerm(coeff, exp);
    if (!head || exp > head->exp) {
        newTerm->next = head;
        return newTerm;
    }
    Term* curr = head;
    while (curr->next && curr->next->exp > exp)
        curr = curr->next;
    newTerm->next = curr->next;
    curr->next = newTerm;
    return head;
}

void printPoly(Term* head) {
    while (head) {
        printf("%.1fx^%d", head->coeff, head->exp);
        if (head->next) printf(" + ");
        head = head->next;
    }
    printf("\n");
}

Term* addPolynomials(Term* p1, Term* p2) {
    Term* result = NULL;
    while (p1 && p2) {
        if (p1->exp == p2->exp) {
            result = insertTerm(result, p1->coeff + p2->coeff, p1->exp);
            p1 = p1->next; p2 = p2->next;
        } else if (p1->exp > p2->exp) {
            result = insertTerm(result, p1->coeff, p1->exp);
            p1 = p1->next;
        } else {
            result = insertTerm(result, p2->coeff, p2->exp);
            p2 = p2->next;
        }
    }
    while (p1) { result = insertTerm(result, p1->coeff, p1->exp); p1 = p1->next; }
    while (p2) { result = insertTerm(result, p2->coeff, p2->exp); p2 = p2->next; }
    return result;
}

int main() {
    // P1: 3x^3 + 2x^2 + 5
    Term* p1 = NULL;
    p1 = insertTerm(p1, 3, 3);
    p1 = insertTerm(p1, 2, 2);
    p1 = insertTerm(p1, 5, 0);

    // P2: 4x^3 + x^2 + 2x + 1
    Term* p2 = NULL;
    p2 = insertTerm(p2, 4, 3);
    p2 = insertTerm(p2, 1, 2);
    p2 = insertTerm(p2, 2, 1);
    p2 = insertTerm(p2, 1, 0);

    printf("P1: "); printPoly(p1);
    printf("P2: "); printPoly(p2);
    Term* sum = addPolynomials(p1, p2);
    printf("P1+P2: "); printPoly(sum);
    return 0;
}
// Output:
// P1: 3.0x^3 + 2.0x^2 + 5.0x^0
// P2: 4.0x^3 + 1.0x^2 + 2.0x^1 + 1.0x^0
// Sum: 7.0x^3 + 3.0x^2 + 2.0x^1 + 6.0x^0

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Use a stack to reverse without modifying the list
Node* reverseList(Node* head) {
    Node* prev = NULL, *curr = head;
    while (curr) {
        Node* nxt = curr->next;
        curr->next = prev;
        prev = curr; curr = nxt;
    }
    return prev;
}

// Numbers stored most-significant digit first
Node* addTwoNumbersII(Node* l1, Node* l2) {
    // Reverse both lists, add, then reverse result
    l1 = reverseList(l1);
    l2 = reverseList(l2);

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
    return reverseList(dummy.next);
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
    // 7->2->4->3 represents 7243
    Node* l1 = createNode(7);
    l1->next = createNode(2);
    l1->next->next = createNode(4);
    l1->next->next->next = createNode(3);

    // 5->6->4 represents 564
    Node* l2 = createNode(5);
    l2->next = createNode(6);
    l2->next->next = createNode(4);

    printf("L1: "); printList(l1);
    printf("L2: "); printList(l2);
    Node* result = addTwoNumbersII(l1, l2);
    printf("Sum (7807): "); printList(result);
    return 0;
}
// Output:
// L1:  7 -> 2 -> 4 -> 3 -> NULL
// L2:  5 -> 6 -> 4 -> NULL
// Sum: 7 -> 8 -> 0 -> 7 -> NULL

