#ifndef UTILS_H
#define UTILS_H

/* Returns 0 on success, 1 if the folder already exists, -1 on error. */
int make_dir(const char *path);

/* Copies a file in binary chunks. Returns 0 on success, 1 on failure. */
int copy_file(const char *src_path, const char *dest_path);

#endif
