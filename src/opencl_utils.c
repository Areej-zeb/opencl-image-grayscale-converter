#include "opencl_utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_cl_error(const char *message, cl_int err) {
    fprintf(stderr, "%s (OpenCL error %d)\n", message, err);
}

int ocl_init(OpenCLEnvironment *env) {
    if (!env) {
        fprintf(stderr, "ocl_init: env pointer is NULL\n");
        return -1;
    }

    memset(env, 0, sizeof(*env));

    cl_int err = CL_SUCCESS;
    cl_uint num_platforms = 0;

    // 1. Query number of available platforms.
    err = clGetPlatformIDs(0, NULL, &num_platforms);
    if (err != CL_SUCCESS || num_platforms == 0) {
        fprintf(stderr, "Failed to find any OpenCL platforms.\n");
        return -1;
    }

    cl_platform_id *platforms =
        (cl_platform_id *)malloc(num_platforms * sizeof(cl_platform_id));
    if (!platforms) {
        perror("malloc for platforms failed");
        return -1;
    }

    // 2. Get the platform IDs.
    err = clGetPlatformIDs(num_platforms, platforms, NULL);
    if (err != CL_SUCCESS) {
        free(platforms);
        print_cl_error("clGetPlatformIDs failed", err);
        return -1;
    }

    // For this assignment, just pick the first platform.
    env->platform = platforms[0];
    free(platforms);

    // 3. Get a device: try GPU first, then CPU as fallback.
    err = clGetDeviceIDs(
        env->platform,
        CL_DEVICE_TYPE_GPU,
        1,
        &env->device,
        NULL
    );
    if (err != CL_SUCCESS) {
        // Fallback to any device (usually CPU).
        err = clGetDeviceIDs(
            env->platform,
            CL_DEVICE_TYPE_ALL,
            1,
            &env->device,
            NULL
        );
        if (err != CL_SUCCESS) {
            print_cl_error("Failed to find any OpenCL devices", err);
            return -1;
        }
    }

    // 4. Create context for that device.
    env->context = clCreateContext(
        NULL,
        1,
        &env->device,
        NULL,
        NULL,
        &err
    );
    if (!env->context || err != CL_SUCCESS) {
        print_cl_error("Failed to create OpenCL context", err);
        return -1;
    }

    // 5. Create a command queue.
    env->queue = clCreateCommandQueue(
        env->context,
        env->device,
        0,
        &err
    );
    if (!env->queue || err != CL_SUCCESS) {
        print_cl_error("Failed to create command queue", err);
        clReleaseContext(env->context);
        env->context = NULL;
        return -1;
    }

    return 0;
}

void ocl_cleanup(OpenCLEnvironment *env) {
    if (!env) {
        return;
    }

    if (env->queue) {
        clReleaseCommandQueue(env->queue);
        env->queue = NULL;
    }

    if (env->context) {
        clReleaseContext(env->context);
        env->context = NULL;
    }

    env->platform = NULL;
    env->device = NULL;
}

// Helper: read entire file into memory.
static char *read_file_to_buffer(const char *file_path, size_t *length_out) {
    if (!file_path) {
        return NULL;
    }

    FILE *f = fopen(file_path, "rb");
    if (!f) {
        perror("Failed to open kernel file");
        return NULL;
    }

    if (fseek(f, 0, SEEK_END) != 0) {
        perror("fseek failed");
        fclose(f);
        return NULL;
    }

    long size = ftell(f);
    if (size < 0) {
        perror("ftell failed");
        fclose(f);
        return NULL;
    }

    rewind(f);

    char *buffer = (char *)malloc((size_t)size + 1);
    if (!buffer) {
        perror("malloc failed for kernel source");
        fclose(f);
        return NULL;
    }

    size_t read_bytes = fread(buffer, 1, (size_t)size, f);
    fclose(f);

    if (read_bytes != (size_t)size) {
        fprintf(stderr, "Failed to read entire kernel file: %s\n", file_path);
        free(buffer);
        return NULL;
    }

    buffer[size] = '\0'; // Null-terminate for safety.

    if (length_out) {
        *length_out = (size_t)size;
    }

    return buffer;
}

cl_program ocl_build_program_from_file(
    const OpenCLEnvironment *env,
    const char *file_path
) {
    if (!env || !env->context || !env->device) {
        fprintf(stderr, "ocl_build_program_from_file: invalid OpenCLEnvironment\n");
        return NULL;
    }

    size_t source_len = 0;
    char *source = read_file_to_buffer(file_path, &source_len);
    if (!source) {
        fprintf(stderr, "Could not read kernel file: %s\n", file_path);
        return NULL;
    }

    cl_int err = CL_SUCCESS;
    const char *sources[1] = { source };
    const size_t lengths[1] = { source_len };

    // 1. Create program from source.
    cl_program program = clCreateProgramWithSource(
        env->context,
        1,
        sources,
        lengths,
        &err
    );
    if (!program || err != CL_SUCCESS) {
        print_cl_error("clCreateProgramWithSource failed", err);
        free(source);
        return NULL;
    }

    // 2. Build program for the selected device.
    err = clBuildProgram(
        program,
        1,
        &env->device,
        NULL,   // build options (e.g. "-DNAME=VALUE"), not needed now
        NULL,
        NULL
    );

    if (err != CL_SUCCESS) {
        // If build failed, retrieve and print the build log.
        size_t log_size = 0;
        clGetProgramBuildInfo(
            program,
            env->device,
            CL_PROGRAM_BUILD_LOG,
            0,
            NULL,
            &log_size
        );

        char *log = (char *)malloc(log_size + 1);
        if (log) {
            clGetProgramBuildInfo(
                program,
                env->device,
                CL_PROGRAM_BUILD_LOG,
                log_size,
                log,
                NULL
            );
            log[log_size] = '\0';
            fprintf(stderr, "OpenCL build log for %s:\n%s\n", file_path, log);
            free(log);
        }

        print_cl_error("Failed to build OpenCL program", err);
        clReleaseProgram(program);
        free(source);
        return NULL;
    }

    free(source);
    return program;
}

cl_kernel ocl_create_kernel(
    cl_program program,
    const char *kernel_name
) {
    if (!program || !kernel_name) {
        fprintf(stderr, "ocl_create_kernel: invalid arguments\n");
        return NULL;
    }

    cl_int err = CL_SUCCESS;
    cl_kernel kernel = clCreateKernel(program, kernel_name, &err);
    if (!kernel || err != CL_SUCCESS) {
        print_cl_error("Failed to create kernel", err);
        return NULL;
    }

    return kernel;
}
