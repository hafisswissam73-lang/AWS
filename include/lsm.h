
#ifndef LSM_H
#define LSM_H

#define MEMTABLE_CAPACITY 100              //on stocke dans disque si memtable est saturee
#define MAX_LEVELS 4                      //4 etage dant disque 

// Structure representing one record
typedef struct {                          //donner contient key et value
    int key;
    int value;
} Record;

// MemTable structure
typedef struct {
    Record records[MEMTABLE_CAPACITY];
    int size;
} MemTable;

// SSTable structure
typedef struct {
    char filename[100]; 
    int level;
    int recordCount; // combien de keyvalues compose
} SSTable;

// Main LSM Tree structure
typedef struct {
    MemTable memtable;
    SSTable levels[MAX_LEVELS];
    int levelCount; 
} LSMTree;



// Function declarations
void initLSMTree(LSMTree *tree);
int insertRecord(LSMTree *tree, int key, int value);
int searchRecord(LSMTree *tree, int key, int *value);
void sortMemTable(MemTable *memtable);
void flushMemTable(LSMTree *tree);
void freeLSMTree(LSMTree *tree);

#endif
  