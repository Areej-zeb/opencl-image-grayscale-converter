// kernels/grayscale.cl
//
// OpenCL kernel to convert an RGB image (8-bit, 3 channels)
// to a single-channel 8-bit grayscale image using a luminance-based formula.
//
// Input layout:
//   - input: __global uchar* of size width * height * 3
//   - Pixel at (x, y) has index: idx = y * width + x
//   - Its RGB components are at: rgb_idx = idx * 3  (+0 = R, +1 = G, +2 = B)
//
// Output layout:
//   - output: __global uchar* of size width * height
//   - Grayscale value stored at: output[idx]
//
// Global NDRange:
//   - global_size[0] = width
//   - global_size[1] = height

__kernel void rgb_to_gray(
    __global const uchar *input,
    __global uchar *output,
    const int width,
    const int height
)
{
    // 2D global IDs: one work-item per pixel
    int x = get_global_id(0);
    int y = get_global_id(1);

    // Bounds check (safety)
    if (x >= width || y >= height) {
        return;
    }

    // Compute linear index for this pixel
    int idx = y * width + x;

    // Compute position in the RGB buffer (3 channels per pixel)
    int rgb_idx = idx * 3;

    // Read RGB components (0-255)
    uchar R = input[rgb_idx + 0];
    uchar G = input[rgb_idx + 1];
    uchar B = input[rgb_idx + 2];

    // Convert to float for computation
    float Rf = (float)R;
    float Gf = (float)G;
    float Bf = (float)B;

    // Luminance-based grayscale formula
    // gray = 0.299 * R + 0.587 * G + 0.114 * B
    float gray_f = 0.299f * Rf +
                   0.587f * Gf +
                   0.114f * Bf;

    // Clamp to valid 8-bit range [0, 255]
    if (gray_f < 0.0f) {
        gray_f = 0.0f;
    } else if (gray_f > 255.0f) {
        gray_f = 255.0f;
    }

    // Round and convert back to uchar
    uchar gray = (uchar)(gray_f + 0.5f);

    // Write result to output buffer
    output[idx] = gray;
}
