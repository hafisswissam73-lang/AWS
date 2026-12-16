
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/lsm.h"

<<<<<<< Updated upstream
// Function prototypes
BTreeNode *createNode(int leaf);
BTreeNode *searchBTree(BTreeNode *node, int key);
void splitChild(BTreeNode *parent, int index);
void insertNonFull(BTreeNode *node, int key, int value, int deleted);
void freeBTree(BTreeNode *node);
int writeInOrder(BTreeNode *node, FILE *file);

static int insertRecordInternal(LSMTree *tree, int key,
                                int value, int deleted);

// ========================================
// 1. CREATE A NEW B-TREE NODE
// ========================================

BTreeNode *createNode(int leaf) {

=======
// Create a new B-Tree node
BTreeNode *createNode(int leaf) { //creation dune node si leaf=0 ila des children si 1 aucune children
>>>>>>> Stashed changes
    BTreeNode *node = malloc(sizeof(BTreeNode));

    if (node == NULL) { // si ram est plain neturn null
        return NULL;
    }

    node->n = 0; // la 1er node node ma3ndha htta key
    node->leaf = leaf;  // node avec aucune children

    for (int i = 0; i < MAX_CHILDREN; i++) {
        node->children[i] = NULL;
    }

    for (int i = 0; i < MAX_KEYS; i++) {
        node->deleted[i] = 0;
    }

    return node;
}

<<<<<<< Updated upstream
// ========================================
// 2. SEARCH INSIDE B-TREE
// ========================================

BTreeNode *searchBTree(BTreeNode *node, int key) {

    if (node == NULL) {
=======
"""
La fonction createNode() permet de créer et d’initialiser 
un nouveau nœud de l’arbre B-Tree en mémoire, 
en définissant son nombre de clés, son type (feuille ou non) """


// Search inside B-Tree
BTreeNode *searchBTree(BTreeNode *node, int key) { //cherche key  et recupere adress node 
    if (node == NULL) { //si ona vait pas un noeud 
>>>>>>> Stashed changes
        return NULL;
    }

    int i = 0;

    while (i < node->n && key > node->keys[i]) {   // comparer le key avec keys disponible
        i++;
    }

    if (i < node->n && key == node->keys[i]) {  //si on trouve key on va recuperer node qui contien key
        return node;
    }

    if (node->leaf) { //si ona dans node leaf et on trouve key  
        return NULL;
    }

    return searchBTree(node->children[i], key);
}

<<<<<<< Updated upstream
// ========================================
// 3. INITIALIZE LSM TREE
// ========================================

=======
"""a fonction searchBTree() permet de rechercher une clé dans un arbre B-Tree.
 Elle compare la clé recherchée avec les clés du nœud courant. Si la clé existe,
  elle retourne le nœud correspondant. Sinon,
   elle continue récursivement la recherche dans le fils approprié. 
   Si la clé n'existe pas, elle retourne NUL"""

   
// Initialize LSM Tree
>>>>>>> Stashed changes
void initLSMTree(LSMTree *tree) {

    tree->memtable.root = NULL;
    tree->memtable.size = 0;
    tree->levelCount = 0;

    for (int i = 0; i < MAX_LEVELS; i++) {

        tree->levels[i].filename[0] = '\0';
        tree->levels[i].level = i;
        tree->levels[i].recordCount = 0;
    }

    printf("LSM Tree initialized successfully!\n");
}

// ========================================
// 4. SPLIT A FULL B-TREE CHILD
// ========================================

void splitChild(BTreeNode *parent, int index) {

    BTreeNode *y = parent->children[index];
    BTreeNode *z = createNode(y->leaf);

    if (z == NULL) {
        return;
    }

    z->n = T - 1;

    for (int j = 0; j < T - 1; j++) {

        z->keys[j] = y->keys[j + T];
        z->values[j] = y->values[j + T];
        z->deleted[j] = y->deleted[j + T];
    }

    if (!y->leaf) {

        for (int j = 0; j < T; j++) {

            z->children[j] = y->children[j + T];
            y->children[j + T] = NULL;
        }
    }

    y->n = T - 1;

    for (int j = parent->n; j >= index + 1; j--) {
        parent->children[j + 1] = parent->children[j];
    }

    parent->children[index + 1] = z;

    for (int j = parent->n - 1; j >= index; j--) {

        parent->keys[j + 1] = parent->keys[j];
        parent->values[j + 1] = parent->values[j];
        parent->deleted[j + 1] = parent->deleted[j];
    }

    parent->keys[index] = y->keys[T - 1];
    parent->values[index] = y->values[T - 1];
    parent->deleted[index] = y->deleted[T - 1];

    parent->n++;
}

<<<<<<< Updated upstream
// ========================================
// 5. INSERT INTO A NON-FULL NODE
// ========================================

void insertNonFull(BTreeNode *node, int key,
                   int value, int deleted) {

=======

""" a fonction splitChild() permet de diviser un nœud enfant plein en deux nœuds. 
Elle transfère la moitié des clés et des enfants vers un nouveau nœud,
 puis elle remonte la clé médiane vers 
 le parent afin de maintenir les propriétés du B-Tre"""


// Insert into a non-full node
void insertNonFull(BTreeNode *node, int key, int value) {
>>>>>>> Stashed changes
    int i = node->n - 1;

    if (node->leaf) {

        while (i >= 0 && key < node->keys[i]) {

            node->keys[i + 1] = node->keys[i];
            node->values[i + 1] = node->values[i];
            node->deleted[i + 1] = node->deleted[i];

            i--;
        }

        node->keys[i + 1] = key;
        node->values[i + 1] = value;
        node->deleted[i + 1] = deleted;

        node->n++;

    } else {

        while (i >= 0 && key < node->keys[i]) {
            i--;
        }

        i++;

        if (node->children[i]->n == MAX_KEYS) {

            splitChild(node, i);

            if (key > node->keys[i]) {
                i++;
            }
        }

        insertNonFull(node->children[i], key, value, deleted);
    }
}

// ========================================
// 6. INTERNAL INSERT FUNCTION
// ========================================

static int insertRecordInternal(LSMTree *tree, int key,
                                int value, int deleted) {

    // Check if key already exists in MemTable
    BTreeNode *found = searchBTree(tree->memtable.root, key);

    if (found != NULL) {

        for (int i = 0; i < found->n; i++) {

            if (found->keys[i] == key) {

                found->values[i] = value;
                found->deleted[i] = deleted;

                return 1;
            }
        }
    }

    // Flush if MemTable is full
    if (tree->memtable.size >= MEMTABLE_CAPACITY) {

        flushMemTable(tree);

        if (tree->memtable.size >= MEMTABLE_CAPACITY) {

            printf("MemTable is full! Cannot insert.\n");
            return 0;
        }
    }

    // If B-Tree is empty
    if (tree->memtable.root == NULL) {

        tree->memtable.root = createNode(1);

        if (tree->memtable.root == NULL) {
            return 0;
        }

        tree->memtable.root->keys[0] = key;
        tree->memtable.root->values[0] = value;
        tree->memtable.root->deleted[0] = deleted;
        tree->memtable.root->n = 1;

    } else {

        BTreeNode *root = tree->memtable.root;

        // If root is full
        if (root->n == MAX_KEYS) {

            BTreeNode *newRoot = createNode(0);

            if (newRoot == NULL) {
                return 0;
            }

            newRoot->children[0] = root;

            splitChild(newRoot, 0);

            if (key > newRoot->keys[0]) {

                insertNonFull(newRoot->children[1],
                              key, value, deleted);

            } else {

                insertNonFull(newRoot->children[0],
                              key, value, deleted);
            }

            tree->memtable.root = newRoot;

        } else {

            insertNonFull(root, key, value, deleted);
        }
    }

    tree->memtable.size++;

    // Automatic flush
    if (tree->memtable.size >= MEMTABLE_CAPACITY) {
        flushMemTable(tree);
    }

    return 1;
}

// ========================================
// 7. INSERT A NORMAL RECORD
// ========================================

int insertRecord(LSMTree *tree, int key, int value) {

    if (tree == NULL) {
        return 0;
    }

    return insertRecordInternal(tree, key, value, 0);
}

// ========================================
// 8. SEARCH IN MEMTABLE AND SSTABLES
// ========================================

int searchRecord(LSMTree *tree, int key, int *value) {

    if (tree == NULL || value == NULL) {
        return 0;
    }

    // Search in MemTable first
    BTreeNode *found = searchBTree(tree->memtable.root, key);

    if (found != NULL) {

        for (int i = 0; i < found->n; i++) {

            if (found->keys[i] == key) {

                // Check Tombstone
                if (found->deleted[i] == 1) {
                    return 0;
                }

                *value = found->values[i];
                return 1;
            }
        }
    }

    // Search SSTables from newest to oldest
    for (int i = tree->levelCount - 1; i >= 0; i--) {

        FILE *file = fopen(tree->levels[i].filename, "r");

        if (file == NULL) {
            continue;
        }

        int fileKey;
        int fileValue;
        int fileDeleted;

        while (fscanf(file, "%d %d %d",
                      &fileKey, &fileValue, &fileDeleted) == 3) {

            if (fileKey == key) {

                fclose(file);

                if (fileDeleted == 1) {
                    return 0;
                }

                *value = fileValue;
                return 1;
            }
        }

        fclose(file);
    }

    return 0;
}

// ========================================
// 9. DELETE WITH TOMBSTONE
// ========================================

int deleteRecord(LSMTree *tree, int key) {

    if (tree == NULL) {
        return 0;
    }

    int value;

    // Check if key exists
    if (!searchRecord(tree, key, &value)) {

        printf("Key not found! Cannot delete.\n");
        return 0;
    }

    // Insert Tombstone
    return insertRecordInternal(tree, key, 0, 1);
}

// ========================================
// 10. WRITE RECORDS IN SORTED ORDER
// ========================================

int writeInOrder(BTreeNode *node, FILE *file) {

    if (node == NULL) {
        return 1;
    }

    for (int i = 0; i < node->n; i++) {

        if (!node->leaf) {

            if (!writeInOrder(node->children[i], file)) {
                return 0;
            }
        }

        // Format: key value deleted
        if (fprintf(file, "%d %d %d\n",
                    node->keys[i],
                    node->values[i],
                    node->deleted[i]) < 0) {

            return 0;
        }
    }

    if (!node->leaf) {

        if (!writeInOrder(node->children[node->n], file)) {
            return 0;
        }
    }

    return 1;
}

// ========================================
// 11. FREE B-TREE MEMORY
// ========================================

void freeBTree(BTreeNode *node) {

    if (node == NULL) {
        return;
    }

    if (!node->leaf) {

        for (int i = 0; i <= node->n; i++) {
            freeBTree(node->children[i]);
        }
    }

    free(node);
}

// ========================================
// 12. FLUSH MEMTABLE INTO SSTABLE
// ========================================

void flushMemTable(LSMTree *tree) {

    if (tree == NULL || tree->memtable.root == NULL) {

        printf("MemTable is empty! Nothing to flush.\n");
        return;
    }

    if (tree->levelCount >= MAX_LEVELS) {

        printf("Maximum number of levels reached!\n");
        return;
    }

    char filename[100];

    snprintf(filename, sizeof(filename),
             "sstable_%d.dat", tree->levelCount);

    FILE *file = fopen(filename, "w");

    if (file == NULL) {

        printf("Error: Cannot create SSTable file!\n");
        return;
    }

    int success = writeInOrder(tree->memtable.root, file);

    if (fclose(file) != 0) {
        success = 0;
    }

    if (!success) {

        printf("Error while writing SSTable!\n");
        return;
    }

    strcpy(tree->levels[tree->levelCount].filename, filename);

    tree->levels[tree->levelCount].recordCount =
        tree->memtable.size;

    tree->levelCount++;

    // Clear MemTable after successful flush
    freeBTree(tree->memtable.root);

    tree->memtable.root = NULL;
    tree->memtable.size = 0;

    printf("MemTable flushed successfully!\n");
    printf("SSTable created: %s\n", filename);
}

// ========================================
// 13. FREE LSM TREE MEMORY
// ========================================

void freeLSMTree(LSMTree *tree) {

    if (tree == NULL) {
        return;
    }

    freeBTree(tree->memtable.root);

    tree->memtable.root = NULL;
    tree->memtable.size = 0;

    printf("LSM Tree memory freed successfully!\n");
}
