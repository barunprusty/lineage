#include <stdio.h>
#include "utils.h"

int main(void) {
    int next = get_next_commit_number();
    if (next == -1) {
        return 1;
    }

    printf("Next commit number: %d\n", next);
    return 0;
}
