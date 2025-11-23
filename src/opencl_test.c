#include <stdio.h>
#include <stdlib.h>
#include <CL/cl.h>

const char *kernelSource =
"__kernel void add_one(__global const int* input, __global int* output) {\n"
"    int i = get_global_id(0);\n"
"    output[i] = input[i] + 1;\n"
"}\n";

int main() {
    cl_int err;

    // 1. Get platform
    cl_platform_id platform;
    err = clGetPlatformIDs(1, &platform, NULL);
    if (err != CL_SUCCESS) { printf("Failed to get platform\n"); return 1; }

    // 2. Get device
    cl_device_id device;
    err = clGetDeviceIDs(platform, CL_DEVICE_TYPE_ALL, 1, &device, NULL);
    if (err != CL_SUCCESS) { printf("Failed to get device\n"); return 1; }

    // 3. Create context
    cl_context context = clCreateContext(NULL, 1, &device, NULL, NULL, &err);
    if (!context) { printf("Failed to create context\n"); return 1; }

    // 4. Create command queue
    cl_command_queue queue = clCreateCommandQueue(context, device, 0, &err);
    if (!queue) { printf("Failed to create queue\n"); return 1; }

    // 5. Create program from source
    cl_program program = clCreateProgramWithSource(context, 1, &kernelSource, NULL, &err);
    if (!program) { printf("Failed to create program\n"); return 1; }

    // 6. Build program
    err = clBuildProgram(program, 1, &device, NULL, NULL, NULL);
    if (err != CL_SUCCESS) {
        size_t len;
        char buffer[2048];
        clGetProgramBuildInfo(program, device, CL_PROGRAM_BUILD_LOG, sizeof(buffer), buffer, &len);
        printf("Build failed:\n%s\n", buffer);
        return 1;
    }

    // 7. Create kernel
    cl_kernel kernel = clCreateKernel(program, "add_one", &err);
    if (!kernel) { printf("Failed to create kernel\n"); return 1; }

    // Test input
    int input[5] = {1, 2, 3, 4, 5};
    int output[5] = {0};

    // 8. Create buffers
    cl_mem inBuf = clCreateBuffer(context, CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR, sizeof(input), input, NULL);
    cl_mem outBuf = clCreateBuffer(context, CL_MEM_WRITE_ONLY, sizeof(output), NULL, NULL);

    // 9. Set kernel args
    clSetKernelArg(kernel, 0, sizeof(cl_mem), &inBuf);
    clSetKernelArg(kernel, 1, sizeof(cl_mem), &outBuf);

    // 10. Run kernel
    size_t globalSize = 5;
    err = clEnqueueNDRangeKernel(queue, kernel, 1, NULL, &globalSize, NULL, 0, NULL, NULL);
    clFinish(queue);

    // 11. Read result
    clEnqueueReadBuffer(queue, outBuf, CL_TRUE, 0, sizeof(output), output, 0, NULL, NULL);

    // 12. Print output
    printf("Result: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", output[i]);
    }
    printf("\n");

    // Cleanup
    clReleaseMemObject(inBuf);
    clReleaseMemObject(outBuf);
    clReleaseKernel(kernel);
    clReleaseProgram(program);
    clReleaseCommandQueue(queue);
    clReleaseContext(context);

    return 0;
}
