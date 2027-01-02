#include <errno.h>
#include <direct.h>
#include <stdio.h>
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

int copy_file(const char *src_path, const char *dest_path) {
    FILE *src = fopen(src_path, "rb");
    if (src == NULL) {
        printf("Error: could not open source file %s\n", src_path);
        return 1;
    }

    FILE *dest = fopen(dest_path, "wb");
    if (dest == NULL) {
        printf("Error: could not open destination file %s\n", dest_path);
        fclose(src);
        return 1;
    }

    char buffer[4096];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), src)) > 0) {
        if (fwrite(buffer, 1, bytes_read, dest) != bytes_read) {
            printf("Error: could not write to %s\n", dest_path);
            fclose(src);
            fclose(dest);
            return 1;
        }
    }

    if (ferror(src)) {
        printf("Error: could not read from %s\n", src_path);
        fclose(src);
        fclose(dest);
        return 1;
    }

    fclose(src);
    fclose(dest);
    return 0;
}
