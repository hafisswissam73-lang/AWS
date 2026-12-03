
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

// Insert a record
int insertRecord(LSMTree *tree, int key, int value) {

    for (int i = 0; i < tree->memtable.size; i++) {
        if (tree->memtable.records[i].key == key) {
            tree->memtable.records[i].value = value;
            return 1;
        }
    }

    if (tree->memtable.size >= MEMTABLE_CAPACITY) {
        printf("MemTable is full!\n");
        return 0;
    }

    int i = tree->memtable.size;

    tree->memtable.records[i].key = key;
    tree->memtable.records[i].value = value;

    tree->memtable.size++;

    return 1;
}

// Search in MemTable
int searchRecord(LSMTree *tree, int key, int *value) {

    for (int i = 0; i < tree->memtable.size; i++) {
        if (tree->memtable.records[i].key == key) {
            *value = tree->memtable.records[i].value;
            return 1;
        }
    }

    return 0;
}

// Sort MemTable by key using Bubble Sort
void sortMemTable(MemTable *memtable) {

    Record temp;

    for (int i = 0; i < memtable->size - 1; i++) {
        for (int j = 0; j < memtable->size - i - 1; j++) {

            if (memtable->records[j].key >
                memtable->records[j + 1].key) {

                temp = memtable->records[j];
                memtable->records[j] = memtable->records[j + 1];
                memtable->records[j + 1] = temp;
            }
        }
    }
}
void flushMemTable(LSMTree *tree) {

}