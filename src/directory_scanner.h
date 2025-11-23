#ifndef DIRECTORY_SCANNER_H
#define DIRECTORY_SCANNER_H

#include "opencl_utils.h"

/**
 * Process all JPEG images in a directory.
 *
 * For each file in input_dir that ends with ".jpg" or ".jpeg",
 * construct the corresponding output file name by appending "_gray"
 * before the extension and write it to output_dir.
 *
 * Example:
 *   input:  input_dir/ISIC_0052060.jpg
 *   output: output_dir/ISIC_0052060_gray.jpg
 *
 * Returns:
 *   0 on success (even if some images fail individually, but directory processed),
 *   non-zero if a fatal error occurs (e.g., cannot open directory).
 */
int process_directory(
    const char *input_dir,
    const char *output_dir,
    const OpenCLEnvironment *env,
    cl_kernel kernel
);

#endif // DIRECTORY_SCANNER_H
