#include "image_io.h"

#include <stdio.h>
#include <stdlib.h>

#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION

#include "stb_image.h"
#include "stb_image_write.h"

int load_image_rgb(
    const char *path,
    unsigned char **data_out,
    int *width_out,
    int *height_out
) {
    if (!path || !data_out || !width_out || !height_out) {
        fprintf(stderr, "load_image_rgb: invalid arguments\n");
        return -1;
    }

    int w = 0;
    int h = 0;
    int channels_in_file = 0;

    // Force 3 channels (RGB) regardless of input format.
    unsigned char *data = stbi_load(
        path,
        &w,
        &h,
        &channels_in_file,
        3
    );

    if (!data) {
        fprintf(stderr, "Failed to load image: %s\n", path);
        return -1;
    }

    *data_out = data;
    *width_out = w;
    *height_out = h;

    return 0;
}

int save_image_gray(
    const char *path,
    const unsigned char *data,
    int width,
    int height
) {
    if (!path || !data || width <= 0 || height <= 0) {
        fprintf(stderr, "save_image_gray: invalid arguments\n");
        return -1;
    }

    // stb_image_write expects:
    //   - width, height
    //   - number of channels (1 for grayscale)
    //   - pointer to pixel data
    //   - JPEG quality (0–100)
    int quality = 95;

    int result = stbi_write_jpg(
        path,
        width,
        height,
        1,          // 1 channel: grayscale
        data,
        quality
    );

    if (result == 0) {
        fprintf(stderr, "Failed to write image: %s\n", path);
        return -1;
    }

    return 0;
}
