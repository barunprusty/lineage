#include <stdio.h>
#include "lineage.h"
#include "utils.h"

int cmd_init(void) {
    int result = make_dir(".lineage");
    if (result == 1) {
        printf("Lineage is already initialized here.\n");
        return 1;
    }
    if (result != 0) {
        printf("Error: could not create .lineage directory.\n");
        return 1;
    }

    if (make_dir(".lineage/commits") != 0) {
        printf("Error: could not create .lineage/commits directory.\n");
        return 1;
    }

    FILE *log_file = fopen(".lineage/log.txt", "w");
    if (log_file == NULL) {
        printf("Error: could not create .lineage/log.txt.\n");
        return 1;
    }
    fclose(log_file);

    printf("Initialized empty Lineage repository in .lineage/\n");
    return 0;
}

int cmd_commit(void) {
    printf("commit is not implemented yet\n");
    return 0;
}

int cmd_log(void) {
    printf("log is not implemented yet\n");
    return 0;
}

int cmd_checkout(void) {
    printf("checkout is not implemented yet\n");
    return 0;
}
