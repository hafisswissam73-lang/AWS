
#ifndef REPLICATION_H
#define REPLICATION_H

#include "lsm.h"
#include "wal.h"

typedef struct {
    unsigned long long last_applied_lsn;
} ReplicationState;

typedef struct {
    LSMTree *leader;
    LSMTree *follower;
    ReplicationState state;
} Replication;

int applyWALToFollower(Replication *replication);
int applyLogicalOperation(
    Replication *replication,
    WALOperation operation,
    unsigned long long lsn,
    int key,
    int value
);

#endif
