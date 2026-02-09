#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10000

void linearSearch(float a[], int size, float key) {
    int iterations = 0;
    clock_t start_time = clock();

    for (int i = 0; i < size; i++) {
        iterations++;
        if (a[i] == key) {
            clock_t end_time = clock();
            double search_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
            printf("Linear Search: Found key %.2f at position %d\n", key, i);
            printf("Linear Search Time: %.10f seconds\n", search_time);
            printf("Linear Search Iterations: %d\n", iterations);
            return;
        }
    }

    clock_t end_time = clock();
    double search_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    printf("Linear Search: Key %.2f not found\n", key);
    printf("Linear Search Time: %.10f seconds\n", search_time);
    printf("Linear Search Iterations: %d\n", iterations);
}

void binarySearch(float a[], int size, float key) {
    int left = 0, right = size - 1;
    int iterations = 0;
    clock_t start_time = clock();

    while (left <= right) {
        iterations++;
        int mid = left + (right - left) / 2;
        printf("Binary Search: Checking index %d with value %.2f\n", mid, a[mid]);

        if (a[mid] == key) {
            clock_t end_time = clock();
            double search_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
            printf("Binary Search: Found key %.2f at position %d\n", key, mid);
            printf("Binary Search Time: %.10f seconds\n", search_time);
            printf("Binary Search Iterations: %d\n", iterations);
            return;
        }

        if (a[mid] < key) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    clock_t end_time = clock();
    double search_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    printf("Binary Search: Key %.2f not found\n", key);
    printf("Binary Search Time: %.10f seconds\n", search_time);
    printf("Binary Search Iterations: %d\n", iterations);
}

int main() {
    float a[SIZE];
    for (int i = 0; i < SIZE; i++) {
        a[i] = i;
    }

    float key;
    printf("Enter the search key: ");
    scanf("%f", &key);

    linearSearch(a, SIZE, key);
    printf("\n");
    binarySearch(a, SIZE, key);

    return 0;
}
