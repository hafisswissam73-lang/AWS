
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

<<<<<<< HEAD
=======
"""a fonction searchBTree() permet de rechercher une clé dans un arbre B-Tree.
 Elle compare la clé recherchée avec les clés du nœud courant. Si la clé existe,
  elle retourne le nœud correspondant. Sinon,
   elle continue récursivement la recherche dans le fils approprié. 
   Si la clé n'existe pas, elle retourne NUL"""

   
// Initialize LSM Tree
>>>>>>> Stashed changes
void initLSMTree(LSMTree *tree) {
=======
int initLSMTreeWithWAL(LSMTree *tree,
                       const char *walFilename,
                       int reset) {
>>>>>>> origin/phase3-compaction

    if (tree == NULL || walFilename == NULL) {
        return 0;
    }

    // Initialisation de la MemTable
    tree->memtable.root = NULL;
    tree->memtable.size = 0;

    // Initialisation des SSTables
    tree->sstableCount = 0;
    tree->next_sstable_id = 0;
    tree->last_applied_lsn = 0;

for (int i = 0; i < MAX_SSTABLES; i++) {
    tree->sstables[i].filename[0] = '\0';
    tree->sstables[i].level = -1;
    tree->sstables[i].recordCount = 0;
}

    // Initialisation du WAL
    if (!walInit(&tree->wal, walFilename, reset)) {
        printf("Error: WAL initialization failed!\n");
        return 0;
    }

    printf("LSM Tree initialized successfully!\n");
    return 1;
}

// Ancienne fonction conservée pour les tests existants
void initLSMTree(LSMTree *tree) {
    if (!initLSMTreeWithWAL(tree, "leader.wal", 1)) {
        printf("LSM Tree initialization failed!\n");
    }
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

    int oldValue;
    WALOperation operation = searchRecord(tree, key, &oldValue)
                             ? WAL_UPDATE : WAL_INSERT;

    /* WAL first: do not modify the LSM-Tree if journal writing fails. */
    if (!walAppend(&tree->wal, operation, key, value, NULL)) {
        printf("Error: operation was not applied because WAL write failed.\n");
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
    // Search SSTables: L0 has the highest priority
for (int level = 0; level < MAX_LEVELS; level++) {

    // Search newest SSTable first within the same level
    for (int i = tree->sstableCount - 1; i >= 0; i--) {

        if (tree->sstables[i].level != level) {
            continue;
        }

        FILE *file = fopen(tree->sstables[i].filename, "r");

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

    // Record DELETE in the WAL before inserting the Tombstone.
    if (!walAppend(&tree->wal, WAL_DELETE, key, 0, NULL)) {
        printf("Error: DELETE was not applied because WAL write failed.\n");
        return 0;
    }

    return insertRecordInternal(tree, key, 0, 1);
}


/* Apply a replicated operation without writing it again to WAL */
int applyReplicatedOperation(
    LSMTree *tree,
    WALOperation operation,
    int key,
    int value
) {
    if (tree == NULL) {
        return 0;
    }

    switch (operation) {
        case WAL_INSERT:
        case WAL_UPDATE:
            return insertRecordInternal(tree, key, value, 0);

        case WAL_DELETE:
            return insertRecordInternal(tree, key, 0, 1);

        default:
            return 0;
    }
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

/* Structure temporaire pour construire le Snapshot */
typedef struct {
    int key;
    int value;
    int deleted;
} SnapshotRecord;

/* Ajouter une clé ou remplacer sa version précédente */
static int addSnapshotRecord(
    SnapshotRecord **records,
    int *count,
    int *capacity,
    int key,
    int value,
    int deleted
) {
    /* Si la clé existe déjà, on met à jour sa valeur */
    for (int i = 0; i < *count; i++) {
        if ((*records)[i].key == key) {
            (*records)[i].value = value;
            (*records)[i].deleted = deleted;
            return 1;
        }
    }

    /* Agrandir le tableau si nécessaire */
    if (*count == *capacity) {
        int newCapacity = (*capacity == 0) ? 100 : (*capacity * 2);

        SnapshotRecord *temp = realloc(
            *records,
            newCapacity * sizeof(SnapshotRecord)
        );

        if (temp == NULL) {
            return 0;
        }

        *records = temp;
        *capacity = newCapacity;
    }

    (*records)[*count].key = key;
    (*records)[*count].value = value;
    (*records)[*count].deleted = deleted;

    (*count)++;

    return 1;
}

/* Parcourir la MemTable dans l'ordre et récupérer ses données */
static int collectMemTable(
    BTreeNode *node,
    SnapshotRecord **records,
    int *count,
    int *capacity
) {
    if (node == NULL) {
        return 1;
    }

    for (int i = 0; i < node->n; i++) {
        if (!node->leaf) {
            if (!collectMemTable(
                node->children[i],
                records,
                count,
                capacity
            )) {
                return 0;
            }
        }

        if (!addSnapshotRecord(
            records,
            count,
            capacity,
            node->keys[i],
            node->values[i],
            node->deleted[i]
        )) {
            return 0;
        }
    }

    if (!node->leaf) {
        if (!collectMemTable(
            node->children[node->n],
            records,
            count,
            capacity
        )) {
            return 0;
        }
    }

    return 1;
}

/* Créer un Snapshot à partir de l'état actuel du Leader */
int createSnapshot(LSMTree *leader, const char *filename) {
    if (leader == NULL || filename == NULL || filename[0] == '\0') {
        return 0;
    }

    SnapshotRecord *records = NULL;
    int count = 0;
    int capacity = 0;

    /* 1. Lire les SSTables de la plus ancienne à la plus récente */

/* Commencer par les niveaux les moins prioritaires */
for (int level = MAX_LEVELS - 1; level >= 0; level--) {

    /* Dans chaque niveau, lire les anciennes SSTables d'abord */
    for (int i = 0; i < leader->sstableCount; i++) {

        if (leader->sstables[i].level != level) {
            continue;
        }

        FILE *file = fopen(leader->sstables[i].filename, "r");

        if (file == NULL) {
            printf("Error: Cannot open SSTable %s\n",
                   leader->sstables[i].filename);
            free(records);
            return 0;
        }

        int key, value, deleted;

        while (fscanf(file, "%d %d %d",
                      &key, &value, &deleted) == 3) {

            if (!addSnapshotRecord(
                &records, &count, &capacity,
                key, value, deleted
            )) {
                fclose(file);
                free(records);
                return 0;
            }
        }

        if (ferror(file)) {
            fclose(file);
            free(records);
            return 0;
        }

        fclose(file);
    }
}

    /* 2. Ajouter la MemTable : ses données sont les plus récentes */
    if (!collectMemTable(
        leader->memtable.root,
        &records,
        &count,
        &capacity
    )) {
        free(records);
        return 0;
    }

    /* 3. Créer le fichier Snapshot */
    FILE *snapshot = fopen(filename, "w");

    if (snapshot == NULL) {
        printf("Error: Cannot create Snapshot file!\n");
        free(records);
        return 0;
    }

    /* Le LSN indique jusqu'à quelle opération le Snapshot est valide */
    unsigned long long snapshotLSN = leader->wal.next_lsn - 1;

    fprintf(snapshot, "SNAPSHOT %llu\n", snapshotLSN);

    /* 4. Écrire uniquement les clés qui ne sont pas supprimées */
    for (int i = 0; i < count; i++) {
        if (!records[i].deleted) {
            if (fprintf(snapshot, "%d %d 0\n",
                        records[i].key,
                        records[i].value) < 0) {
                fclose(snapshot);
                free(records);
                return 0;
            }
        }
    }

    int success = (fclose(snapshot) == 0);

    free(records);

    if (!success) {
        printf("Error: Snapshot file could not be saved completely!\n");
        return 0;
    }

    printf("Snapshot created successfully! LSN = %llu\n", snapshotLSN);

    return 1;
}

/* Comparer deux enregistrements selon leur clé */
static int compareSnapshotRecords(const void *a, const void *b) {
    const SnapshotRecord *r1 = a;
    const SnapshotRecord *r2 = b;

    if (r1->key < r2->key) return -1;
    if (r1->key > r2->key) return 1;
    return 0;
}

/* Compaction de L0 et L1 vers une nouvelle SSTable L1 */
int compactLevel(LSMTree *tree) {

    if (tree == NULL) {
        return 0;
    }

    SnapshotRecord *records = NULL;
    int count = 0;
    int capacity = 0;

    int selected[MAX_SSTABLES] = {0};
    int hasL0 = 0;
    int selectedCount = 0;

    /* 1. Vérifier la présence de SSTables L0 */
    for (int i = 0; i < tree->sstableCount; i++) {
        if (tree->sstables[i].level == 0) {
            hasL0 = 1;
            break;
        }
    }

    if (!hasL0) {
        printf("No L0 SSTables to compact!\n");
        return 1;
    }

    /* 2. Lire L1 avant L0 : L0 est plus récent */
    for (int level = 1; level >= 0; level--) {

        for (int i = 0; i < tree->sstableCount; i++) {

            if (tree->sstables[i].level != level) {
                continue;
            }

            selected[i] = 1;
            selectedCount++;

            FILE *file = fopen(tree->sstables[i].filename, "r");

            if (file == NULL) {
                printf("Cannot open %s\n",
                       tree->sstables[i].filename);
                free(records);
                return 0;
            }

            int key, value, deleted;
            int scanResult;

            while ((scanResult = fscanf(
                file, "%d %d %d", &key, &value, &deleted
            )) == 3) {

                if (!addSnapshotRecord(
                    &records, &count, &capacity,
                    key, value, deleted
                )) {
                    fclose(file);
                    free(records);
                    return 0;
                }
            }

            if (scanResult != EOF || ferror(file)) {
                fclose(file);
                free(records);
                printf("Invalid or unreadable SSTable!\n");
                return 0;
            }

            fclose(file);
        }
    }

    /* 3. Trier les enregistrements par clé */
    if (count > 1) {
    qsort(records, count, sizeof(SnapshotRecord),
          compareSnapshotRecords);
    }

    /* 4. Créer la nouvelle SSTable */
    char filename[100];

    snprintf(filename, sizeof(filename),
             "sstable_%d.dat", tree->next_sstable_id);

    FILE *output = fopen(filename, "w");

    if (output == NULL) {
        free(records);
        printf("Cannot create compacted SSTable!\n");
        return 0;
    }

    int success = 1;

    for (int i = 0; i < count; i++) {
        if (fprintf(output, "%d %d %d\n",
                    records[i].key,
                    records[i].value,
                    records[i].deleted) < 0) {
            success = 0;
            break;
        }
    }

    if (fclose(output) != 0) {
        success = 0;
    }

    free(records);

    if (!success) {
        remove(filename);
        printf("Compaction write failed!\n");
        return 0;
    }

    /* 5. Supprimer les anciennes SSTables L0 et L1 */
    for (int i = 0; i < tree->sstableCount; i++) {
        if (selected[i]) {
            if (remove(tree->sstables[i].filename) != 0) {
                printf("Warning: Cannot remove %s\n",
                       tree->sstables[i].filename);
            }
        }
    }

    /* 6. Conserver les autres niveaux dans le tableau */
    int writeIndex = 0;

    for (int i = 0; i < tree->sstableCount; i++) {

        if (!selected[i]) {
            if (writeIndex != i) {
                tree->sstables[writeIndex] = tree->sstables[i];
            }
            writeIndex++;
        }
    }

    /* 7. Enregistrer la nouvelle SSTable dans L1 */
    strcpy(tree->sstables[writeIndex].filename, filename);
    tree->sstables[writeIndex].level = 1;
    tree->sstables[writeIndex].recordCount = count;

    tree->sstableCount = writeIndex + 1;
    tree->next_sstable_id++;

    printf("Compaction completed successfully!\n");
    printf("New SSTable: %s\n", filename);
    printf("Destination level: L1\n");
    printf("Records after merge: %d\n", count);
    printf("Old SSTables merged: %d\n", selectedCount);

    return 1;
}

/* Charger le Snapshot dans le Follower */
int loadSnapshot(LSMTree *follower, const char *filename) {
    if (follower == NULL || filename == NULL || filename[0] == '\0') {
        return 0;
    }

    /* Le Follower doit être vide au moment de l'initialisation */
    if (follower->sstableCount != 0 ||
    follower->memtable.root != NULL) {
        printf("Error: Follower is not empty!\n");
        return 0;
    }


    /* 1. Ouvrir le fichier Snapshot */
    FILE *input = fopen(filename, "r");

    if (input == NULL) {
        printf("Error: Cannot open Snapshot file!\n");
        return 0;
    }

    /* 2. Lire l'en-tête et récupérer le LSN */
    char header[16];
    unsigned long long snapshotLSN;

    if (fscanf(input, "%15s %llu", header, &snapshotLSN) != 2 ||
        strcmp(header, "SNAPSHOT") != 0) {
        printf("Error: Invalid Snapshot header!\n");
        fclose(input);
        return 0;
    }

    /* 3. Créer un fichier SSTable propre au Follower */
    const char *followerFile = "follower_snapshot.dat";

    FILE *output = fopen(followerFile, "w");

    if (output == NULL) {
        printf("Error: Cannot create Follower SSTable!\n");
        fclose(input);
        return 0;
    }

    int key, value, deleted;
    int recordCount = 0;
    int scanResult;

    /* 4. Copier les enregistrements dans le fichier du Follower */
    while ((scanResult = fscanf(input, "%d %d %d",
                                &key, &value, &deleted)) == 3) {

        if (fprintf(output, "%d %d %d\n",
                    key, value, deleted) < 0) {
            fclose(input);
            fclose(output);
            remove(followerFile);
            return 0;
        }

        recordCount++;
    }

    if (scanResult != EOF || ferror(input)) {
        printf("Error: Invalid Snapshot data!\n");
        fclose(input);
        fclose(output);
        remove(followerFile);
        return 0;
    }

    fclose(input);

    if (fclose(output) != 0) {
        remove(followerFile);
        return 0;
    }

   /* 5. Enregistrer le fichier dans les SSTables du Follower */
snprintf(follower->sstables[0].filename,
         sizeof(follower->sstables[0].filename),
         "%s", followerFile);

follower->sstables[0].level = 0;
follower->sstables[0].recordCount = recordCount;

follower->sstableCount = 1;
    /* 6. Mémoriser le dernier LSN du Snapshot */
    follower->last_applied_lsn = snapshotLSN;

    printf("Snapshot loaded successfully!\n");
    printf("Last applied LSN: %llu\n", follower->last_applied_lsn);
    printf("Records loaded: %d\n", recordCount);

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

    /* Vérifier la capacité maximale des SSTables */
    if (tree->sstableCount >= MAX_SSTABLES) {
        printf("Maximum number of SSTables reached!\n");
        return;
    }

    char filename[100];

    /* Générer un nom unique pour chaque SSTable */
    snprintf(filename, sizeof(filename),
         "sstable_%d.dat", tree->next_sstable_id);

    tree->next_sstable_id++;
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        printf("Error: Cannot create SSTable file!\n");
        return;
    }

    /* Écrire les données triées dans la SSTable */
    int success = writeInOrder(tree->memtable.root, file);

    if (fclose(file) != 0) {
        success = 0;
    }

    if (!success) {
        printf("Error while writing SSTable!\n");
        remove(filename);
        return;
    }

    /* Enregistrer la nouvelle SSTable au niveau L0 */
    int index = tree->sstableCount;

    strcpy(tree->sstables[index].filename, filename);
    tree->sstables[index].level = 0;
    tree->sstables[index].recordCount = tree->memtable.size;

    tree->sstableCount++;

    /* Vider la MemTable après un Flush réussi */
    freeBTree(tree->memtable.root);

    tree->memtable.root = NULL;
    tree->memtable.size = 0;
    // Check whether automatic compaction is needed
int level0Count = 0;

for (int i = 0; i < tree->sstableCount; i++) {
    if (tree->sstables[i].level == 0) {
        level0Count++;
    }
}

if (level0Count >= L0_COMPACTION_THRESHOLD) {
    printf("\nAutomatic compaction triggered!\n");
    compactLevel(tree);
}

    printf("MemTable flushed successfully!\n");
    printf("SSTable created: %s\n", filename);
    printf("SSTable level: L0\n");
    printf("Total SSTables: %d\n", tree->sstableCount);
}


// ========================================
// 13. FREE LSM TREE MEMORY
// ========================================

void freeLSMTree(LSMTree *tree) {

    if (tree == NULL) {
        return;
    }

    freeBTree(tree->memtable.root);
    walClose(&tree->wal);

    tree->memtable.root = NULL;
    tree->memtable.size = 0;

    printf("LSM Tree memory freed successfully!\n");
}
