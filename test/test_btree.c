#include <stdio.h>
#include <stdlib.h>
#include "../include/btree.h"

int main() {
    BTreeNode* root = NULL;

    printf("===== ADVANCED B-TREE TEST =====\n");

    // Insert keys
    int keys[] = {
        10, 20, 5, 6, 12, 30, 7, 17,
        3, 4, 2, 8, 9, 11, 13, 15, 16,
        18, 19, 21, 22, 25, 27, 28, 35
    };

    int size = sizeof(keys) / sizeof(keys[0]);

    printf("\n1. INSERTION:\n");

    for (int i = 0; i < size; i++) {
        insert(&root, keys[i]);
    }

    display(root);
    printf("\n");

    // Search test
    printf("\n2. SEARCH:\n");

    int searchKeys[] = {12, 25, 100};

    for (int i = 0; i < 3; i++) {
        if (search(root, searchKeys[i]) != NULL) {
            printf("%d FOUND\n", searchKeys[i]);
        } else {
            printf("%d NOT FOUND\n", searchKeys[i]);
        }
    }

    // Advanced deletion
    printf("\n3. DELETION:\n");

    int deleteKeys[] = {
        3, 4, 5, 6, 7, 8, 9, 10,
        11, 12, 13, 15, 16, 17, 18,
        19, 20, 21, 22, 25, 27, 28, 30, 35, 2
    };

    for (int i = 0; i < 25; i++) {
        printf("\nDeleting %d:\n", deleteKeys[i]);

        deletekey(&root, deleteKeys[i]);

        printf("Tree: ");
        display(root);
        printf("\n");

        if (search(root, deleteKeys[i]) == NULL) {
            printf("Verification: OK\n");
        } else {
            printf("Verification: FAILED\n");
        }
    }

    // Free memory
    freeBtree(root);

    printf("\n===== TEST COMPLETED =====\n");

    return 0;
}