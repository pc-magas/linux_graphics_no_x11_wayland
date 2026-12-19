#ifndef DRM_INIT_H
#define DRM_INIT_H

#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <xf86drm.h>
#include <xf86drmMode.h>
#include <drm.h>
#include <drm_mode.h>


typedef struct drm_buffer {
    void    *map;
    uint32_t handle;
    uint32_t pitch;
    uint32_t width;
    uint32_t height;
    size_t   size;
    uint32_t fb_id;
} drm_buffer;

typedef struct {
    uint32_t         connector_id;
    uint32_t         crtc_id;
    drmModeModeInfo  mode;
    drm_buffer       buf;
    uint32_t         fb_id;
} drm_output;

drm_buffer buffer_create_for_connector(int drm_fd, drmModeConnector *connector);

uint32_t modeset_find_crtc(int fd, drmModeRes *res, drmModeConnector *conn, uint32_t *used_crtcs, unsigned int num_used_crtcs);

int drm_output_enable(int drm_fd, drm_output *out);
void drm_output_destroy(int drm_fd, drm_output *out);

#endif