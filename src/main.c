#include <stdio.h>
#include <string.h>
#include "lineage.h"

static void print_usage(const char *program_name) {
    printf("Usage: %s <command> [args]\n\n", program_name);
    printf("Commands:\n");
    printf("  init       Initialize a new .lineage repository\n");
    printf("  commit     Save a snapshot of the current files\n");
    printf("  log        Show commit history\n");
    printf("  checkout   Restore files from a commit\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "init") == 0) {
        return cmd_init();
    } else if (strcmp(argv[1], "commit") == 0) {
        return cmd_commit();
    } else if (strcmp(argv[1], "log") == 0) {
        return cmd_log();
    } else if (strcmp(argv[1], "checkout") == 0) {
        return cmd_checkout();
    }

    printf("Unknown command: %s\n\n", argv[1]);
    print_usage(argv[0]);
    return 1;
}