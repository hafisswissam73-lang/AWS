#include <stdio.h>
#include "replication.h"

int main(void) {

    LSMTree leader;
    LSMTree follower;
    Replication replication = {0};

    int value;

    printf("=== INITIALIZATION ===\n");

    if (!initLSMTreeWithWAL(&leader, "recovery_leader.wal", 1))
        return 1;

    if (!initLSMTreeWithWAL(&follower, "recovery_follower.wal", 1)) {
        freeLSMTree(&leader);
        return 1;
    }

    replication.leader = &leader;
    replication.follower = &follower;

    printf("\n=== INITIAL DATA ===\n");

    insertRecord(&leader, 1, 100);
    insertRecord(&leader, 2, 200);

    printf("Leader inserted keys 1 and 2\n");

    printf("\n=== INITIAL SNAPSHOT ===\n");

    if (!createSnapshot(&leader, "recovery_initial.dat") ||
        !loadSnapshot(&follower, "recovery_initial.dat")) {
        printf("Initial snapshot failed!\n");
        freeLSMTree(&leader);
        freeLSMTree(&follower);
        return 1;
    }

    printf("Follower LSN = %llu\n", follower.last_applied_lsn);

    printf("\n=== FIRST REPLICATION ===\n");

    insertRecord(&leader, 3, 300);
    insertRecord(&leader, 1, 150);
    deleteRecord(&leader, 2);

    if (applyWALToFollower(&replication) < 0) {
        printf("First replication failed!\n");
        freeLSMTree(&leader);
        freeLSMTree(&follower);
        return 1;
    }

    printf("Follower LSN = %llu\n", follower.last_applied_lsn);

    printf("\n=== SAVE RECOVERY CHECKPOINT ===\n");

    if (!createSnapshot(&leader, "recovery_checkpoint.dat")) {
        printf("Checkpoint creation failed!\n");
        freeLSMTree(&leader);
        freeLSMTree(&follower);
        return 1;
    }

    printf("Checkpoint saved successfully!\n");

    printf("\n=== STOP FOLLOWER ===\n");

    freeLSMTree(&follower);

    printf("\n=== RESTART FOLLOWER ===\n");

    if (!initLSMTreeWithWAL(&follower, "recovery_follower.wal", 1)) {
        printf("Follower restart failed!\n");
        freeLSMTree(&leader);
        return 1;
    }

    replication.follower = &follower;

    printf("\n=== RESTORE CHECKPOINT ===\n");

    if (!loadSnapshot(&follower, "recovery_checkpoint.dat")) {
        printf("Checkpoint restoration failed!\n");
        freeLSMTree(&leader);
        freeLSMTree(&follower);
        return 1;
    }

    printf("Recovered Follower LSN = %llu\n",
           follower.last_applied_lsn);

    printf("\n=== NEW LEADER OPERATIONS ===\n");

    insertRecord(&leader, 4, 400);
    insertRecord(&leader, 3, 350);
    deleteRecord(&leader, 1);

    printf("Leader performed operations at LSN 6, 7 and 8\n");

    printf("\n=== REPLICATION AFTER RECOVERY ===\n");

    int applied = applyWALToFollower(&replication);

    if (applied < 0) {
        printf("Replication after recovery failed!\n");
        freeLSMTree(&leader);
        freeLSMTree(&follower);
        return 1;
    }

    printf("\n=== VERIFY RECOVERED FOLLOWER ===\n");

    printf("Key 1: ");
    if (searchRecord(&follower, 1, &value))
        printf("%d (ERROR)\n", value);
    else
        printf("NOT FOUND (correct)\n");

    printf("Key 2: ");
    if (searchRecord(&follower, 2, &value))
        printf("%d (ERROR)\n", value);
    else
        printf("NOT FOUND (correct)\n");

    printf("Key 3: ");
    if (searchRecord(&follower, 3, &value))
        printf("%d\n", value);
    else
        printf("NOT FOUND\n");

    printf("Key 4: ");
    if (searchRecord(&follower, 4, &value))
        printf("%d\n", value);
    else
        printf("NOT FOUND\n");

    printf("Final Follower LSN = %llu\n",
           follower.last_applied_lsn);

    int success =
        applied == 3 &&
        follower.last_applied_lsn == 8 &&
        !searchRecord(&follower, 1, &value) &&
        !searchRecord(&follower, 2, &value) &&
        searchRecord(&follower, 3, &value) && value == 350 &&
        searchRecord(&follower, 4, &value) && value == 400;

    if (success)
        printf("\nSUCCESS: Follower recovery test passed!\n");
    else
        printf("\nFAIL: Follower recovery test failed!\n");

    freeLSMTree(&leader);
    freeLSMTree(&follower);

    return success ? 0 : 1;
}
