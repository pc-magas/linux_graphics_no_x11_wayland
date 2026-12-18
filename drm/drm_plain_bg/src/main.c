
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <xf86drm.h>
#include <xf86drmMode.h>

#include "drm_init.h"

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

    uint32_t used_crtcs[resources->count_crtcs];
    unsigned int num_used_crtcs = 0;


    /* Enumerate connectors */
    for (int i = 0; i < resources->count_connectors; i++) {

        uint32_t connector_id = resources->connectors[i];

        drmModeConnector *connector =
            drmModeGetConnector(fd, connector_id);

        if (!connector) {
            fprintf(stderr,"Cannot get connector %u\n",connector_id);
            continue;
        }
      
        if (connector->connection != DRM_MODE_CONNECTED){
            continue;
        }

       
        uint32_t crtc_id = modeset_find_crtc(fd, resources, connector, used_crtcs, num_used_crtcs);

        if (crtc_id == 0) {
            fprintf(stderr, "Cannot find suitable CRTC\n");
            return -1;
        }

        /* Reserve this CRTC for subsequent connectors. */
        used_crtcs[num_used_crtcs++] = crtc_id;

        printf("CRTC id %d\n",crtc_id);

        drmModeFreeConnector(connector);
    }

    drmModeFreeResources(resources);
    close(fd);

    return EXIT_SUCCESS;
}
