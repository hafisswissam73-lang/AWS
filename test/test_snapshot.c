
#include <stdio.h>
#include "../include/lsm.h"

int main(void) {
    LSMTree leader;
    LSMTree follower;
    int value;

    /* 1. Initialiser le Leader */
    if (!initLSMTreeWithWAL(&leader, "leader.wal", 1)) {
        return 1;
    }

    /* 2. Ajouter des données au Leader */
    insertRecord(&leader, 10, 100);
    insertRecord(&leader, 20, 200);
    insertRecord(&leader, 30, 300);

    /* 3. Créer le Snapshot */
    if (!createSnapshot(&leader, "snapshot.dat")) {
        printf("Snapshot creation failed!\n");
        freeLSMTree(&leader);
        return 1;
    }

    /* 4. Initialiser le Follower */
    if (!initLSMTreeWithWAL(&follower, "follower.wal", 1)) {
        freeLSMTree(&leader);
        return 1;
    }

    /* 5. Charger le Snapshot dans le Follower */
    if (!loadSnapshot(&follower, "snapshot.dat")) {
        printf("Snapshot loading failed!\n");
        freeLSMTree(&leader);
        freeLSMTree(&follower);
        return 1;
    }

    /* 6. Vérifier les données du Follower */
    printf("\n--- Verification du Follower ---\n");

    if (searchRecord(&follower, 10, &value))
        printf("Key 10 = %d\n", value);

    if (searchRecord(&follower, 20, &value))
        printf("Key 20 = %d\n", value);

    if (searchRecord(&follower, 30, &value))
        printf("Key 30 = %d\n", value);

    printf("\nFollower last applied LSN: %llu\n",
           follower.last_applied_lsn);

    /* 7. Libérer la mémoire */
    freeLSMTree(&leader);
    freeLSMTree(&follower);

    return 0;
}
