#include "student.h"
#include <stdlib.h>
#include <string.h>

static int smallestAvailableRoll(const SLL *head)
{
    int candidate = 1;
    const SLL *p;
    for (;;) {
        int found = 0;
        for (p = head; p; p = p->next) {
            if (p->rollno == candidate) { found = 1; break; }
        }
        if (!found) return candidate;
        ++candidate;
    }
}

void addRecord(SLL **head)
{
    SLL *node = malloc(sizeof(*node));
    SLL *last;

    if (!node) {
        printf("Memory allocation failed.\n");
        return;
    }

    node->rollno = smallestAvailableRoll(*head);
    printf("Assigned roll number: %d\n", node->rollno);

    printf("Enter student name: ");
    if (!fgets(node->name, sizeof(node->name), stdin)) {
        free(node); return;
    }
    node->name[strcspn(node->name, "\n")] = '\0';
    if (node->name[0] == '\0') {
        printf("Name cannot be empty.\n");
        free(node); return;
    }

    printf("Enter percentage (0-100): ");
    if (scanf("%f", &node->percentage) != 1 ||
        node->percentage < 0.0f || node->percentage > 100.0f) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
        printf("Invalid percentage. Record not added.\n");
        free(node); return;
    }
    while (getchar() != '\n') { }

    node->next = NULL;
    if (*head == NULL) *head = node;
    else {
        last = *head;
        while (last->next) last = last->next;
        last->next = node;
    }
    printf("Student record added successfully.\n");
}
