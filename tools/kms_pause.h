/* Save the current scanout and release DRM master while the firmware draws a dialog. */
#include <SDL_syswm.h>
#include <signal.h>
#include <xf86drm.h>
#include <xf86drmMode.h>

static void kms_pause_window(SDL_Window *window)
{
    SDL_SysWMinfo info;
    SDL_VERSION(&info.version);
    if (!window || !SDL_GetWindowWMInfo(window, &info) || info.subsystem != SDL_SYSWM_KMSDRM) {
        raise(SIGSTOP);
        return;
    }

    int fd = info.info.kmsdrm.drm_fd;
    drmModeRes *resources = drmModeGetResources(fd);
    drmModeCrtc *crtc = NULL;
    uint32_t connector = 0;
    for (int i = 0; resources && i < resources->count_connectors; i++) {
        drmModeConnector *output = drmModeGetConnector(fd, resources->connectors[i]);
        if (!output) continue;
        drmModeEncoder *encoder = output->encoder_id ? drmModeGetEncoder(fd, output->encoder_id) : NULL;
        if (encoder && encoder->crtc_id) crtc = drmModeGetCrtc(fd, encoder->crtc_id);
        drmModeFreeEncoder(encoder);
        connector = output->connector_id;
        drmModeFreeConnector(output);
        if (crtc && crtc->mode_valid && crtc->buffer_id) break;
        drmModeFreeCrtc(crtc);
        crtc = NULL;
    }
    drmModeFreeResources(resources);

    int released = drmDropMaster(fd) == 0;
    raise(SIGSTOP);
    if (released && drmSetMaster(fd) == 0 && crtc)
        drmModeSetCrtc(fd, crtc->crtc_id, crtc->buffer_id, crtc->x, crtc->y,
                       &connector, 1, &crtc->mode);
    drmModeFreeCrtc(crtc);
}
