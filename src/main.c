
#include <stdio.h>
#include "../include/btree.h"

void btreeMenu() {
    BTreeNode* root = NULL;
    int choice, key;

    do {
        printf("\n===== B-TREE MENU =====\n");
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Delete\n");
        printf("4. Display\n");
        printf("5. Back to Main Menu\n");
        printf("Choose: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter key: ");
                scanf("%d", &key);
                insert(&root, key);
                break;

            case 2:
                printf("Enter key to search: ");
                scanf("%d", &key);

                if (search(root, key) != NULL)
                    printf("Key found!\n");
                else
                    printf("Key not found!\n");
                break;

            case 3:
                printf("Enter key to delete: ");
                scanf("%d", &key);
                deletekey(&root, key);
                break;

            case 4:
                printf("B-Tree: ");
                display(root);
                printf("\n");
                break;

            case 5:
                printf("Returning to main menu...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 5);

    freeBtree(root);
}

int main() {
    int choice;

    do {
        printf("\n===== DATABASE SYSTEM =====\n");
        printf("1. B-Tree\n");
        printf("2. LSM Tree\n");
        printf("3. Exit\n");
        printf("Choose your option: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                btreeMenu();
                break;

            case 2:
                printf("LSM Tree selected!\n");
                break;

            case 3:
                printf("Goodbye!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 3);

    return 0;
}

