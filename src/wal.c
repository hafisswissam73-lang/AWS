#include <stdio.h>
#include <string.h>
#include "../include/wal.h"

const char *walOperationName(WALOperation operation) {
    switch (operation) {
        case WAL_INSERT: return "INSERT";
        case WAL_UPDATE: return "UPDATE";
        case WAL_DELETE: return "DELETE";
        default: return "UNKNOWN";
    }
}

int walInit(WAL *wal, const char *filename, int reset) {
    if (wal == NULL || filename == NULL || filename[0] == '\0') {
        return 0;
    }

    if (strlen(filename) >= sizeof(wal->filename)) {
        return 0;
    }

    wal->file = NULL;
    wal->next_lsn = 1;
    strcpy(wal->filename, filename);

    wal->file = fopen(filename, reset ? "w" : "a+");
    if (wal->file == NULL) {
        return 0;
    }

    /* When reopening an existing WAL, continue after its last valid LSN. */
    if (!reset) {
        unsigned long long lsn;
        char operation[16];
        int key, value;
        rewind(wal->file);
        while (fscanf(wal->file, "%llu %15s %d %d", &lsn,
                      operation, &key, &value) == 4) {
            if (lsn >= wal->next_lsn) {
                wal->next_lsn = lsn + 1;
            }
        }
        clearerr(wal->file);
    }

    fseek(wal->file, 0, SEEK_END);
    return 1;
}

int walAppend(WAL *wal, WALOperation operation, int key, int value,
              unsigned long long *written_lsn) {
    if (wal == NULL || wal->file == NULL || operation < WAL_INSERT ||
        operation > WAL_DELETE) {
        return 0;
    }

    unsigned long long lsn = wal->next_lsn;
    if (fprintf(wal->file, "%llu %s %d %d\n", lsn,
                walOperationName(operation), key, value) < 0) {
        return 0;
    }

    /* Flush the journal to the C runtime before changing the MemTable. */
    if (fflush(wal->file) != 0) {
        return 0;
    }

    wal->next_lsn++;
    if (written_lsn != NULL) {
        *written_lsn = lsn;
    }
    return 1;
}

void walClose(WAL *wal) {
    if (wal != NULL && wal->file != NULL) {
        fclose(wal->file);
        wal->file = NULL;
    }
}
