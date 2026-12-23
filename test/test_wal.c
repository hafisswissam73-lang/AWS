#include <stdio.h>
#include "../include/lsm.h"

int main(void) {
    LSMTree leader;
    int value = 0;

    initLSMTree(&leader);

    if (!insertRecord(&leader, 10, 100) ||
        !insertRecord(&leader, 20, 200) ||
        !insertRecord(&leader, 10, 500) ||
        !deleteRecord(&leader, 20)) {
        fprintf(stderr, "A test operation failed.\n");
        freeLSMTree(&leader);
        return 1;
    }

    if (!searchRecord(&leader, 10, &value) || value != 500) {
        fprintf(stderr, "UPDATE verification failed.\n");
        freeLSMTree(&leader);
        return 1;
    }

    if (searchRecord(&leader, 20, &value)) {
        fprintf(stderr, "DELETE verification failed.\n");
        freeLSMTree(&leader);
        return 1;
    }

    printf("WAL test operations completed. Inspect leader.wal for LSN 1..4.\n");
    freeLSMTree(&leader);
    return 0;
}
