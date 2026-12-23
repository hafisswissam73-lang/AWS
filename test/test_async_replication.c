#include <stdio.h>
#include "replication.h"

int main(void) {

    LSMTree leader;
    LSMTree follower;

    Replication replication = {0};

    int value;
    int synchronized = 0;

    printf("=== INITIALIZATION ===\n");

    if (!initLSMTreeWithWAL(&leader, "async_leader.wal", 1)) {
        printf("Leader initialization failed!\n");
        return 1;
    }

    if (!initLSMTreeWithWAL(&follower, "async_follower.wal", 1)) {
        printf("Follower initialization failed!\n");
        freeLSMTree(&leader);
        return 1;
    }

    printf("Leader and Follower initialized\n\n");


    printf("=== INITIAL DATA ===\n");

    insertRecord(&leader, 1, 100);
    insertRecord(&leader, 2, 200);

    printf("Leader: inserted keys 1 and 2\n\n");


    printf("=== SNAPSHOT ===\n");

    if (!createSnapshot(&leader, "async_snapshot.dat")) {
        printf("Snapshot creation failed!\n");
        freeLSMTree(&leader);
        freeLSMTree(&follower);
        return 1;
    }

    if (!loadSnapshot(&follower, "async_snapshot.dat")) {
        printf("Snapshot loading failed!\n");
        freeLSMTree(&leader);
        freeLSMTree(&follower);
        return 1;
    }

    printf("Snapshot loaded. Follower LSN = %llu\n\n",
           follower.last_applied_lsn);


    printf("=== START ASYNCHRONOUS REPLICATION ===\n");

    replication.leader = &leader;
    replication.follower = &follower;

    if (!startReplication(&replication)) {
        printf("Could not start replication!\n");
        freeLSMTree(&leader);
        freeLSMTree(&follower);
        return 1;
    }


    printf("\n=== NEW LEADER OPERATIONS ===\n");

    insertRecord(&leader, 3, 300);
    insertRecord(&leader, 1, 150);
    deleteRecord(&leader, 2);

    printf("Leader performed INSERT, UPDATE and DELETE\n");
    printf("Waiting for background synchronization...\n\n");


    /* Wait until the background thread applies LSN 3, 4 and 5 */
    for (int i = 0; i < 30; i++) {

        EnterCriticalSection(&replication.mutex);

        unsigned long long currentLSN =
            follower.last_applied_lsn;

        LeaveCriticalSection(&replication.mutex);

        if (currentLSN >= 5) {
            synchronized = 1;
            break;
        }

        Sleep(100);
    }


    printf("=== STOP ASYNCHRONOUS REPLICATION ===\n");

    stopReplication(&replication);


    printf("\n=== VERIFY FOLLOWER ===\n");

    if (searchRecord(&follower, 1, &value)) {
        printf("Key 1 = %d\n", value);
    } else {
        printf("Key 1 NOT FOUND\n");
    }

    if (searchRecord(&follower, 2, &value)) {
        printf("Key 2 = %d (ERROR)\n", value);
    } else {
        printf("Key 2 NOT FOUND (correct)\n");
    }

    if (searchRecord(&follower, 3, &value)) {
        printf("Key 3 = %d\n", value);
    } else {
        printf("Key 3 NOT FOUND\n");
    }

    printf("Follower LSN = %llu\n", follower.last_applied_lsn);


    if (synchronized &&
        searchRecord(&follower, 1, &value) && value == 150 &&
        !searchRecord(&follower, 2, &value) &&
        searchRecord(&follower, 3, &value) && value == 300 &&
        follower.last_applied_lsn == 5) {

        printf("\nSUCCESS: Asynchronous replication test passed!\n");

    } else {

        printf("\nFAIL: Asynchronous replication test failed!\n");

    }


    freeLSMTree(&leader);
    freeLSMTree(&follower);

    return synchronized ? 0 : 1;
}