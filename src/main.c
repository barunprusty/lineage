#include <stdio.h>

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

    print_usage(argv[0]);
    return 0;
}
