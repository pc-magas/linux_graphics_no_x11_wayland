#include "display_graphics.h"
#include <stdint.h>


void framebuffer_fill(drm_output *out, uint32_t color)
{
    unsigned int width = out->mode.hdisplay;
    unsigned int height = out->mode.vdisplay;

    unsigned int pitch = out->buf.pitch;

    uint32_t *first_row = out->buf.map;

    for (unsigned int x = 0; x < width; x++) {
        first_row[x] = color;
    }

    for (unsigned int y = 1; y < height; y++) {
        memcpy((uint8_t *)out->buf.map + y * pitch, first_row, width * sizeof(uint32_t));
    }
}


uint32_t rgb(uint8_t r, uint8_t g, uint8_t b)
{
    return ((uint32_t)r << 16) |
           ((uint32_t)g << 8)  |
           (uint32_t)b;
}