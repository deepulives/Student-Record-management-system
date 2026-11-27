#include "student.h"
#include <stdlib.h>

typedef struct {
    int rollno;
    char name[50];
    float percentage;
} StudentData;

void saveRecords(const SLL *head)
{
    FILE *fp = fopen("student.dat", "wb");
    const SLL *p;
    StudentData data;
    if (!fp) { perror("Unable to open student.dat"); return; }

    for (p=head; p; p=p->next) {
        data.rollno=p->rollno;
        snprintf(data.name,sizeof(data.name),"%s",p->name);
        data.percentage=p->percentage;
        if (fwrite(&data,sizeof(data),1,fp)!=1) {
            printf("Error while writing student.dat.\n");
            fclose(fp); return;
        }
    }
    fclose(fp);
    printf("Records saved to student.dat.\n");
}

void loadRecords(SLL **head)
{
    FILE *fp = fopen("student.dat", "rb");
    StudentData data;
    SLL *node, *last = NULL;
    if (!fp) return; /* First run: begin with an empty list. */

    while (fread(&data,sizeof(data),1,fp)==1) {
        if (data.rollno <= 0 || data.percentage < 0 || data.percentage > 100)
            continue;
        node=malloc(sizeof(*node));
        if (!node) { printf("Memory allocation failed while loading.\n"); break; }
        node->rollno=data.rollno;
        snprintf(node->name,sizeof(node->name),"%s",data.name);
        node->percentage=data.percentage;
        node->next=NULL;
        if (!*head) *head=node;
        else last->next=node;
        last=node;
    }
    fclose(fp);
}
