#include <errno.h>
#include <direct.h>
#include "utils.h"

int make_dir(const char *path) {
    if (mkdir(path) == 0) {
        return 0;
    }
    if (errno == EEXIST) {
        return 1;
    }
    return -1;
}
