#include "display_graphics.h"
#include <stdint.h>
#include <string.h>

void framebuffer_fill(drm_output *out, uint32_t color)
{
    uint32_t *pixels = (uint32_t *)out->buf.map;

    unsigned int width = out->mode.hdisplay;
    unsigned int height = out->mode.vdisplay;

    unsigned int pitch = out->buf.pitch;

    for (unsigned int y = 0; y < height; y++) {
        uint32_t *row = (uint32_t *)((uint8_t *)out->buf.map + y * pitch);

        for (unsigned int x = 0; x < width; x++) {
            row[x] = color;
        }
    }
}


uint32_t rgb(uint8_t r, uint8_t g, uint8_t b)
{
    return ((uint32_t)r << 16) |
           ((uint32_t)g << 8)  |
           (uint32_t)b;
}