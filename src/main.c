
#include <stdio.h>
#include "../include/btree.h"
#include "../include/lsm.h"

// ========================================
// B-TREE MENU
// ========================================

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


// ========================================
// LSM TREE MENU
// ========================================

void lsmMenu() {

    LSMTree tree;

    // Initialize LSM Tree and WAL
    initLSMTree(&tree);

    int choice;
    int key, value;

    do {
        printf("\n========== LSM TREE MENU ==========\n");
        printf("1. Insert Record\n");
        printf("2. Search Record\n");
        printf("3. Delete Record\n");
        printf("4. Flush MemTable\n");
        printf("5. Compact L0 and L1\n");
        printf("6. Back to Main Menu\n");
        printf("Choose: ");

        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Enter key: ");
                scanf("%d", &key);

                printf("Enter value: ");
                scanf("%d", &value);

                if (insertRecord(&tree, key, value))
                    printf("Record inserted successfully!\n");
                else
                    printf("Insertion failed!\n");

                break;

            case 2:
                printf("Enter key to search: ");
                scanf("%d", &key);

                if (searchRecord(&tree, key, &value)) {
                    printf("Key found!\n");
                    printf("Value = %d\n", value);
                } else {
                    printf("Key not found!\n");
                }

                break;

            case 3:
                printf("Enter key to delete: ");
                scanf("%d", &key);

                if (deleteRecord(&tree, key))
                    printf("Record deleted successfully!\n");
                else
                    printf("Deletion failed!\n");

                break;

            case 4:
                flushMemTable(&tree);
                break;

            case 5:
                if (compactLevel(&tree))
                    printf("Compaction operation completed!\n");
                else
                    printf("Compaction failed!\n");

                break;

            case 6:
                printf("Returning to main menu...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 6);

    // Free LSM Tree resources
    freeLSMTree(&tree);
}


// ========================================
// MAIN MENU
// ========================================

int main() {

    int choice;

    do {
        printf("\n========== DATABASE SYSTEM ==========\n");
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
                lsmMenu();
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

