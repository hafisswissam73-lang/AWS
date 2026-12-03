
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

// Sort MemTable by key using Bubble Sort (nrtbo memtable 3la hsab key)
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


void flushMemTable(LSMTree *tree) {

    // 1. Check if MemTable is empty
    if (tree->memtable.size == 0) {
        printf("MemTable is empty! Nothing to flush.\n");
        return;
    }

    // 2. Check if all levels are occupied
    if (tree->levelCount >= MAX_LEVELS) {
        printf("Maximum number of levels reached!\n");
        return;
    }

    // 3. Sort MemTable before writing
    sortMemTable(&tree->memtable);
   // 4. Generate SSTable filename
    char filename[100];

    snprintf(filename, sizeof(filename),
             "sstable_%d.dat", tree->levelCount);
         // 5. Open file for writing
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        printf("Error: Cannot create SSTable file!\n");
        return;
    }
     
// 6. Write records into SSTable
    int success = 1;

    for (int i = 0; i < tree->memtable.size; i++) {

        if (fprintf(file, "%d %d\n",
                    tree->memtable.records[i].key,
                    tree->memtable.records[i].value) < 0) {
            success = 0;
            break;
        }
    }

    // 7. Close the file
    if (fclose(file) != 0) {
        success = 0;
    }

    if (!success) {
        printf("Error while writing SSTable!\n");
        return;
    }

    // 8. Update SSTable metadata
    strcpy(tree->levels[tree->levelCount].filename, filename);

    tree->levels[tree->levelCount].recordCount =
        tree->memtable.size;

    tree->levelCount++;

    // 9. Clear MemTable after successful flush
    tree->memtable.size = 0;

    printf("MemTable flushed successfully!\n");
    printf("SSTable created: %s\n", filename);
}
}