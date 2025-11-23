#ifndef IMAGE_IO_H
#define IMAGE_IO_H

#include <stdint.h>

/**
 * Load an image from disk as 8-bit RGB.
 *
 * Parameters:
 *  - path: path to the input image file (JPEG)
 *  - data_out: pointer that will receive the allocated RGB buffer
 *  - width_out, height_out: pointers to store image dimensions
 *
 * The returned buffer has size: width * height * 3 bytes.
 * Caller must free() the buffer when done.
 *
 * Returns 0 on success, non-zero on failure.
 */
int load_image_rgb(
    const char *path,
    unsigned char **data_out,
    int *width_out,
    int *height_out
);

/**
 * Save an 8-bit grayscale image to disk as JPEG.
 *
 * Parameters:
 *  - path: output file path
 *  - data: grayscale buffer of size width * height
 *  - width, height: image dimensions
 *
 * Returns 0 on success, non-zero on failure.
 */
int save_image_gray(
    const char *path,
    const unsigned char *data,
    int width,
    int height
);

#endif // IMAGE_IO_H
