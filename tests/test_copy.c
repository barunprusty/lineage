#include <stdio.h>
#include "utils.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <source> <destination>\n", argv[0]);
        return 1;
    }

    if (copy_file(argv[1], argv[2]) != 0) {
        return 1;
    }

    printf("Copied %s to %s\n", argv[1], argv[2]);
    return 0;
}
