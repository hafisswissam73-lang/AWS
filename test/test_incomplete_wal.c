#include <stdio.h>
#include "replication.h"

int main(void) {

    LSMTree leader;
    LSMTree follower;
    Replication replication = {0};

    int value;

    printf("=== INITIALIZATION ===\n");

    if (!initLSMTreeWithWAL(&leader, "incomplete_leader.wal", 1)) {
        printf("Leader initialization failed!\n");
        return 1;
    }

    if (!initLSMTreeWithWAL(&follower, "incomplete_follower.wal", 1)) {
        printf("Follower initialization failed!\n");
        freeLSMTree(&leader);
        return 1;
    }

    replication.leader = &leader;
    replication.follower = &follower;

    printf("\n=== WRITE VALID OPERATION ===\n");

    insertRecord(&leader, 10, 100);

    printf("Leader wrote LSN 1\n");

    printf("\n=== ADD INCOMPLETE WAL RECORD ===\n");

    FILE *file = fopen("incomplete_leader.wal", "a");

    if (file == NULL) {
        printf("Cannot open WAL file!\n");
        freeLSMTree(&leader);
        freeLSMTree(&follower);
        return 1;
    }

    fprintf(file, "2 INSER");
    fclose(file);

    printf("Incomplete record added: 2 INSER\n");

    printf("\n=== REPLICATE WAL ===\n");

    int result = applyWALToFollower(&replication);

    printf("Applied operations = %d\n", result);

    printf("\n=== VERIFY FOLLOWER ===\n");

    int keyFound = searchRecord(&follower, 10, &value);

    printf("Follower LSN = %llu\n", follower.last_applied_lsn);

    if (keyFound) {
        printf("Key 10 = %d\n", value);
    }

    if (result == 1 &&
        follower.last_applied_lsn == 1 &&
        keyFound && value == 100) {

        printf("\nSUCCESS: Incomplete WAL test passed!\n");

    } else {

        printf("\nFAIL: Incomplete WAL test failed!\n");

        freeLSMTree(&leader);
        freeLSMTree(&follower);
        return 1;
    }

    freeLSMTree(&leader);
    freeLSMTree(&follower);

    return 0;
}
