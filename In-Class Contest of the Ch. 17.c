#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct date {
    int year;
    int month;
    int day;
};

struct student {
    int number;
    char name[10];
    double grade;
    struct date *birthday;
    struct student *next;
};

struct student *create_student(int number, const char *name, double grade, int year, int month, int day) {
    struct student *s = malloc(sizeof(struct student));
    s->number = number;
    strcpy(s->name, name);
    s->grade = grade;
    s->birthday = malloc(sizeof(struct date));
    s->birthday->year = year;
    s->birthday->month = month;
    s->birthday->day = day;
    s->next = NULL;
    return s;
}

int main(void) {
    //first three students
    struct student *head = create_student(202611111, "Park", 3.42, 2005, 3, 15);
    struct student *second = create_student(202622222, "Kim", 4.31, 2004, 11, 2);
    struct student *third = create_student(202633333, "Lee", 2.98, 2006, 7, 21);

    //fourth student from input
    struct student *fourth = malloc(sizeof(struct student));
    fourth->birthday = malloc(sizeof(struct date));
    fourth->next = NULL;

    scanf("%d %9s %lf", &fourth->number, fourth->name, &fourth->grade);
    scanf("%d %d %d", &fourth->birthday->year, &fourth->birthday->month, &fourth->birthday->day);

    //link the cards
    head->next = second;
    second->next = third;
    third->next = fourth;
    // fourth->next already NULL

    //traverse, print, compute total / average / best
    double total = 0.0;
    struct student *best = head;
    int i = 1;

    for (struct student *p = head; p != NULL; p = p->next) {
        printf("Student %d: %d %s %.2f %04d-%02d-%02d\n",
               i,
               p->number,
               p->name,
               p->grade,
               p->birthday->year,
               p->birthday->month,
               p->birthday->day);

        total += p->grade;
        if (p->grade > best->grade) {
            best = p;
        }
        i++;
    }

    printf("Total: %.2f\n", total);
    printf("Average: %.2f\n", total / 4.0);
    printf("Best: %s\n", best->name);

    //free memory (birthday first, then student)
    struct student *p = head;
    while (p != NULL) {
        struct student *next = p->next;
        free(p->birthday);
        free(p);
        p = next;
    }

    return 0;
}
