#ifndef OPENCL_UTILS_H
#define OPENCL_UTILS_H

// Target OpenCL 1.2 to keep APIs like clCreateCommandQueue available.
#define CL_TARGET_OPENCL_VERSION 120

#include <CL/cl.h>

// Simple wrapper that holds the core OpenCL objects used by the program.
typedef struct OpenCLEnvironment {
    cl_platform_id platform;
    cl_device_id device;
    cl_context context;
    cl_command_queue queue;
} OpenCLEnvironment;

/**
 * Initialize the OpenCL environment:
 *  - select the first available platform
 *  - select the first available device on that platform
 *  - create a context and command queue
 *
 * Returns 0 on success, non-zero on failure.
 */
int ocl_init(OpenCLEnvironment *env);

/**
 * Release the command queue and context held in the environment.
 * Safe to call even if initialization failed (will do nothing).
 */
void ocl_cleanup(OpenCLEnvironment *env);

/**
 * Build an OpenCL program object from a .cl source file.
 *
 * Parameters:
 *  - env: pointer to a valid OpenCLEnvironment (with context + device)
 *  - file_path: path to the kernel source file (e.g. "kernels/grayscale.cl")
 *
 * Returns a cl_program on success, or NULL on failure.
 * The caller is responsible for releasing the program with clReleaseProgram().
 */
cl_program ocl_build_program_from_file(
    const OpenCLEnvironment *env,
    const char *file_path
);

/**
 * Convenience helper to create a kernel from a built program.
 *
 * Parameters:
 *  - program: a successfully built cl_program
 *  - kernel_name: e.g. "rgb_to_gray"
 *
 * Returns a cl_kernel on success, or NULL on failure.
 * The caller is responsible for releasing the kernel with clReleaseKernel().
 */
cl_kernel ocl_create_kernel(
    cl_program program,
    const char *kernel_name
);

#endif // OPENCL_UTILS_H
