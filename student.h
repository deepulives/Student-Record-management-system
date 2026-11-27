#define STUDENT_H

#include <stdio.h>

typedef struct student {
    int rollno;
    char name[50];
    float percentage;
    struct student *next;
} SLL;

void addRecord(SLL **head);
void deleteRecord(SLL **head);
void showRecords(const SLL *head);
void modifyRecord(SLL *head);
void sortRecords(SLL *head);
void reverseList(SLL **head);
void deleteAll(SLL **head);
void saveRecords(const SLL *head);
void loadRecords(SLL **head);
void freeList(SLL **head);

