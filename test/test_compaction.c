
#include <stdio.h>
#include "lsm.h"

int main(void) {
    LSMTree tree;
    int value;

    initLSMTree(&tree);

    // Test 1: Insert and flush
    insertRecord(&tree, 10, 100);
    flushMemTable(&tree);

    // Test 2: Update and flush
    insertRecord(&tree, 10, 200);
    flushMemTable(&tree);

    // Test 3: Insert and delete key 20
    insertRecord(&tree, 20, 300);
    flushMemTable(&tree);

    deleteRecord(&tree, 20);
    flushMemTable(&tree);

    printf("\n--- BEFORE COMPACTION ---\n");
    printf("SSTables: %d\n", tree.sstableCount);

    // Test 4: Compact L0 into L1
    if (!compactLevel(&tree)) {
        printf("FAIL: Compaction failed!\n");
        freeLSMTree(&tree);
        return 1;
    }

    printf("\n--- AFTER COMPACTION ---\n");

    // Test 5: Verify updated value
    if (!searchRecord(&tree, 10, &value) || value != 200) {
        printf("FAIL: Incorrect value for key 10!\n");
        freeLSMTree(&tree);
        return 1;
    }

    printf("PASS: Key 10 = %d\n", value);

    // Test 6: Verify deleted key remains invisible
    if (searchRecord(&tree, 20, &value)) {
        printf("FAIL: Deleted key 20 is visible!\n");
        freeLSMTree(&tree);
        return 1;
    }

    printf("PASS: Deleted key 20 remains invisible\n");

    // Test 7: Verify destination level
    if (tree.sstableCount != 1 || tree.sstables[0].level != 1) {
        printf("FAIL: Incorrect SSTable metadata!\n");
        freeLSMTree(&tree);
        return 1;
    }

    printf("PASS: One SSTable at level L1\n");
    printf("\nALL COMPACTION TESTS PASSED!\n");

    freeLSMTree(&tree);
    return 0;
}
