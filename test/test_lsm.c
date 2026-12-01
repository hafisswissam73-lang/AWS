#include <stdio.h>
#include "../include/lsm.h"

int main() {
    LSMTree tree;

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

    return 0;
}