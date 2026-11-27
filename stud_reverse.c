#include "student.h"

void reverseList(SLL **head)
{
    SLL *prev = NULL, *current = *head, *next;
    while (current) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    *head = prev;
    printf("List reversed successfully.\n");
}
