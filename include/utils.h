#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

/* Returns 0 on success, 1 if the folder already exists, -1 on error. */
int make_dir(const char *path);

/* Copies a file in binary chunks. Returns 0 on success, 1 on failure. */
int copy_file(const char *src_path, const char *dest_path);

/* Fills buffer with local date and time formatted as "YYYY-MM-DD HH:MM". */
void get_timestamp(char *buffer, size_t size);

/* Lists regular files in dir_path (skips ., .., subfolders, and .lineage).
 * Returns 0 on success, 1 on failure. */
int list_files(const char *dir_path);

/* Counts subfolders in .lineage/commits and returns count + 1.
 * Returns -1 if .lineage/commits cannot be opened. */
int get_next_commit_number(void);

#endif
