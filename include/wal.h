#ifndef WAL_H
#define WAL_H

#include <stdio.h>

#define WAL_FILENAME_SIZE 100

typedef enum {
    WAL_INSERT = 1,
    WAL_UPDATE = 2,
    WAL_DELETE = 3
} WALOperation;

typedef struct {
    char filename[WAL_FILENAME_SIZE];
    unsigned long long next_lsn;
    FILE *file;
} WAL;

/* reset=1 creates a fresh journal; reset=0 continues an existing journal. */
int walInit(WAL *wal, const char *filename, int reset);
int walAppend(WAL *wal, WALOperation operation, int key, int value,
              unsigned long long *written_lsn);
void walClose(WAL *wal);
const char *walOperationName(WALOperation operation);

#endif
