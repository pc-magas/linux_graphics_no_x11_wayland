
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <xf86drm.h>
#include <xf86drmMode.h>

#include "drm_init.h"
#include "display_graphics.h"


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
    printf("Connectors found: %d\n\n", resources->count_connectors);

    drm_output *outputs = calloc(resources->count_connectors, sizeof(*outputs));
    
    if (!outputs) { 
        close(fd);
        return EXIT_FAILURE;    
    }

    unsigned int num_outputs = 0;

    uint32_t used_crtcs[resources->count_crtcs];
    unsigned int num_used_crtcs = 0;

    uint32_t color = rgb(255,182,193);

    /* Enumerate connectors */
    for (int i = 0; i < resources->count_connectors; i++) {
        uint32_t connector_id = resources->connectors[i];

        drmModeConnector *connector = drmModeGetConnector(fd, connector_id);
        if (!connector) {
            fprintf(stderr, "Cannot get connector %u\n", connector_id);
            continue;
        }

        if (connector->connection != DRM_MODE_CONNECTED ||
            connector->count_modes == 0) {
            drmModeFreeConnector(connector);
            continue;
        }

        uint32_t crtc_id = modeset_find_crtc(fd, resources, connector,
                                            used_crtcs, num_used_crtcs);
        if (crtc_id == 0) {
            fprintf(stderr, "Cannot find suitable CRTC for connector %u\n",
                    connector_id);
            drmModeFreeConnector(connector);
            continue;
        }

        used_crtcs[num_used_crtcs++] = crtc_id;

        drm_output out = {0};
        out.connector_id = connector_id;
        out.crtc_id      = crtc_id;
        out.mode         = connector->modes[0];
        out.buf          = buffer_create_for_connector(fd, connector);

        drmModeFreeConnector(connector);

        if (out.buf.map == NULL) {
            fprintf(stderr, "Buffer creation failed for connector %u\n", connector_id);
            continue;
        }

        framebuffer_fill(&out,color);

        if (drm_output_enable(fd, &out) < 0) {
            fprintf(stderr, "Cannot enable connector %u\n", connector_id);
            drm_output_destroy(fd, &out);
            continue;
        }

        outputs[num_outputs++] = out;

        printf("Connector %u -> CRTC %u\n", connector_id, crtc_id);
    }

    while(true){}

    drmModeFreeResources(resources);
    close(fd);

    return EXIT_SUCCESS;
}
