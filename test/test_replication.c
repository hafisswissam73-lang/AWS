
#include <stdio.h>
#include "lsm.h"
#include "replication.h"

int main(void) {
    LSMTree leader;
    LSMTree follower;

    printf("=== INITIALIZATION ===\n");

    if (!initLSMTreeWithWAL(&leader, "leader_test.wal", 1)) {
        printf("Leader initialization failed\n");
        return 1;
    }

    if (!initLSMTreeWithWAL(&follower, "follower_test.wal", 1)) {
        printf("Follower initialization failed\n");
        freeLSMTree(&leader);
        return 1;
    }

    printf("Leader and Follower initialized\n");

    printf("\n=== INITIAL DATA ===\n");

    insertRecord(&leader, 1, 100);
    insertRecord(&leader, 2, 200);

    printf("Leader: inserted keys 1 and 2\n");

    printf("\n=== INITIAL SNAPSHOT ===\n");

    if (!createSnapshot(&leader, "snapshot_test.dat")) {
        printf("Snapshot creation failed\n");
        freeLSMTree(&leader);
        freeLSMTree(&follower);
        return 1;
    }

    if (!loadSnapshot(&follower, "snapshot_test.dat")) {
        printf("Snapshot loading failed\n");
        freeLSMTree(&leader);
        freeLSMTree(&follower);
        return 1;
    }

    printf("Snapshot transferred to Follower\n");
    printf("Follower LSN: %llu\n", follower.last_applied_lsn);

    printf("\n=== LEADER NEW OPERATIONS ===\n");

    insertRecord(&leader, 3, 300);
    insertRecord(&leader, 1, 150);
    deleteRecord(&leader, 2);

    printf("INSERT key 3, UPDATE key 1, DELETE key 2\n");

    printf("\n=== LOGICAL REPLICATION ===\n");

    Replication replication = {
        &leader,
        &follower,
        { follower.last_applied_lsn }
    };

    int applied = applyWALToFollower(&replication);

    printf("Operations applied: %d\n", applied);

    printf("\n=== VERIFY FOLLOWER ===\n");

    int value;

    if (searchRecord(&follower, 1, &value))
        printf("Key 1 = %d\n", value);
    else
        printf("Key 1 NOT FOUND\n");

    if (searchRecord(&follower, 2, &value))
        printf("Key 2 = %d\n", value);
    else
        printf("Key 2 NOT FOUND\n");

    if (searchRecord(&follower, 3, &value))
        printf("Key 3 = %d\n", value);
    else
        printf("Key 3 NOT FOUND\n");

    printf("Last Applied LSN: %llu\n", follower.last_applied_lsn);

    printf("\n=== REPLICATION AGAIN ===\n");

    applied = applyWALToFollower(&replication);

    printf("Operations applied again: %d\n", applied);

    printf("\n=== NEW OPERATIONS AFTER REPLICATION ===\n");

    insertRecord(&leader, 4, 400);
    insertRecord(&leader, 3, 350);
    deleteRecord(&leader, 1);

    printf("Leader: INSERT 4, UPDATE 3, DELETE 1\n");

    printf("\n=== REPLICATE NEW OPERATIONS ===\n");

    applied = applyWALToFollower(&replication);

    printf("New operations applied: %d\n", applied);

    printf("\n=== VERIFY NEW REPLICATION ===\n");

    if (searchRecord(&follower, 1, &value))
        printf("Key 1 = %d\n", value);
    else
        printf("Key 1 NOT FOUND\n");

    if (searchRecord(&follower, 3, &value))
        printf("Key 3 = %d\n", value);
    else
        printf("Key 3 NOT FOUND\n");

    if (searchRecord(&follower, 4, &value))
        printf("Key 4 = %d\n", value);
    else
        printf("Key 4 NOT FOUND\n");

    printf("Last Applied LSN: %llu\n", follower.last_applied_lsn);

    freeLSMTree(&leader);
    freeLSMTree(&follower);

    return 0;
}
