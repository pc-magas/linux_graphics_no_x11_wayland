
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

    /* Enumerate connectors */
    for (int i = 0; i < resources->count_connectors; i++) {

        uint32_t connector_id = resources->connectors[i];

        drmModeConnector *connector =
            drmModeGetConnector(fd, connector_id);

        if (!connector) {
            fprintf(stderr,
                    "Cannot get connector %u\n",
                    connector_id);
            continue;
        }

        printf("Connector ID: %u\n", connector->connector_id);

        printf("Type: %s-%u\n",
               drmModeGetConnectorTypeName(connector->connector_type),
               connector->connector_type_id);

        printf("Status: ");

        switch (connector->connection) {
            case DRM_MODE_CONNECTED:
                printf("connected\n");
                break;

            case DRM_MODE_DISCONNECTED:
                printf("disconnected\n");
                break;

            default:
                printf("unknown\n");
                break;
        }

        printf("Modes: %d\n", connector->count_modes);

        for (int j = 0; j < connector->count_modes; j++) {

            drmModeModeInfo *mode = &connector->modes[j];

            printf("  %s (%dx%d @ %.2f Hz)\n",
                   mode->name,
                   mode->hdisplay,
                   mode->vdisplay,
                   (double)mode->vrefresh);
        }

        printf("\n");

        drmModeFreeConnector(connector);
    }

    drmModeFreeResources(resources);
    close(fd);

    return EXIT_SUCCESS;
}
