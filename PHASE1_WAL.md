# Phase 1 — WAL and LSN

## What was added
- `include/wal.h`: WAL operations, journal structure, and function declarations.
- `src/wal.c`: journal initialization, sequential LSN assignment, append, flush, and close.
- `LSMTree` now owns a WAL instance.
- `initLSMTree()` creates a fresh `leader.wal` journal.
- `insertRecord()` writes INSERT or UPDATE to the WAL before changing the MemTable.
- `deleteRecord()` writes DELETE before inserting the Tombstone.
- `freeLSMTree()` closes the journal.
- `test/test_wal.c`: verifies INSERT, UPDATE, DELETE and the resulting WAL sequence.

## Build and run
From the project root, use:

```bash
gcc -std=c11 -Wall -Wextra -Iinclude test/test_lsm.c src/lsm.c src/wal.c -o test_lsm.exe
./test_lsm.exe

gcc -std=c11 -Wall -Wextra -Iinclude test/test_wal.c src/lsm.c src/wal.c -o test_wal.exe
./test_wal.exe
```

On Windows PowerShell, run `./test_lsm.exe` and `./test_wal.exe`.

## WAL format
Each line has four fields:

```text
LSN OPERATION KEY VALUE
```

Example:

```text
1 INSERT 10 100
2 INSERT 20 200
3 UPDATE 10 500
4 DELETE 20 0
```

`leader.wal` is created in the current working directory. The current initialization deliberately starts a fresh journal each time `initLSMTree()` is called. Persistent recovery and WAL replay are not implemented yet; they belong to later phases.

## Important build note
The current B-Tree implementation used by the LSM-Tree is inside `src/lsm.c`. Do not add `src/btree.c` to these commands yet; that separate file is incomplete in the supplied project.
