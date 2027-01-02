#include <stdio.h>
#include "utils.h"

int main(void) {
    char timestamp[32];
    get_timestamp(timestamp, sizeof(timestamp));
    printf("Current timestamp: %s\n", timestamp);
    return 0;
}
