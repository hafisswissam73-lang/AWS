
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

    // Test Flush
    flushMemTable(&tree);

    printf("Number of records after flush: %d\n",
           tree.memtable.size);

    freeLSMTree(&tree);

    return 0;
}
