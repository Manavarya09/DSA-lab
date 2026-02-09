#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100  

typedef struct {
    char id[20];
    char name[50];
    char dob[15];
    float cgpa;
} Student;

typedef struct {
    Student students[MAX];
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;
}

int isFull(Stack *s) {
    return s->top == MAX - 1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

void push(Stack *s, Student st) {
    if (isFull(s)) {
        printf("Stack overflow! Cannot push more students.\n");
        return;
    }
    s->students[++(s->top)] = st;
}

Student pop(Stack *s) {
    Student emptyStudent = {"", "", "", 0.0};
    if (isEmpty(s)) {
        printf("Stack underflow! No students to pop.\n");
        return emptyStudent;
    }
    return s->students[(s->top)--];
}

void pushSampleData(Stack *s) {
    Student students[] = {
        {"2021A7PS001", "AAAA", "1/1/2000", 7.50},
        {"2021A7PS002", "BBBB", "2/1/2000", 9.20},
        {"2021A7PS003", "CCCC", "3/1/2000", 9.60},
        {"2021A7PS004", "DDDD", "4/1/2000", 8.75},
        {"2021A7PS005", "EEEE", "5/1/2000", 9.25}
    };

    for (int i = 0; i < 5; i++) {
        push(s, students[i]);
    }
}

void displayAndWriteToFile(Stack *s, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file: %s\n", filename);
        return;
    }

    printf("Test Output:\n");
    printf("ID\t\tNAME\tDOB\tCGPA\n");
    printf("=================================\n");

    while (!isEmpty(s)) {
        Student st = pop(s);
        printf("%s\t%s\t%s\t%.2f\n", st.id, st.name, st.dob, st.cgpa);
        fprintf(file, "%s %s %s %.2f\n", st.id, st.name, st.dob, st.cgpa);
    }

    fclose(file);
}

int main() {
    Stack s;
    initStack(&s);

    pushSampleData(&s);

    displayAndWriteToFile(&s, "studentout.dat");

    return 0;
}
