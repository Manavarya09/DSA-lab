#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 7
#define MAX_STRING 100

typedef struct Node {
    char key[MAX_STRING];
    struct Node* next;
} Node;

Node* hashTable[MAX_SIZE];

Node* createNode(char* key) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->key, key);
    newNode->next = NULL;
    return newNode;
}

int hashFunction(char* str) {
    int alphaSum = 0, digitSum = 0, symbolSum = 0;
    for (int i = 0; str[i]; i++) {
        if (isalpha(str[i])) {
            alphaSum += str[i];
        } else if (isdigit(str[i])) {
            digitSum += str[i];
        } else {
            symbolSum += str[i];
        }
    }
    int hash = (alphaSum + 3 * digitSum + 5 * symbolSum + 7) % MAX_SIZE;
    return hash;
}

void insert(char* key) {
    int hash = hashFunction(key);
    Node* newNode = createNode(key);
    newNode->next = hashTable[hash];
    hashTable[hash] = newNode;
}

void displayHashTable() {
    printf("\nHash Table:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("[%d]: ", i);
        Node* temp = hashTable[i];
        while (temp) {
            printf("%s -> ", temp->key);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

void search(char* key) {
    int hash = hashFunction(key);
    Node* temp = hashTable[hash];
    while (temp) {
        if (strcmp(temp->key, key) == 0) {
            printf("Key '%s' found at index %d.\n", key, hash);
            return;
        }
        temp = temp->next;
    }
    printf("Key '%s' not found.\n", key);
}

void deleteKey(char* key) {
    int hash = hashFunction(key);
    Node* temp = hashTable[hash];
    Node* prev = NULL;

    while (temp) {
        if (strcmp(temp->key, key) == 0) {
            if (prev) prev->next = temp->next;
            else hashTable[hash] = temp->next;
            free(temp);
            printf("Key '%s' deleted.\n", key);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("Key '%s' not found. Nothing to delete.\n", key);
}

void computeHashValues(char* inputs[], int n) {
    printf("Hash Values:\n");
    for (int i = 0; i < n; i++) {
        int hash = hashFunction(inputs[i]);
        printf("%s -> %d\n", inputs[i], hash);
    }
}

int main() {
    char* inputs[] = {
        "M2y", "N3x", "F4w", "O5v", "D2u", "A2t", "K5y", "M6z", "N7a", "Y3w",
        "b2Y", "e3X", "f4W", "c5V", "d2U", "a2T", "J5Y", "m6Z", "n7A", "y3W"
    };
    int numInputs = sizeof(inputs) / sizeof(inputs[0]);

    computeHashValues(inputs, numInputs);

    for (int i = 0; i < numInputs; i++) {
        insert(inputs[i]);
    }

    displayHashTable();

    printf("\n--- SEARCH ---\n");
    search("M6z");
    search("ZZZ");

    printf("\n--- DELETE ---\n");
    deleteKey("M6z");
    deleteKey("XYZ");

    displayHashTable();

    return 0;
}
