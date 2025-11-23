#ifndef PROCESSOR_H
#define PROCESSOR_H

#include "opencl_utils.h"

/**
 * Process a single image:
 *  - Load color image from input_path
 *  - Send RGB data to OpenCL device
 *  - Run rgb_to_gray kernel
 *  - Read back grayscale data
 *  - Save grayscale image to output_path
 *
 * Returns 0 on success, non-zero on failure.
 */
int process_image(
    const char *input_path,
    const char *output_path,
    const OpenCLEnvironment *env,
    cl_kernel kernel
);

#endif // PROCESSOR_H
