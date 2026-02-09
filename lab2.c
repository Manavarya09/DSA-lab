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
    int front, rear;
} Queue;

void initQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
}

int isFull(Queue *q) {
    return q->rear == MAX - 1;
}

int isEmpty(Queue *q) {
    return q->front > q->rear;
}

void enqueue(Queue *q, Student st) {
    if (isFull(q)) {
        printf("Queue overflow! Cannot enqueue more students.\n");
        return;
    }
    q->students[++(q->rear)] = st;
}

Student dequeue(Queue *q) {
    Student emptyStudent = {"", "", "", 0.0};
    if (isEmpty(q)) {
        printf("Queue underflow! No students to dequeue.\n");
        return emptyStudent;
    }
    return q->students[(q->front)++];
}

void enqueueSampleData(Queue *q) {
    Student students[] = {
        {"2021A7PS001", "AAAA", "1/1/2000", 7.50},
        {"2021A7PS002", "BBBB", "2/1/2000", 9.20},
        {"2021A7PS003", "CCCC", "3/1/2000", 9.60},
        {"2021A7PS004", "DDDD", "4/1/2000", 8.75},
        {"2021A7PS005", "EEEE", "5/1/2000", 9.25}
    };

    for (int i = 0; i < 5; i++) {
        enqueue(q, students[i]);
    }
}

void displayAndWriteToFile(Queue *q, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file: %s\n", filename);
        return;
    }

    printf("Test Output:\n");
    printf("ID\t\tNAME\tDOB\tCGPA\n");
    printf("=================================\n");

    while (!isEmpty(q)) {
        Student st = dequeue(q);
        printf("%s\t%s\t%s\t%.2f\n", st.id, st.name, st.dob, st.cgpa);
        fprintf(file, "%s %s %s %.2f\n", st.id, st.name, st.dob, st.cgpa);
    }

    fclose(file);
}

void displayCGPALessThanNine(Queue *q) {
    printf("\nTest Output for (3)\n");
    printf("NAME\n");

    for (int i = q->front; i <= q->rear; i++) {
        if (q->students[i].cgpa < 9.0) {
            printf("%s\n", q->students[i].name);
        }
    }
}

int main() {
    Queue q;
    initQueue(&q);

    enqueueSampleData(&q);

    displayAndWriteToFile(&q, "studentout.dat");

    enqueueSampleData(&q);

    displayCGPALessThanNine(&q);

    return 0;
}
