#include "processor.h"
#include "image_io.h"
#include "stb_image.h"

#include <stdio.h>
#include <stdlib.h>

int process_image(
    const char *input_path,
    const char *output_path,
    const OpenCLEnvironment *env,
    cl_kernel kernel
) {
    if (!input_path || !output_path || !env || !kernel) {
        fprintf(stderr, "process_image: invalid arguments\n");
        return -1;
    }

    unsigned char *rgb_data = NULL;
    int width = 0;
    int height = 0;

    // 1. Load input image (RGB).
    if (load_image_rgb(input_path, &rgb_data, &width, &height) != 0) {
        fprintf(stderr, "Failed to load input image: %s\n", input_path);
        return -1;
    }

    size_t num_pixels = (size_t)width * (size_t)height;
    size_t rgb_bytes = num_pixels * 3;
    size_t gray_bytes = num_pixels;

    // 2. Allocate host buffer for grayscale output.
    unsigned char *gray_data = (unsigned char *)malloc(gray_bytes);
    if (!gray_data) {
        fprintf(stderr, "Failed to allocate grayscale buffer\n");
        stbi_image_free(rgb_data);
        return -1;
    }

    cl_int err = CL_SUCCESS;

    // 3. Create device buffers.
    cl_mem input_buffer = clCreateBuffer(
        env->context,
        CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR,
        rgb_bytes,
        rgb_data,
        &err
    );
    if (!input_buffer || err != CL_SUCCESS) {
        fprintf(stderr, "Failed to create OpenCL input buffer (error %d)\n", err);
        free(gray_data);
        stbi_image_free(rgb_data);
        return -1;
    }

    cl_mem output_buffer = clCreateBuffer(
        env->context,
        CL_MEM_WRITE_ONLY,
        gray_bytes,
        NULL,
        &err
    );
    if (!output_buffer || err != CL_SUCCESS) {
        fprintf(stderr, "Failed to create OpenCL output buffer (error %d)\n", err);
        clReleaseMemObject(input_buffer);
        free(gray_data);
        stbi_image_free(rgb_data);
        return -1;
    }

    // 4. Set kernel arguments.
    err  = clSetKernelArg(kernel, 0, sizeof(cl_mem), &input_buffer);
    err |= clSetKernelArg(kernel, 1, sizeof(cl_mem), &output_buffer);
    err |= clSetKernelArg(kernel, 2, sizeof(int),    &width);
    err |= clSetKernelArg(kernel, 3, sizeof(int),    &height);

    if (err != CL_SUCCESS) {
        fprintf(stderr, "Failed to set kernel arguments (error %d)\n", err);
        clReleaseMemObject(output_buffer);
        clReleaseMemObject(input_buffer);
        free(gray_data);
        stbi_image_free(rgb_data);
        return -1;
    }

    // 5. Define global work size: one work-item per pixel.
    size_t global_size[2];
    global_size[0] = (size_t)width;
    global_size[1] = (size_t)height;

    // 6. Enqueue the kernel.
    err = clEnqueueNDRangeKernel(
        env->queue,
        kernel,
        2,          // 2D NDRange
        NULL,       // global offset
        global_size,
        NULL,       // local size (NULL lets OpenCL decide)
        0,
        NULL,
        NULL
    );
    if (err != CL_SUCCESS) {
        fprintf(stderr, "Failed to enqueue NDRange kernel (error %d)\n", err);
        clReleaseMemObject(output_buffer);
        clReleaseMemObject(input_buffer);
        free(gray_data);
        stbi_image_free(rgb_data);
        return -1;
    }

    // 7. Wait for completion.
    err = clFinish(env->queue);
    if (err != CL_SUCCESS) {
        fprintf(stderr, "clFinish failed (error %d)\n", err);
        clReleaseMemObject(output_buffer);
        clReleaseMemObject(input_buffer);
        free(gray_data);
        stbi_image_free(rgb_data);
        return -1;
    }

    // 8. Read back the grayscale data.
    err = clEnqueueReadBuffer(
        env->queue,
        output_buffer,
        CL_TRUE,          // blocking read
        0,
        gray_bytes,
        gray_data,
        0,
        NULL,
        NULL
    );
    if (err != CL_SUCCESS) {
        fprintf(stderr, "Failed to read back grayscale data (error %d)\n", err);
        clReleaseMemObject(output_buffer);
        clReleaseMemObject(input_buffer);
        free(gray_data);
        stbi_image_free(rgb_data);
        return -1;
    }

    // 9. Save grayscale image to disk.
    if (save_image_gray(output_path, gray_data, width, height) != 0) {
        fprintf(stderr, "Failed to save grayscale image: %s\n", output_path);
        clReleaseMemObject(output_buffer);
        clReleaseMemObject(input_buffer);
        free(gray_data);
        stbi_image_free(rgb_data);
        return -1;
    }

    // 10. Cleanup.
    clReleaseMemObject(output_buffer);
    clReleaseMemObject(input_buffer);
    free(gray_data);
    stbi_image_free(rgb_data);

    printf("Successfully processed: %s -> %s\n", input_path, output_path);
    return 0;
}
