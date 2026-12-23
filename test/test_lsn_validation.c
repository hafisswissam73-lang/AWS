
#include <stdio.h>
#include "replication.h"

int main(void) {

    LSMTree follower;
    Replication replication = {0};

    int value;

    printf("=== INITIALIZATION ===\n");

    if (!initLSMTreeWithWAL(&follower, "lsn_test.wal", 1)) {
        printf("Initialization failed!\n");
        return 1;
    }

    replication.follower = &follower;

    printf("\n=== TEST 1: NORMAL LSN ===\n");

    int r1 = applyLogicalOperation(
        &replication, WAL_INSERT, 1, 10, 100
    );

    printf("Result = %d, Follower LSN = %llu\n",
           r1, follower.last_applied_lsn);


    printf("\n=== TEST 2: DUPLICATE LSN ===\n");

    int r2 = applyLogicalOperation(
        &replication, WAL_INSERT, 1, 10, 100
    );

    printf("Result = %d, Follower LSN = %llu\n",
           r2, follower.last_applied_lsn);


    printf("\n=== TEST 3: MISSING LSN ===\n");

    int r3 = applyLogicalOperation(
        &replication, WAL_INSERT, 3, 30, 300
    );

    printf("Result = %d, Follower LSN = %llu\n",
           r3, follower.last_applied_lsn);


    printf("\n=== VERIFY DATA ===\n");

    if (searchRecord(&follower, 10, &value)) {
        printf("Key 10 = %d\n", value);
    }

    if (!searchRecord(&follower, 30, &value)) {
        printf("Key 30 NOT FOUND (correct)\n");
    }


    if (r1 == 1 &&
        r2 == 0 &&
        r3 == -1 &&
        follower.last_applied_lsn == 1 &&
        searchRecord(&follower, 10, &value) && value == 100 &&
        !searchRecord(&follower, 30, &value)) {

        printf("\nSUCCESS: LSN validation test passed!\n");

    } else {

        printf("\nFAIL: LSN validation test failed!\n");
        freeLSMTree(&follower);
        return 1;
    }

    freeLSMTree(&follower);
    return 0;
}
