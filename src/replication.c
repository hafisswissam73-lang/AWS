
#include <stdio.h>
#include <string.h>
#include "replication.h"

/* Convert WAL operation name into enum */
static int parseWALOperation(
    const char *name,
    WALOperation *operation
) {
    if (strcmp(name, "INSERT") == 0) {
        *operation = WAL_INSERT;
    }
    else if (strcmp(name, "UPDATE") == 0) {
        *operation = WAL_UPDATE;
    }
    else if (strcmp(name, "DELETE") == 0) {
        *operation = WAL_DELETE;
    }
    else {
        return 0;
    }

    return 1;
}

/* Apply one logical operation on the Follower */
int applyLogicalOperation(
    Replication *replication,
    WALOperation operation,
    unsigned long long lsn,
    int key,
    int value
) {
    if (replication == NULL ||
        replication->follower == NULL) {
        return -1;
    }

    LSMTree *follower = replication->follower;

    /* Ignore already applied operations */
    if (lsn <= follower->last_applied_lsn) {
        return 0;
    }

    /* Verify LSN continuity */
    if (lsn != follower->last_applied_lsn + 1) {
        printf("LSN error: expected %llu, received %llu\n",
               follower->last_applied_lsn + 1, lsn);
        return -1;
    }

    /* Apply without writing another WAL entry */
    int result = applyReplicatedOperation(
        follower,
        operation,
        key,
        value
    );

    if (result != 1) {
        printf("Failed to apply LSN %llu\n", lsn);
        return -1;
    }

    /* Update position only after successful application */
    follower->last_applied_lsn = lsn;

    printf("Applied LSN %llu: %s key=%d\n",
           lsn, walOperationName(operation), key);

    return 1;
}

/* Read Leader WAL and apply new operations */
int applyWALToFollower(Replication *replication) {

    if (replication == NULL ||
        replication->leader == NULL ||
        replication->follower == NULL) {
        return -1;
    }

    FILE *file = fopen(
        replication->leader->wal.filename,
        "r"
    );

    if (file == NULL) {
        printf("Cannot open Leader WAL\n");
        return -1;
    }

    char line[256];
    int applied = 0;

    while (fgets(line, sizeof(line), file) != NULL) {

        /* Ignore incomplete final record */
        if (strchr(line, '\n') == NULL) {
            if (!feof(file)) {
                fclose(file);
                return -1;
            }
            break;
        }

        unsigned long long lsn;
        char operationName[16];
        int key, value;
        char extra;

        int fields = sscanf(
            line,
            "%llu %15s %d %d %c",
            &lsn,
            operationName,
            &key,
            &value,
            &extra
        );

        if (fields != 4) {
            printf("Invalid WAL record: %s", line);
            fclose(file);
            return -1;
        }

        /* Skip operations already applied */
        if (lsn <= replication->follower->last_applied_lsn) {
            continue;
        }

        WALOperation operation;

        if (!parseWALOperation(operationName, &operation)) {
            printf("Unknown operation in WAL\n");
            fclose(file);
            return -1;
        }

        int result = applyLogicalOperation(
            replication,
            operation,
            lsn,
            key,
            value
        );

        if (result < 0) {
            fclose(file);
            return -1;
        }

        if (result > 0) {
            applied++;
        }
    }

    fclose(file);

    printf("WAL Application completed: %d operations applied\n",
           applied);

    return applied;
}
