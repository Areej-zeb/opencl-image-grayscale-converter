#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#include "opencl_utils.h"
#include "processor.h"
#include "directory_scanner.h"

static int is_directory(const char *path) {
    struct stat st;
    if (stat(path, &st) != 0) {
        return 0;
    }
    return S_ISDIR(st.st_mode);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr,
            "Usage:\n"
            "  %s <input_image.jpg> <output_image.jpg>\n"
            "  %s <input_directory> <output_directory>\n",
            argv[0],
            argv[0]
        );
        return 1;
    }

    const char *input_path = argv[1];
    const char *output_path = argv[2];

    OpenCLEnvironment env;
    if (ocl_init(&env) != 0) {
        fprintf(stderr, "Failed to initialize OpenCL environment.\n");
        return 1;
    }

    // Build program from the grayscale kernel source.
    cl_program program = ocl_build_program_from_file(
        &env,
        "kernels/grayscale.cl"
    );
    if (!program) {
        fprintf(stderr, "Failed to build OpenCL program from kernels/grayscale.cl\n");
        ocl_cleanup(&env);
        return 1;
    }

    // Create the rgb_to_gray kernel.
    cl_kernel kernel = ocl_create_kernel(program, "rgb_to_gray");
    if (!kernel) {
        fprintf(stderr, "Failed to create rgb_to_gray kernel.\n");
        clReleaseProgram(program);
        ocl_cleanup(&env);
        return 1;
    }

    int result = 0;

    if (is_directory(input_path)) {
        // Batch mode: process all JPEG images in input directory.
        result = process_directory(input_path, output_path, &env, kernel);
    } else {
        // Single-image mode: process just one image.
        result = process_image(input_path, output_path, &env, kernel);
    }

    clReleaseKernel(kernel);
    clReleaseProgram(program);
    ocl_cleanup(&env);

    return (result == 0) ? 0 : 1;
}
