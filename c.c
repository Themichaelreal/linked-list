#include <stdio.h>
#include <stdlib.h>

struct date {
    int year, month, day;
};

struct student {
    int number;
    char name[10];
    double grade;
    struct date *birthday;
    struct student *next;
};

// Function to create a student
struct student *new_student(int num, char name[], double grade,
                            int y, int m, int d) {

    struct student *temp = malloc(sizeof(struct student));

    temp->number = num;
    snprintf(temp->name, sizeof(temp->name), "%s", name);
    temp->grade = grade;

    temp->birthday = malloc(sizeof(struct date));
    temp->birthday->year = y;
    temp->birthday->month = m;
    temp->birthday->day = d;

    temp->next = NULL;

    return temp;
}

int main() {
    struct student *head, *tail, *current;
    struct student *highest, *temp;

    int num, y, m, d;
    char name[10];
    double grade, sum = 0.0;
    double average;
    int count = 1;

    // Initialize students
    head = new_student(202611111, "Park", 3.42, 2005, 3, 15);

    head->next = new_student(202622222, "Kim", 4.31, 2004, 11, 2);

    head->next->next = new_student(202633333, "Lee", 2.98, 2006, 7, 21);

    tail = new_student(0, "", 0.0, 0, 0, 0);

    // Input information for the fourth student
    scanf("%d %9s %lf", &num, name, &grade);
    scanf("%d %d %d", &y, &m, &d);

    tail->number = num;
    snprintf(tail->name, sizeof(tail->name), "%s", name);
    tail->grade = grade;

    tail->birthday->year = y;
    tail->birthday->month = m;
    tail->birthday->day = d;

    // Connect the linked list
    head->next->next->next = tail;

    // Find the highest grade and calculate total
    highest = head;
    current = head;

    while (current != NULL) {

        printf("Student %d: %d %s %.2f %04d-%02d-%02d\n",
               count,
               current->number,
               current->name,
               current->grade,
               current->birthday->year,
               current->birthday->month,
               current->birthday->day);

        sum += current->grade;

        if (current->grade > highest->grade) {
            highest = current;
        }

        count++;
        current = current->next;
    }

    // Display results
    average = sum / 4.0;

    printf("Total: %.2f\n", sum);
    printf("Average: %.2f\n", average);
    printf("Best: %s\n", highest->name);

    // Release memory
    current = head;

    while (current != NULL) {
        temp = current->next;

        free(current->birthday);
        free(current);

        current = temp;
    }

    return 0;
}