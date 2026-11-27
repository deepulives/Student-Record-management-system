#include "student.h"
#include <ctype.h>
#include <string.h>
#include <math.h>

static void updateStudent(SLL *p)
{
    char name[50];
    float percentage;
    printf("Current: %d  %s  %.2f\n", p->rollno, p->name, p->percentage);
    printf("Enter updated name: ");
    if (!fgets(name, sizeof(name), stdin)) return;
    name[strcspn(name, "\n")] = '\0';
    if (!name[0]) { printf("Name cannot be empty.\n"); return; }
    printf("Enter updated percentage (0-100): ");
    if (scanf("%f", &percentage) != 1 || percentage < 0 || percentage > 100) {
        int ch; while ((ch=getchar())!='\n' && ch!=EOF) {}
        printf("Invalid percentage. No changes made.\n"); return;
    }
    while (getchar() != '\n') { }
    strcpy(p->name, name);
    p->percentage = percentage;
    printf("Record modified successfully.\n");
}

void modifyRecord(SLL *head)
{
    char option, name[50];
    int roll, matches = 0;
    float percentage;
    SLL *p, *selected = NULL;

    if (!head) { printf("No records to modify.\n"); return; }
    printf("R/r : Search by roll number\nN/n : Search by name\nP/p : Search by percentage\nChoice: ");
    if (scanf(" %c", &option) != 1) return;
    while (getchar() != '\n') { }

    if (tolower((unsigned char)option) == 'r') {
        printf("Enter roll number: ");
        if (scanf("%d", &roll) != 1) { while(getchar()!='\n'){}; return; }
        while (getchar() != '\n') { }
        for (p=head; p; p=p->next) if (p->rollno==roll) { selected=p; break; }
    } else if (tolower((unsigned char)option) == 'n') {
        printf("Enter name: ");
        if (!fgets(name, sizeof(name), stdin)) return;
        name[strcspn(name, "\n")] = '\0';
        for (p=head; p; p=p->next) if (strcmp(p->name,name)==0) {
            printf("Roll: %d  Name: %s  Percentage: %.2f\n",p->rollno,p->name,p->percentage);
            selected=p; ++matches;
        }
        if (matches > 1) {
            printf("Enter roll number to modify: ");
            if (scanf("%d",&roll)!=1) { while(getchar()!='\n'){}; return; }
            while(getchar()!='\n'){}
            selected=NULL;
            for(p=head;p;p=p->next) if(p->rollno==roll && strcmp(p->name,name)==0) selected=p;
        }
    } else if (tolower((unsigned char)option) == 'p') {
        printf("Enter percentage: ");
        if (scanf("%f",&percentage)!=1) { while(getchar()!='\n'){}; return; }
        while(getchar()!='\n'){}
        for(p=head;p;p=p->next) if(fabsf(p->percentage-percentage)<0.005f) {
            printf("Roll: %d  Name: %s  Percentage: %.2f\n",p->rollno,p->name,p->percentage);
            selected=p; ++matches;
        }
        if(matches>1) {
            printf("Enter roll number to modify: ");
            if(scanf("%d",&roll)!=1) { while(getchar()!='\n'){}; return; }
            while(getchar()!='\n'){}
            selected=NULL;
            for(p=head;p;p=p->next)
                if(p->rollno==roll && fabsf(p->percentage-percentage)<0.005f) selected=p;
        }
    } else { printf("Invalid option.\n"); return; }

    if (!selected) { printf("Requested record not found.\n"); return; }
    updateStudent(selected);
}

