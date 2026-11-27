#include "student.h"
#include <stdlib.h>

void freeList(SLL **head)
{
    SLL *p;
    while (*head) {
        p = *head;
        *head = (*head)->next;
        free(p);
    }
}

void deleteAll(SLL **head)
{
    if (!*head) { printf("List is already empty.\n"); return; }
    freeList(head);
    printf("All records deleted from memory. student.dat is unchanged until Save.\n");
}

