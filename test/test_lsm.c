#include <stdio.h>
#include "../include/lsm.h"

int main() {
    LSMTree tree;
    int value;

    initLSMTree(&tree);

    insertRecord(&tree, 1, 100);
    insertRecord(&tree, 2, 200);

    printf("Number of records: %d\n", tree.memtable.size);

    printf("Record 1: key = %d, value = %d\n",
           tree.memtable.records[0].key,
           tree.memtable.records[0].value);

    printf("Record 2: key = %d, value = %d\n",
           tree.memtable.records[1].key,
           tree.memtable.records[1].value);

    insertRecord(&tree, 1, 500);

    printf("Updated value: %d\n", tree.memtable.records[0].value);
    printf("Number of records after update: %d\n", tree.memtable.size);

    // Search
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
// Test Sorting
insertRecord(&tree, 30, 300);
insertRecord(&tree, 10, 100);
insertRecord(&tree, 20, 200);

sortMemTable(&tree.memtable);

printf("\nRecords after sorting:\n");

for (int i = 0; i < tree.memtable.size; i++) {
    printf("Key = %d, Value = %d\n",
           tree.memtable.records[i].key,
           tree.memtable.records[i].value);
}
    return 0;
}