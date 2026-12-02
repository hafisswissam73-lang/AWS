
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/lsm.h"

// Initialize the LSM Tree
void initLSMTree(LSMTree *tree) {
    tree->memtable.size = 0;
    tree->levelCount = 0;

    for (int i = 0; i < MAX_LEVELS; i++) {
        tree->levels[i].filename[0] = '\0';
        tree->levels[i].level = i;
        tree->levels[i].recordCount = 0;
    }

    printf("LSM Tree initialized successfully!\n");
}


int insertRecord(LSMTree *tree, int key, int value) {

    // Check if the key already exists in MemTable
    for (int i = 0; i < tree->memtable.size; i++) {

        if (tree->memtable.records[i].key == key) {
            tree->memtable.records[i].value = value;
            return 1;
        }
    }

    // Check if MemTable is full
    if (tree->memtable.size >= MEMTABLE_CAPACITY) {
        printf("MemTable is full!\n");
        return 0;
    }

    // Insert new record
    int i = tree->memtable.size;

    tree->memtable.records[i].key = key;
    tree->memtable.records[i].value = value;

    tree->memtable.size++;

    return 1;
}
    //search
int searchRecord(LSMTree *tree, int key, int *value) {

    for (int i = 0; i < tree->memtable.size; i++) {

        if (tree->memtable.records[i].key == key) {

            *value = tree->memtable.records[i].value;
            return 1;
        }
    }

    return 0;
}