#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char str[100];
    struct node *left, *right;
} Node;


Node* create_node(char *key) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    strcpy(new_node->str, key);
    new_node->left = new_node->right = NULL;
    return new_node;
}


Node* insert(Node* root, char *key) {
    if (!root) return create_node(key);
    if (strcmp(key, root->str) < 0)
        root->left = insert(root->left, key);
    else
        root->right = insert(root->right, key);
    return root;
}


Node* search(Node* root, char *key) {
    if (!root || strcmp(root->str, key) == 0)
        return root;
    if (strcmp(key, root->str) < 0)
        return search(root->left, key);
    else
        return search(root->right, key);
}


Node* find_max(Node* root) {
    while (root && root->right)
        root = root->right;
    return root;
}


Node* delete_node(Node* root, char *key) {
    if (!root) return NULL;
    if (strcmp(key, root->str) < 0)
        root->left = delete_node(root->left, key);
    else if (strcmp(key, root->str) > 0)
        root->right = delete_node(root->right, key);
    else {
     
        if (!root->left) {
            Node* temp = root->right;
            free(root);
            return temp;
        } else if (!root->right) {
            Node* temp = root->left;
            free(root);
            return temp;
        } else {
            Node* temp = find_max(root->left);
            strcpy(root->str, temp->str);
            root->left = delete_node(root->left, temp->str);
        }
    }
    return root;
}


void inorder(Node* root) {
    if (root) {
        inorder(root->left);
        printf("%s ", root->str);
        inorder(root->right);
    }
}

void preorder(Node* root) {
    if (root) {
        printf("%s ", root->str);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(Node* root) {
    if (root) {
        postorder(root->left);
        postorder(root->right);
        printf("%s ", root->str);
    }
}

int main() {
    Node* root = NULL;
    int choice;
    char str[100];

    while (1) {
        printf("\n\nBST Operations\n");
        printf("==============\n");
        printf("1. Insert Node\t2. Search\t3. Delete Node\n");
        printf("4. Pre-order Traversal\t5. In-order Traversal\t6. Post-order Traversal\n");
        printf("0. Exit\n");
        printf("Enter your choice : ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
                printf("Enter the string to insert: ");
                fgets(str, sizeof(str), stdin);
                str[strcspn(str, "\n")] = '\0'; 
                root = insert(root, str);
                printf("Current Tree’s Inorder Traversal: ");
                inorder(root);
                printf("\n");
                break;
            case 2:
                printf("Enter data to search: ");
                fgets(str, sizeof(str), stdin);
                str[strcspn(str, "\n")] = '\0';
                if (search(root, str))
                    printf("Element found: %s\n", str);
                else
                    printf("Element not found!\n");
                break;
            case 3:
                printf("Enter the string to delete: ");
                fgets(str, sizeof(str), stdin);
                str[strcspn(str, "\n")] = '\0';
                if (search(root, str)) {
                    root = delete_node(root, str);
                    printf("Deleted successfully.\n");
                } else {
                    printf("Data not found in tree!\n");
                }
                break;
            case 4:
                printf("PREORDER: ");
                preorder(root);
                printf("\n");
                break;
            case 5:
                printf("INORDER: ");
                inorder(root);
                printf("\n");
                break;
            case 6:
                printf("POSTORDER: ");
                postorder(root);
                printf("\n");
                break;
            case 0:
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}