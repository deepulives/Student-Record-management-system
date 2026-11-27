#include "student.h"
#include <ctype.h>
#include <string.h>

void sortRecords(SLL *head)
{
    char option;
    int swapped;
    SLL *p;
    if (!head || !head->next) { printf("Not enough records to sort.\n"); return; }
    printf("N/n : Sort by name\nP/p : Sort by percentage (descending)\nChoice: ");
    if (scanf(" %c", &option) != 1) return;
    while (getchar() != '\n') { }

    if (tolower((unsigned char)option) != 'n' &&
        tolower((unsigned char)option) != 'p') {
        printf("Invalid sorting option.\n"); return;
    }

    /* Bubble sort swaps record data; the linked-list nodes remain linked. */
    do {
        swapped = 0;
        for (p=head; p->next; p=p->next) {
            int outOfOrder;
            if (tolower((unsigned char)option) == 'n')
                outOfOrder = strcmp(p->name,p->next->name) > 0;
            else
                outOfOrder = p->percentage < p->next->percentage;
            if (outOfOrder) {
                int roll = p->rollno;
                char name[50];
                float percentage = p->percentage;
                strcpy(name,p->name);
                p->rollno=p->next->rollno;
                strcpy(p->name,p->next->name);
                p->percentage=p->next->percentage;
                p->next->rollno=roll;
                strcpy(p->next->name,name);
                p->next->percentage=percentage;
                swapped=1;
            }
        }
    } while (swapped);
    printf("Records sorted successfully.\n");
}
