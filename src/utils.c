#include <errno.h>
#include <direct.h>
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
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

void get_timestamp(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    if (local == NULL) {
        if (size > 0) {
            buffer[0] = '\0';
        }
        return;
    }
    strftime(buffer, size, "%Y-%m-%d %H:%M", local);
}

int list_files(const char *dir_path) {
    DIR *dir = opendir(dir_path);
    if (dir == NULL) {
        printf("Error: could not open directory %s\n", dir_path);
        return 1;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0 ||
            strcmp(entry->d_name, ".lineage") == 0) {
            continue;
        }

        char full_path[512];
        snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, entry->d_name);

        struct stat info;
        if (stat(full_path, &info) == 0 && S_ISREG(info.st_mode)) {
            printf("%s\n", entry->d_name);
        }
    }

    closedir(dir);
    return 0;
}

int get_next_commit_number(void) {
    DIR *dir = opendir(".lineage/commits");
    if (dir == NULL) {
        printf("Not a Lineage repository. Run 'lineage init' first.\n");
        return -1;
    }

    int count = 0;
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        char full_path[512];
        snprintf(full_path, sizeof(full_path), ".lineage/commits/%s", entry->d_name);

        struct stat info;
        if (stat(full_path, &info) == 0 && S_ISDIR(info.st_mode)) {
            count++;
        }
    }

    closedir(dir);
    return count + 1;
}
