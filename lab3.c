#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define NAME_LEN 50
#define DOB_LEN 11  // format: DD-MM-YYYY

typedef struct {
    int id;
    char name[NAME_LEN];
    char dob[DOB_LEN];
    float cgpa;
} Student;

typedef struct {
    Student queue[MAX];
    int front, rear, count;
} CircularQueue;

// Function prototypes
void initQueue(CircularQueue *q);
int isFull(CircularQueue *q);
int isEmpty(CircularQueue *q);
void enqueue(CircularQueue *q, Student s);
Student dequeue(CircularQueue *q);
void readFromFile(CircularQueue *q, const char *filename);
void writeToFileAndDisplay(CircularQueue *q, const char *filename);
void displayLowCGPAStudents(CircularQueue *q);

int main() {
    CircularQueue q;
    initQueue(&q);

    readFromFile(&q, "studentin.dat");
    displayLowCGPAStudents(&q);             // moved this BEFORE dequeueing
    writeToFileAndDisplay(&q, "studentout.dat");

    return 0;
}

void initQueue(CircularQueue *q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

int isFull(CircularQueue *q) {
    return q->count == MAX;
}

int isEmpty(CircularQueue *q) {
    return q->count == 0;
}

void enqueue(CircularQueue *q, Student s) {
    if (isFull(q)) {
        printf("Queue is full. Cannot enqueue.\n");
        return;
    }
    q->rear = (q->rear + 1) % MAX;
    q->queue[q->rear] = s;
    q->count++;
}

Student dequeue(CircularQueue *q) {
    Student s = {0};
    if (isEmpty(q)) {
        printf("Queue is empty. Cannot dequeue.\n");
        return s;
    }
    s = q->queue[q->front];
    q->front = (q->front + 1) % MAX;
    q->count--;
    return s;
}

void readFromFile(CircularQueue *q, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Unable to open input file");
        exit(EXIT_FAILURE);
    }

    Student s;
    while (fscanf(fp, "%d %s %s %f", &s.id, s.name, s.dob, &s.cgpa) != EOF) {
        enqueue(q, s);
    }

    fclose(fp);
}

void writeToFileAndDisplay(CircularQueue *q, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("Unable to open output file");
        exit(EXIT_FAILURE);
    }

    printf("\nDequeued Records (FIFO Order):\n");
    printf("%-5s %-20s %-12s %-4s\n", "ID", "Name", "DOB", "CGPA");
    while (!isEmpty(q)) {
        Student s = dequeue(q);
        printf("%-5d %-20s %-12s %.2f\n", s.id, s.name, s.dob, s.cgpa);
        fprintf(fp, "%d %s %s %.2f\n", s.id, s.name, s.dob, s.cgpa);
    }

    fclose(fp);
}

void displayLowCGPAStudents(CircularQueue *q) {
    printf("\nStudents with CGPA less than 9:\n");

    if (isEmpty(q)) {
        printf("No students to display.\n");
        return;
    }

    for (int i = 0, idx = q->front; i < q->count; i++, idx = (idx + 1) % MAX) {
        if (q->queue[idx].cgpa < 9.0) {
            printf("%s\n", q->queue[idx].name);
        }
    }
}
