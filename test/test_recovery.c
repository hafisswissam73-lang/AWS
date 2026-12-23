
#include <stdio.h>
#include "lsm.h"

int main(void) {

    LSMTree tree;
    int value;

    printf("========== RECOVERY TEST ==========\n");

    /* STEP 1: Create a new database */
    printf("\n=== STEP 1: INITIALIZATION ===\n");

    if (!initLSMTreeWithWAL(&tree, "recovery_test.wal", 1)) {
        printf("Initialization failed!\n");
        return 1;
    }

    /* STEP 2: Perform operations */
    printf("\n=== STEP 2: INSERT / UPDATE / DELETE ===\n");

    if (!insertRecord(&tree, 1, 100) ||
        !insertRecord(&tree, 2, 200) ||
        !insertRecord(&tree, 1, 150) ||
        !deleteRecord(&tree, 2)) {

        printf("Operations failed!\n");
        freeLSMTree(&tree);
        return 1;
    }

    printf("Operations completed!\n");

    /* STEP 3: Simulate program shutdown */
    printf("\n=== STEP 3: SHUTDOWN ===\n");

    freeLSMTree(&tree);

    printf("Database closed.\n");

    /* STEP 4: Restart database without resetting WAL */
    printf("\n=== STEP 4: RESTART ===\n");

    if (!initLSMTreeWithWAL(&tree, "recovery_test.wal", 0)) {
        printf("Restart failed!\n");
        return 1;
    }

    /* STEP 5: Recover data */
    printf("\n=== STEP 5: RECOVERY ===\n");

    if (!recoverLSMTree(&tree)) {
        printf("Recovery failed!\n");
        freeLSMTree(&tree);
        return 1;
    }

    /* STEP 6: Verify recovered data */
    printf("\n=== STEP 6: VERIFY DATA ===\n");

    if (searchRecord(&tree, 1, &value) && value == 150) {
        printf("PASS: Key 1 = 150\n");
    } else {
        printf("FAIL: Key 1 incorrect!\n");
    }

    if (!searchRecord(&tree, 2, &value)) {
        printf("PASS: Key 2 NOT FOUND (deleted)\n");
    } else {
        printf("FAIL: Key 2 should be deleted!\n");
    }

    if (tree.last_applied_lsn == 4) {
        printf("PASS: Last LSN = 4\n");
    } else {
        printf("FAIL: Incorrect LSN = %llu\n",
               tree.last_applied_lsn);
    }

    printf("\n========== TEST FINISHED ==========\n");

    freeLSMTree(&tree);

    return 0;
}
