
#include <stdio.h>
#include "../include/lsm.h"

int main() {
    LSMTree tree;
    int value;

    initLSMTree(&tree);

    // Test insertion
    insertRecord(&tree, 1, 100);
    insertRecord(&tree, 2, 200);
    insertRecord(&tree, 3, 300);
    insertRecord(&tree, 4, 400);
    insertRecord(&tree, 5, 500);
    insertRecord(&tree, 6, 600);

    printf("Number of records: %d\n", tree.memtable.size);

    // Test search
    if (searchRecord(&tree, 1, &value)) {
        printf("Key found! Value = %d\n", value);
    } else {
        printf("Key not found!\n");
    }

    if (searchRecord(&tree, 3, &value)) {
        printf("Key found! Value = %d\n", value);
    } else {
        printf("Key not found!\n");
    }

    if (searchRecord(&tree, 10, &value)) {
        printf("Key found! Value = %d\n", value);
    } else {
        printf("Key not found!\n");
    }

    // Test update
    insertRecord(&tree, 1, 500);

    if (searchRecord(&tree, 1, &value)) {
        printf("Updated value = %d\n", value);
    }

    printf("Number of records after update: %d\n",
           tree.memtable.size);

    // Test automatic flush
    printf("\nTesting automatic flush...\n");

    for (int i = 7; i <= 100; i++) {
        insertRecord(&tree, i, i * 100);
    }

    printf("MemTable size after 100 records: %d\n",
           tree.memtable.size);
    printf("Number of SSTables: %d\n", tree.sstableCount);

    if (tree.memtable.root == NULL) {
        printf("Automatic flush successful!\n");
    }

    // Test search inside SSTable
    printf("\nTesting search inside SSTable...\n");

    if (searchRecord(&tree, 50, &value)) {
        printf("Key found in SSTable! Value = %d\n", value);
    } else {
        printf("Key not found in SSTable!\n");
    }

        // Test Delete with Tombstone
    printf("\nTesting Delete with Tombstone...\n");

    if (deleteRecord(&tree, 50)) {
        printf("Key 50 deleted successfully!\n");
    }

    if (searchRecord(&tree, 50, &value)) {
        printf("Error: Key 50 still exists! Value = %d\n", value);
    } else {
        printf("Success: Key 50 not found after deletion!\n");
    }

    // Test Tombstone Flush
    printf("\nTesting Tombstone Flush...\n");

    // Flush the MemTable containing the Tombstone
    flushMemTable(&tree);

    printf("Number of SSTables: %d\n", tree.sstableCount);

    // Verify that the deleted key is still invisible
    if (searchRecord(&tree, 50, &value)) {
        printf("Error: Deleted key 50 was found!\n");
    } else {
        printf("Success: Deleted key 50 remains invisible after Flush!\n");
    }

    // Free memory
    freeLSMTree(&tree);

    return 0;
}
