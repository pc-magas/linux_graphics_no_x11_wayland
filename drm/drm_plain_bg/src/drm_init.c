#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <xf86drm.h>
#include <xf86drmMode.h>
#include <drm.h>
#include <drm_mode.h>

#include "drm_init.h"

uint32_t modeset_find_crtc(int fd, drmModeRes *res, drmModeConnector *conn, uint32_t *used_crtcs, unsigned int num_used_crtcs)
{
    drmModeEncoder *enc;
    int i, j;

    /* Iterate over all encoders of this connector. */
    for (i = 0; i < conn->count_encoders; ++i) {
        enc = drmModeGetEncoder(fd, conn->encoders[i]);
        if (!enc) continue;

        /* Iterate over all global CRTCs. */
        for (j = 0; j < res->count_crtcs; ++j) {

            /* Check whether this CRTC is compatible with the encoder. */
            if (!(enc->possible_crtcs & (1u << j))) continue;

            uint32_t crtc_id = res->crtcs[j];
            unsigned int k;
            int in_use = 0;

            /* Check whether another connector already uses this CRTC. */
            for (k = 0; k < num_used_crtcs; ++k) {
                if (used_crtcs[k] == crtc_id) {
                    in_use = 1;
                    break;
                }
            }

            if (in_use)
                continue;

            drmModeFreeEncoder(enc);
            return crtc_id;
        }

        drmModeFreeEncoder(enc);
    }

    /* No suitable CRTC found. */
    return 0;
}

static void destroy_dumb(int fd, uint32_t handle){
    struct drm_mode_destroy_dumb dreq = { .handle = handle };
    drmIoctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &dreq);
}

// Buffer initialization
drm_buffer buffer_create_for_connector(int drm_fd, drmModeConnector *connector){

    drm_buffer buf = {0};

    if (connector->count_modes == 0) {
        fprintf(stderr, "connector has no modes\n");
        return (drm_buffer){0};
    }

    drmModeModeInfo mode = connector->modes[0];

    struct drm_mode_create_dumb creq = {
        .width  = mode.hdisplay,
        .height = mode.vdisplay,
        .bpp    = 32,
    };

    if (drmIoctl(drm_fd, DRM_IOCTL_MODE_CREATE_DUMB, &creq) < 0) {
        perror("CREATE_DUMB");
        return (drm_buffer){0};
    }

    buf.handle = creq.handle;
    buf.pitch  = creq.pitch;
    buf.size   = creq.size;
    buf.width  = creq.width;
    buf.height = creq.height;

    struct drm_mode_map_dumb mreq = { .handle = creq.handle };

    if (drmIoctl(drm_fd, DRM_IOCTL_MODE_MAP_DUMB, &mreq) < 0) {
        perror("MAP_DUMB");
        destroy_dumb(drm_fd, buf.handle);
        return (drm_buffer){0};
    }

    void *map = mmap(NULL, buf.size, PROT_READ | PROT_WRITE,
                     MAP_SHARED, drm_fd, mreq.offset);
    if (map == MAP_FAILED) {
        perror("mmap");
        destroy_dumb(drm_fd, buf.handle);
        return (drm_buffer){0};
    }

    buf.map = map;
    memset(buf.map, 0, buf.size);

    return buf;
}


int drm_output_enable(int drm_fd, drm_output *out)
{
    int ret = drmModeAddFB(drm_fd,
                           out->mode.hdisplay,
                           out->mode.vdisplay,
                           24, 32,
                           out->buf.pitch,
                           out->buf.handle,
                           &out->fb_id);
    if (ret != 0) {
        perror("drmModeAddFB");
        return -1;
    }

    ret = drmModeSetCrtc(drm_fd,
                         out->crtc_id,
                         out->fb_id,
                         0, 0,
                         &out->connector_id, 1,
                         &out->mode);
    if (ret != 0) {
        perror("drmModeSetCrtc");
        drmModeRmFB(drm_fd, out->fb_id);
        out->fb_id = 0;
        return -1;
    }

    return 0;
}

void drm_output_destroy(int drm_fd, drm_output *out)
{
    if (!out)
        return;

    /* 1. Stop scanout / remove the framebuffer */
    if (out->fb_id) {
        drmModeRmFB(drm_fd, out->fb_id);
        out->fb_id = 0;
    }

    /* 2. Unmap the dumb buffer */
    if (out->buf.map && out->buf.map != MAP_FAILED) {
        munmap(out->buf.map, out->buf.size);
        out->buf.map = NULL;
    }

    /* 3. Free the dumb buffer (GEM handle) */
    if (out->buf.handle) {
        destroy_dumb(drm_fd, out->buf.handle);
        out->buf.handle = 0;
    }

    memset(out, 0, sizeof(*out));
}

