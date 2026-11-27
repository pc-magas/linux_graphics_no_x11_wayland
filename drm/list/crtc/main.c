
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <xf86drm.h>
#include <xf86drmMode.h>

int main(int argc, char **argv)
{
    const char *device = argc > 1 ? argv[1] : "/dev/dri/card0";

    int fd = open(device, O_RDWR | O_CLOEXEC);

    if (fd < 0) {
        perror("open DRM device");
        return EXIT_FAILURE;
    }

    /* Get DRM resources */
    drmModeRes *resources = drmModeGetResources(fd);

    if (!resources) {
        perror("drmModeGetResources");
        close(fd);
        return EXIT_FAILURE;
    }

    printf("DRM Device: %s\n", device);
    printf("Connectors found: %d\n\n",
           resources->count_connectors);

    printf("CRTCs found: %d\n\n", resources->count_crtcs);

    for (int i = 0; i < resources->count_crtcs; i++) {

        uint32_t crtc_id = resources->crtcs[i];

        drmModeCrtc *crtc = drmModeGetCrtc(fd, crtc_id);

        if (!crtc) {
            fprintf(stderr, "Cannot get CRTC %u\n", crtc_id);
            continue;
        }

        printf("CRTC ID: %u\n", crtc->crtc_id);

        printf("Framebuffer ID: %u\n", crtc->buffer_id);

        printf("Position: (%u, %u)\n", crtc->x, crtc->y);

        printf("Dimensions: %ux%u\n",
            crtc->width,
            crtc->height);

        printf("Mode valid: %s\n",
            crtc->mode_valid ? "yes" : "no");

        if (crtc->mode_valid) {
            printf("Mode: %s (%dx%d @ %d Hz)\n",
                crtc->mode.name,
                crtc->mode.hdisplay,
                crtc->mode.vdisplay,
                crtc->mode.vrefresh);
        }

        printf("\n");

        drmModeFreeCrtc(crtc);
    }

    drmModeFreeResources(resources);
    close(fd);

    return EXIT_SUCCESS;
}
