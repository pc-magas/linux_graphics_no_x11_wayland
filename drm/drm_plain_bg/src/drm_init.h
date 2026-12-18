#ifndef DRM_INIT_H
#define DRM_INIT_H

typedef struct drm_buffer {
    void    *map;
    uint32_t handle;
    uint32_t pitch;
    uint32_t width;
    uint32_t height;
    size_t   size;
    uint32_t fb_id;
} drm_buffer;

drm_buffer buffer_create_for_connector(int drm_fd, drmModeConnector *connector);

uint32_t modeset_find_crtc(int fd, drmModeRes *res, drmModeConnector *conn, uint32_t *used_crtcs, unsigned int num_used_crtcs);
int displayInit( int drm_fd, uint32_t crtc_id, uint32_t connector_id, drmModeModeInfo *mode, uint32_t handle, uint32_t pitch, uint32_t *fb_id);

#endif