#define _GNU_SOURCE
#define _XOPEN_SOURCE 700

#include "directory_scanner.h"
#include "processor.h"

#include <dirent.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

/**
 * Helper to check if a filename ends with .jpg or .jpeg (case-sensitive here; ISIC uses lowercase).
 */
static int has_jpeg_extension(const char *name) {
    size_t len = strlen(name);
    if (len < 5) {
        return 0;
    }

    if (len >= 4 && strcmp(name + len - 4, ".jpg") == 0) {
        return 1;
    }
    if (len >= 5 && strcmp(name + len - 5, ".jpeg") == 0) {
        return 1;
    }
    return 0;
}

/**
 * Build the output filename:
 *   "ISIC_0052060.jpg" -> "ISIC_0052060_gray.jpg"
 */
static void make_output_filename(
    const char *input_name,
    char *output_name,
    size_t output_name_size
) {
    // Copy the base name first.
    strncpy(output_name, input_name, output_name_size - 1);
    output_name[output_name_size - 1] = '\0';

    // Find the last dot for the extension.
    char *dot = strrchr(output_name, '.');
    if (dot) {
        *dot = '\0';  // Strip extension.
    }

    // Append suffix and new extension.
    strncat(output_name, "_gray.jpg", output_name_size - strlen(output_name) - 1);
}

int process_directory(
    const char *input_dir,
    const char *output_dir,
    const OpenCLEnvironment *env,
    cl_kernel kernel
) {
    if (!input_dir || !output_dir || !env || !kernel) {
        fprintf(stderr, "process_directory: invalid arguments\n");
        return -1;
    }

    // Ensure output directory exists or create it.
    struct stat st;
    if (stat(output_dir, &st) != 0) {
        // Try to create it.
        if (mkdir(output_dir, 0755) != 0) {
            perror("Failed to create output directory");
            return -1;
        }
    } else {
        if (!S_ISDIR(st.st_mode)) {
            fprintf(stderr, "Output path exists but is not a directory: %s\n", output_dir);
            return -1;
        }
    }

    DIR *dir = opendir(input_dir);
    if (!dir) {
        perror("Failed to open input directory");
        return -1;
    }

    struct dirent *entry;
    int processed_count = 0;
    int failed_count = 0;

    while ((entry = readdir(dir)) != NULL) {
        const char *name = entry->d_name;

        // Skip "." and ".."
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
            continue;
        }

        if (!has_jpeg_extension(name)) {
            continue;
        }

        // Build full input path.
        char input_path[PATH_MAX];
        snprintf(input_path, sizeof(input_path), "%s/%s", input_dir, name);

        // Build output file name + path.
        char output_name[NAME_MAX];
        make_output_filename(name, output_name, sizeof(output_name));

        char output_path[PATH_MAX];
        snprintf(output_path, sizeof(output_path), "%s/%s", output_dir, output_name);

        printf("Processing: %s -> %s\n", input_path, output_path);

        int res = process_image(input_path, output_path, env, kernel);
        if (res == 0) {
            processed_count++;
        } else {
            failed_count++;
        }
    }

    closedir(dir);

    printf("Directory processing complete.\n");
    printf("  Successfully processed: %d images\n", processed_count);
    if (failed_count > 0) {
        printf("  Failed: %d images\n", failed_count);
    }

    // We return 0 even if some images failed, since the directory itself was processed.
    return 0;
}
