
#ifndef LSM_H
#define LSM_H
#define MEMTABLE_CAPACITY 100 //capacity de memtable
#define MAX_LEVELS 4           //4 les niveau chaque niveu peut contenir 0 ou 1 ou 3 des sstable
#define MAX_KEYS (2 * T - 1) 
#define MAX_CHILDREN (2 * T)

// B-Tree Node
typedef struct BTreeNode {
    int keys[MAX_KEYS];
    int values[MAX_KEYS];
    int deleted[MAX_KEYS];  // 0 = normal, 1 = Tombstone
    struct BTreeNode *children[MAX_CHILDREN];
    int n;        // key disponible
    int leaf;
} BTreeNode;

// MemTable using B-Tree
typedef struct {
    BTreeNode *root;
    int size;
} MemTable;

// SSTable structure
typedef struct {
    char filename[100];
    int level;
    int recordCount;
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
void flushMemTable(LSMTree *tree);
void freeLSMTree(LSMTree *tree);
int deleteRecord(LSMTree *tree, int key);

#endif
