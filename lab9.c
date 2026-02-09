#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 7

// States for the hash table slots
#define EMPTY 0
#define OCCUPIED 1
#define DELETED 2

// Function to calculate hash value of a given string
int hash_function(char *str) {
    int sum = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (isalpha(str[i])) {
            sum += str[i];  // sum of ASCII values of alphabets
        } else if (isdigit(str[i])) {
            sum += 3 * str[i];  // 3 * sum of ASCII values of digits
        } else {
            sum += 5 * str[i];  // 5 * sum of ASCII values of symbols
        }
    }
    sum += 7;  // Adding 7 as per the hash function
    return sum % MAX_SIZE;
}

// Function for linear probing
int linear_probe(char hash_table[MAX_SIZE][50], int status[MAX_SIZE], char *key) {
    int index = hash_function(key);
    int start_index = index;
    while (status[index] == OCCUPIED) {
        index = (index + 1) % MAX_SIZE;  // Move to next slot
        if (index == start_index) {
            return -1;  // Table is full
        }
    }
    return index;
}

// Function for quadratic probing
int quadratic_probe(char hash_table[MAX_SIZE][50], int status[MAX_SIZE], char *key) {
    int index = hash_function(key);
    int i = 0;
    while (status[index] == OCCUPIED) {
        i++;
        index = (index + i * i) % MAX_SIZE;  // Quadratic probing
        if (i >= MAX_SIZE) {
            return -1;  // Table is full
        }
    }
    return index;
}

// Function to display the hash table
void display_hash_table(char hash_table[MAX_SIZE][50], int status[MAX_SIZE]) {
    printf("--- Full Hash Table ---\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        if (status[i] == EMPTY) {
            printf("%d: EMPTY\n", i);
        } else if (status[i] == DELETED) {
            printf("%d: DELETED\n", i);
        } else {
            printf("%d: %s\n", i, hash_table[i]);
        }
    }
}

// Main program function
int main() {
    char hash_table[MAX_SIZE][50];
    int status[MAX_SIZE] = {EMPTY};  // Initializing status to EMPTY
    int choice, index;
    char key[50];
   
    while (1) {
        printf("Enter your choice: 1. Add 2. Search 3. Delete 4. Display 5. Exit:: ");
        scanf("%d", &choice);
       
        switch (choice) {
            case 1:  // Add
                printf("Enter the string to add: ");
                scanf("%s", key);
               
                // Choose probing strategy
                int probing_choice;
                printf("Choose probing strategy (1 for Linear, 2 for Quadratic): ");
                scanf("%d", &probing_choice);
               
                if (probing_choice == 1) {
                    index = linear_probe(hash_table, status, key);
                } else if (probing_choice == 2) {
                    index = quadratic_probe(hash_table, status, key);
                } else {
                    printf("Invalid choice for probing strategy.\n");
                    break;
                }

                if (index == -1) {
                    printf("Hash table is full, cannot add key.\n");
                } else {
                    strcpy(hash_table[index], key);
                    status[index] = OCCUPIED;
                    printf("Key %s added at index %d\n", key, index);
                }

                display_hash_table(hash_table, status);
                break;
           
            case 2:  // Search
                printf("Enter the string to search: ");
                scanf("%s", key);
                index = hash_function(key);
                int found = 0;
               
                for (int i = 0; i < MAX_SIZE; i++) {
                    if (status[index] == EMPTY) {
                        break;
                    }
                    if (status[index] == OCCUPIED && strcmp(hash_table[index], key) == 0) {
                        printf("Key found!!\n");
                        found = 1;
                        break;
                    }
                    index = (index + 1) % MAX_SIZE;  // Linear probing step
                }

                if (!found) {
                    printf("Key not Found!!\n");
                }
                break;
           
            case 3:  // Delete
                printf("Enter the string to delete: ");
                scanf("%s", key);
                index = hash_function(key);
                int deleted = 0;

                for (int i = 0; i < MAX_SIZE; i++) {
                    if (status[index] == EMPTY) {
                        break;
                    }
                    if (status[index] == OCCUPIED && strcmp(hash_table[index], key) == 0) {
                        status[index] = DELETED;
                        printf("Deleted %s\n", key);
                        deleted = 1;
                        break;
                    }
                    index = (index + 1) % MAX_SIZE;  // Linear probing step
                }

                if (!deleted) {
                    printf("Key not found, cannot delete.\n");
                }
                display_hash_table(hash_table, status);
                break;
           
            case 4:  // Display
                display_hash_table(hash_table, status);
                break;

            case 5:  // Exit
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
                break;
        }
    }
    return 0;
}