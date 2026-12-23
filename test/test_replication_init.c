
#include <stdio.h>
#include "../include/lsm.h"

int main(void) {
    LSMTree leader;
    LSMTree follower;

    if (!initLSMTreeWithWAL(&leader, "leader.wal", 1)) {
        printf("Leader initialization failed!\n");
        return 1;
    }

    if (!initLSMTreeWithWAL(&follower, "follower.wal", 1)) {
        printf("Follower initialization failed!\n");
        freeLSMTree(&leader);
        return 1;
    }

    printf("Leader and Follower initialized successfully!\n");

    freeLSMTree(&leader);
    freeLSMTree(&follower);

    return 0;
}
