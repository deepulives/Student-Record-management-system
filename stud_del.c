#include "student.h"
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

static void deleteByRoll(SLL **head, int roll)
{
    SLL *p = *head, *prev = NULL;
    while (p && p->rollno != roll) { prev = p; p = p->next; }
    if (!p) { printf("Roll number not found.\n"); return; }
    if (prev) prev->next = p->next;
    else *head = p->next;
    free(p);
    printf("Record deleted successfully.\n");
}

void deleteRecord(SLL **head)
{
    char option, name[50];
    int roll, count = 0;
    SLL *p;
    if (!*head) { printf("No records to delete.\n"); return; }

    printf("R/r : Delete by roll number\nN/n : Delete by name\nChoice: ");
    if (scanf(" %c", &option) != 1) return;
    while (getchar() != '\n') { }

    if (tolower((unsigned char)option) == 'r') {
        printf("Enter roll number: ");
        if (scanf("%d", &roll) != 1) { while (getchar()!='\n'){}; printf("Invalid roll number.\n"); return; }
        while (getchar() != '\n') { }
        deleteByRoll(head, roll);
    } else if (tolower((unsigned char)option) == 'n') {
        printf("Enter name: ");
        if (!fgets(name, sizeof(name), stdin)) return;
        name[strcspn(name, "\n")] = '\0';
        for (p = *head; p; p = p->next)
            if (strcmp(p->name, name) == 0) {
                printf("Roll: %d  Name: %s  Percentage: %.2f\n",
                       p->rollno, p->name, p->percentage);
                ++count;
            }
        if (!count) { printf("Name not found.\n"); return; }
        printf("Enter the roll number of the record to delete: ");
        if (scanf("%d", &roll) != 1) { while (getchar()!='\n'){}; printf("Invalid roll number.\n"); return; }
        while (getchar() != '\n') { }
        deleteByRoll(head, roll);
    } else printf("Invalid option.\n");
}

