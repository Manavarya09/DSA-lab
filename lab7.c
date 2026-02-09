#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_STUDENTS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int id;
    float cgpa;
} Student;

void print_students(Student students[], int size) {
    for (int i = 0; i < size; i++) {
        printf("Name: %s, ID: %d, CGPA: %.2f\n", students[i].name, students[i].id, students[i].cgpa);
    }
}

void swap(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Student students[], int low, int high) {
    float pivot = students[high].cgpa;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (students[j].cgpa <= pivot) {
            i++;
            swap(&students[i], &students[j]);
        }
    }
    swap(&students[i + 1], &students[high]);
    return (i + 1);
}

void quick_sort(Student students[], int low, int high) {
    if (low < high) {
        int pivot_index = partition(students, low, high);
        
        printf("Pivot: %.2f\n", students[pivot_index].cgpa);
        print_students(students, high + 1);
        printf("\n");

        quick_sort(students, low, pivot_index - 1);
        quick_sort(students, pivot_index + 1, high);
    }
}

void generate_random_students(Student students[], int size) {
    const char *names[] = {"Wond", "Alice", "Bro", "Mika", "Singh", "Jake"};
    
    for (int i = 0; i < size; i++) {
        strncpy(students[i].name, names[i % 5], MAX_NAME_LENGTH);
        students[i].id = rand() % 1000 + 1;
        students[i].cgpa = (rand() % 500 + 150) / 100.0;
    }
}

int main() {
    srand(time(0));
    
    Student students[NUM_STUDENTS];
    
    generate_random_students(students, NUM_STUDENTS);

    printf("Unsorted Student Records:\n");
    print_students(students, NUM_STUDENTS);
    printf("\n");

    clock_t start_time = clock();
    
    quick_sort(students, 0, NUM_STUDENTS - 1);

    clock_t end_time = clock();
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    printf("Sorted Student Records (by CGPA):\n");
    print_students(students, NUM_STUDENTS);
    
    printf("\nTime taken for sorting: %.6f seconds\n", time_taken);

    return 0;
}
