
#ifndef DISPLAY_GRAPHICS_H
#define DISPLAY_GRAPHICS_H

#include "drm_init.h"
#include <stdint.h>

void framebuffer_fill(drm_output *out, uint32_t color);
uint32_t rgb(uint8_t r, uint8_t g, uint8_t b);

#endif