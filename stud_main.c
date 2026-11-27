#include "student.h"
#include <ctype.h>
#include <stdlib.h>

static void clearInput(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

int main(void)
{
    SLL *head = NULL;
    char choice, exitChoice;

    loadRecords(&head);

    do {
        printf("\n******** STUDENT RECORD MENU ********\n");
        printf("a/A : Add new record\n");
        printf("d/D : Delete a record\n");
        printf("s/S : Show the list\n");
        printf("m/M : Modify a record\n");
        printf("v/V : Save records\n");
        printf("e/E : Exit\n");
        printf("t/T : Sort the list\n");
        printf("l/L : Delete all records\n");
        printf("r/R : Reverse the list\n");
        printf("Enter your choice: ");

        if (scanf(" %c", &choice) != 1) break;
        clearInput();

        switch (tolower((unsigned char)choice)) {
            case 'a': addRecord(&head); break;
            case 'd': deleteRecord(&head); break;
            case 's': showRecords(head); break;
            case 'm': modifyRecord(head); break;
            case 'v': saveRecords(head); break;
            case 't': sortRecords(head); break;
            case 'l': deleteAll(&head); break;
            case 'r': reverseList(&head); break;
            case 'e':
                printf("S/s : Save and exit\nE/e : Exit without saving\nChoice: ");
                if (scanf(" %c", &exitChoice) != 1) exitChoice = 'e';
                clearInput();
                if (tolower((unsigned char)exitChoice) == 's')
                    saveRecords(head);
                freeList(&head);
                return 0;
            default: printf("Invalid menu choice. Try again.\n");
        }
    } while (1);

    freeList(&head);
    return 0;
}

