#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *insertEnd(struct Node *head, int val) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    if (n == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    n->data = val;

    if (head == NULL) {
        n->next = n;
        return n;
    }

    struct Node *p = head;
    while (p->next != head)
        p = p->next;

    p->next = n;
    n->next = head;
    return head;
}

void display(const char *name, struct Node *head) {
    printf("%s: ", name);

    if (head == NULL) {
        printf("(empty)\n");
        return;
    }

    struct Node *p = head;
    do {
        printf("%d -> ", p->data);
        p = p->next;
    } while (p != head);

    printf("(back to %d)\n", head->data);
}

int countNodes(struct Node *head) {
    if (head == NULL)
        return 0;

    int c = 0;
    struct Node *p = head;

    do {
        c++;
        p = p->next;
    } while (p != head);

    return c;
}

/* Bubble sort: swaps data of neighbouring nodes */
void sortList(struct Node *head) {
    if (head == NULL || head->next == head)
        return;

    int swapped;

    do {
        swapped = 0;
        struct Node *p = head;

        while (p->next != head) {
            if (p->data > p->next->data) {
                int t = p->data;
                p->data = p->next->data;
                p->next->data = t;
                swapped = 1;
            }
            p = p->next;
        }
    } while (swapped);
}

/* Merge two sorted circular lists into one sorted circular list */
struct Node *mergeLists(struct Node *a, struct Node *b) {
    if (a == NULL)
        return b;
    if (b == NULL)
        return a;

    struct Node *ta = a;
    struct Node *tb = b;

    while (ta->next != a)
        ta = ta->next;
    while (tb->next != b)
        tb = tb->next;

    /* Break both circular lists */
    ta->next = NULL;
    tb->next = NULL;

    struct Node dummy;
    struct Node *tail = &dummy;

    while (a != NULL && b != NULL) {
        if (a->data <= b->data) {
            tail->next = a;
            a = a->next;
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }

    tail->next = (a != NULL) ? a : b;

    while (tail->next != NULL)
        tail = tail->next;

    /* Close the circular list */
    tail->next = dummy.next;
    return dummy.next;
}

/* Split a circular list into two halves */
void splitList(struct Node *head, struct Node **h1, struct Node **h2) {
    *h1 = NULL;
    *h2 = NULL;

    if (head == NULL)
        return;

    if (head->next == head) {
        *h1 = head;
        return;
    }

    struct Node *slow = head;
    struct Node *fast = head;

    while (fast->next != head && fast->next->next != head) {
        slow = slow->next;
        fast = fast->next->next;
    }

    if (fast->next->next == head)
        fast = fast->next;  /* Even number of nodes */

    *h1 = head;
    *h2 = slow->next;

    fast->next = *h2;  /* Close second half */
    slow->next = *h1;  /* Close first half */
}

int main(void) {
    int a[] = {40, 10, 30, 20, 50};
    int b[] = {25, 5, 35, 15};

    struct Node *l1 = NULL;
    struct Node *l2 = NULL;
    struct Node *m, *h1, *h2;

    for (int i = 0; i < 5; i++)
        l1 = insertEnd(l1, a[i]);

    for (int i = 0; i < 4; i++)
        l2 = insertEnd(l2, b[i]);

    printf("--- Original lists ---\n");
    display("List 1", l1);
    display("List 2", l2);

    sortList(l1);
    sortList(l2);

    printf("--- After sorting ---\n");
    display("List 1", l1);
    display("List 2", l2);

    m = mergeLists(l1, l2);

    printf("--- After merging ---\n");
    display("Merged", m);
    printf("Total nodes = %d\n", countNodes(m));

    splitList(m, &h1, &h2);

    printf("--- After splitting ---\n");
    display("Half 1", h1);
    display("Half 2", h2);

    /* Edge cases */
    struct Node *one = insertEnd(NULL, 7);
    struct Node *e1, *e2;

    splitList(one, &e1, &e2);

    printf("--- Edge cases ---\n");
    display("Single-node split, Half 1", e1);
    display("Single-node split, Half 2", e2);
    display("Empty list", NULL);

    return 0;
}
