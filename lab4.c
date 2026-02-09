#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char name[50];
    int idno;
    char branch[5];
    float cgpa;
    struct Student* prev;
    struct Student* next;
};

struct StudentList {
    struct Student* head;
};

void initializeList(struct StudentList* list) {
    list->head = NULL;
}

void addStudent(struct StudentList* list, char* name, int id, char* branch, float cgpa) {
    struct Student* newStudent = (struct Student*)malloc(sizeof(struct Student));
    strcpy(newStudent->name, name);
    newStudent->idno = id;
    strcpy(newStudent->branch, branch);
    newStudent->cgpa = cgpa;
    newStudent->prev = NULL;
    newStudent->next = NULL;

    if (!list->head || list->head->idno > id) {
        newStudent->next = list->head;
        if (list->head) {
            list->head->prev = newStudent;
        }
        list->head = newStudent;
        printf("Addition Success!\n");
        return;
    }

    struct Student* temp = list->head;
    while (temp->next && temp->next->idno < id) {
        temp = temp->next;
    }

    newStudent->next = temp->next;
    if (temp->next) {
        temp->next->prev = newStudent;
    }
    temp->next = newStudent;
    newStudent->prev = temp;
    printf("Addition Success!\n");
}

void deleteStudent(struct StudentList* list, int id) {
    struct Student* temp = list->head;
    while (temp) {
        if (temp->idno == id) {
            if (temp->prev) {
                temp->prev->next = temp->next;
            } else {
                list->head = temp->next;
            }

            if (temp->next) {
                temp->next->prev = temp->prev;
            }

            free(temp);
            printf("Deletion Success!\n");
            return;
        }
        temp = temp->next;
    }
    printf("Student not found!\n");
}

void searchStudent(struct StudentList* list, int id) {
    struct Student* temp = list->head;
    while (temp) {
        if (temp->idno == id) {
            printf("Student details are:\n");
            printf("Name: %s\n", temp->name);
            printf("IDNO: %d\n", temp->idno);
            printf("Branch: %s\n", temp->branch);
            printf("Cgpa: %.2f\n", temp->cgpa);
            return;
        }
        temp = temp->next;
    }
    printf("Student not found!\n");
}

void displayAll(struct StudentList* list) {
    if (!list->head) {
        printf("No students to display!\n");
        return;
    }

    struct Student* temp = list->head;
    while (temp->next) {
        temp = temp->next;
    }

    printf("All Students’ details are:\n");
    printf("Name\tIDNO\tBranch\tCgpa\n");
    printf("==============================\n");
    while (temp) {
        printf("%s\t%d\t%s\t%.2f\n", temp->name, temp->idno, temp->branch, temp->cgpa);
        temp = temp->prev;
    }
}

void bestPerformer(struct StudentList* list) {
    if (!list->head) {
        printf("No students available!\n");
        return;
    }

    struct Student* temp = list->head;
    struct Student* best = list->head;
    while (temp) {
        if (temp->cgpa > best->cgpa) {
            best = temp;
        }
        temp = temp->next;
    }

    printf("Best performer is:\n");
    printf("Name: %s\n", best->name);
    printf("IDNO: %d\n", best->idno);
    printf("Branch: %s\n", best->branch);
    printf("Cgpa: %.2f\n", best->cgpa);
}

int main() {
    struct StudentList list;
    initializeList(&list);
    int choice;
    char name[50], branch[5];
    int idno;
    float cgpa;

    do {
        printf("Options: \n");
        printf("1. Add student\n");
        printf("2. Delete student\n");
        printf("3. Search Student\n");
        printf("4. Display all\n");
        printf("5. Best performer\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter name, idno, branch & cgpa: ");
                scanf("%s %d %s %f", name, &idno, branch, &cgpa);
                addStudent(&list, name, idno, branch, cgpa);
                break;
            case 2:
                printf("Enter IDNO of student to delete: ");
                scanf("%d", &idno);
                deleteStudent(&list, idno);
                break;
            case 3:
                printf("Enter IDNO of student to search: ");
                scanf("%d", &idno);
                searchStudent(&list, idno);
                break;
            case 4:
                displayAll(&list);
                break;
            case 5:
                bestPerformer(&list);
                break;
            case 6:
                printf("Bye Bye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}
