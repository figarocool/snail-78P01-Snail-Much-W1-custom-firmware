/* Hand the KMS display back to the firmware while a native SDL game is paused. */
#include <SDL.h>
#include "kms_pause.h"
#include <dlfcn.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>

/* Allow the same preload for dynamic homebrew that does not use SDL. */
#pragma weak SDL_GetWindowWMInfo
#pragma weak SDL_RenderGetWindow

static volatile sig_atomic_t handoff_requested;

static void request_handoff(int sig)
{
    (void)sig;
    handoff_requested = 1;
}

__attribute__((constructor))
static void enable_handoff(void)
{
    if (!SDL_GetWindowWMInfo || !SDL_RenderGetWindow) return;
    struct sigaction action = { .sa_handler = request_handoff };
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGUSR1, &action, NULL) != 0) return;
    int fd = open("/tmp/pspphone-native-display", O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (fd >= 0) close(fd);
}

static void handoff_display(SDL_Window *window)
{
    if (!handoff_requested) return;
    handoff_requested = 0;

    kms_pause_window(window);
}

void SDL_RenderPresent(SDL_Renderer *renderer)
{
    static void (*present)(SDL_Renderer *);
    if (!present) present = dlsym(RTLD_NEXT, "SDL_RenderPresent");
    if (present) present(renderer);
    if (handoff_requested) handoff_display(SDL_RenderGetWindow(renderer));
}

void SDL_GL_SwapWindow(SDL_Window *window)
{
    static void (*swap)(SDL_Window *);
    if (!swap) swap = dlsym(RTLD_NEXT, "SDL_GL_SwapWindow");
    if (swap) swap(window);
    handoff_display(window);
}

int SDL_UpdateWindowSurface(SDL_Window *window)
{
    static int (*update)(SDL_Window *);
    if (!update) update = dlsym(RTLD_NEXT, "SDL_UpdateWindowSurface");
    int result = update ? update(window) : -1;
    handoff_display(window);
    return result;
}
