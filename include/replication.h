
#ifndef REPLICATION_H
#define REPLICATION_H

#include "lsm.h"
#include "wal.h"
#include <windows.h>

typedef struct {
    unsigned long long last_applied_lsn;
} ReplicationState;

typedef struct {
    LSMTree *leader;
    LSMTree *follower;

    ReplicationState state;

    HANDLE thread;
    HANDLE stopEvent;
    CRITICAL_SECTION mutex;

    int running;
} Replication;

int applyWALToFollower(Replication *replication);

int applyLogicalOperation(
    Replication *replication,
    WALOperation operation,
    unsigned long long lsn,
    int key,
    int value
);

int startReplication(Replication *replication);
void stopReplication(Replication *replication);

#endif
