#include <wayland-client-core.h>
#include <wayland-client-protocol.h>
#include <wayland-client.h>
#include "xdg-shell-client-protocol.h"
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>

#include "../includes.h"
#include "../error.h"
#include "../render.h"

extern bool game_exit_flag;
extern palette mode13h_palette;
uint32_t mode13h_lut[PALSIZE];

extern buffer *front_buf;

struct wl_display *display;
struct wl_registry *registry;
struct wl_compositor* compositor;
struct wl_surface* surface;
struct wl_buffer* wl_buf;
struct wl_shm* sharedmem;
struct xdg_wm_base* shell;
struct xdg_toplevel* top;
struct xdg_surface* xdg_surface;
struct wl_seat* seat;
struct wl_keyboard* keyboard;

int wl_shm_fd;
struct wl_shm_pool* pool;

bool needs_resizing = false;
uint16_t window_width = GAME_HRES;
uint16_t window_height = GAME_VRES;
uint32_t *pixbuf;
size_t bufsize;
uint8_t  scale_multiplier = 1;

int allocate_sharedmem(uint64_t size) {
    char name[8];
    name[0] = '/';
    name[7] = 0;
    for (int i = 1; i < 7; i++)
        name[i] = (rand() & 23) + 97;

    int fd = shm_open(name,
            O_RDWR | O_CREAT | O_EXCL, S_IWUSR | S_IRUSR | S_IWOTH | S_IROTH);
    shm_unlink(name);
    ftruncate(fd, size);

    return fd;
}

void bufferjerking() {
    needs_resizing = false;
    if (wl_buf) wl_buffer_destroy(wl_buf);
    if (pool) wl_shm_pool_destroy(pool);
    if (pixbuf && bufsize > 0) munmap(pixbuf, bufsize);
    if (wl_shm_fd > 0) close(wl_shm_fd);
    wl_shm_fd = allocate_sharedmem(window_width * window_height * 4);

    int stride = window_width * sizeof(uint32_t);
    bufsize = stride * window_height;
    pixbuf = mmap(NULL, bufsize, PROT_READ | PROT_WRITE, MAP_SHARED, wl_shm_fd,
            0);
    pool = wl_shm_create_pool(sharedmem, wl_shm_fd, bufsize);
    wl_buf = wl_shm_pool_create_buffer(pool, 0, window_width, window_height,
            stride, WL_SHM_FORMAT_XRGB8888);

    uint8_t divx = window_width / (uint16_t)GAME_HRES;
    uint8_t divy = window_height / (uint16_t)GAME_VRES;
    scale_multiplier = (divx > divy) ? divy : divx;
    memset(pixbuf, (uint32_t)0, bufsize);
    wl_surface_damage_buffer(surface, 0, 0, window_width, window_height);
}

void xdg_surface_configure(void* data, struct xdg_surface *xdg_surface,
        uint32_t serial){
    xdg_surface_ack_configure(xdg_surface, serial);
    if (!pixbuf || needs_resizing) bufferjerking();
}

struct xdg_surface_listener surface_listener = {
    .configure = xdg_surface_configure
};

void xdg_toplevel_configure(void* data, struct xdg_toplevel *top, int32_t
        new_width, int32_t new_height, struct wl_array* stat){
    if (!new_width && !new_height) return;
    needs_resizing = (new_width != window_width) || (new_height != window_height);
    if (needs_resizing) {
        window_width = new_width;
        window_height = new_height;
    }
}

void xdg_toplevel_close(void *data, struct xdg_toplevel *top) {
    game_exit_flag = true;
}

struct xdg_toplevel_listener top_listener = {
    .configure = xdg_toplevel_configure,
    .close = xdg_toplevel_close
};

void shell_ping(void *data, struct xdg_wm_base *shell, uint32_t serial){
    xdg_wm_base_pong(shell, serial);
}

struct xdg_wm_base_listener shell_listener = {
    .ping = shell_ping
};

extern struct wl_seat_listener seat_listener;

static void registry_handle_global(void *data, struct wl_registry *registry,
		uint32_t name, const char *interface, uint32_t version) {
    if (strcmp(interface, wl_compositor_interface.name) == 0)
        compositor = wl_registry_bind(registry, name, &wl_compositor_interface,
                4);
    else if (strcmp(interface, wl_shm_interface.name) == 0)
        sharedmem = wl_registry_bind(registry, name, &wl_shm_interface, 1);
    else if (strcmp(interface, xdg_wm_base_interface.name) == 0) {
        shell = wl_registry_bind(registry, name, &xdg_wm_base_interface, 1);
        xdg_wm_base_add_listener(shell, &shell_listener, NULL);
    } else if (strcmp(interface, wl_seat_interface.name) == 0) {
        seat = wl_registry_bind(registry, name, &wl_seat_interface, 1);
        wl_seat_add_listener(seat, &seat_listener, NULL);
    }
}

static void registry_handle_global_remove(void *data,
        struct wl_registry *registry, uint32_t name) {
}

static const struct wl_registry_listener registry_listener = {
	.global = registry_handle_global,
	.global_remove = registry_handle_global_remove,
};

void render_init(void){
    // first off, populate the LUT for the palette
    for (int i = 0; i < PALSIZE; i++)
        mode13h_lut[i] = (uint32_t)mode13h_palette[i].padding << 24
            ^ (uint32_t)mode13h_palette[i].r << 16
            ^ (uint32_t)mode13h_palette[i].g << 8
            ^ (uint32_t)mode13h_palette[i].b;

    // and now we initialize our Wayland client
    display = wl_display_connect(NULL);
    registry = wl_display_get_registry(display);
    wl_registry_add_listener(registry, &registry_listener, NULL);
    wl_display_roundtrip(display);

    surface = wl_compositor_create_surface(compositor);

    xdg_surface = xdg_wm_base_get_xdg_surface(shell, surface);
    xdg_surface_add_listener(xdg_surface, &surface_listener, NULL);
    top = xdg_surface_get_toplevel(xdg_surface);
    xdg_toplevel_add_listener(top, &top_listener, NULL);
    xdg_toplevel_set_title(top, "Artificial Threat");
    xdg_toplevel_set_min_size(top, GAME_HRES, GAME_VRES);
    wl_surface_commit(surface);
    if (wl_display_roundtrip(display) < 0)
        handle_init_error("Display round trip failed",
                "render_init (render.c)");
    if (!pixbuf || !wl_buf)
        handle_init_error("Wayland buffer allocation failed",
                "render_init (render.c)");
}
void render_frame(void){
    vector2 window_center = {window_width / 2, window_height / 2};
    vector2 game_center = {GAME_HRES / 2, GAME_VRES / 2};
    vector2 offset = {window_center.x - (game_center.x * scale_multiplier),
                      window_center.y - (game_center.y * scale_multiplier)};

    if (scale_multiplier) { if (scale_multiplier != 1) {
        for (int y = 0; y < GAME_VRES; y++) {
            for (int x = 0; x < GAME_HRES; x++){
                uint32_t color =
                    mode13h_lut[front_buf->bitmap[y * GAME_HRES + x]];
                for (int mx = 0; mx < scale_multiplier; mx++)
                            pixbuf[ ((offset.y + (y * scale_multiplier)))
                                * window_width
                                  + ((offset.x + (x * scale_multiplier)) + mx)
                            ] = color;
            }
          for (int my = 1; my < scale_multiplier; my++)
              memcpy(pixbuf + (offset.y + (y * scale_multiplier) + my)
                      * window_width + offset.x,
                      pixbuf + (offset.y + (y * scale_multiplier))
                      * window_width + offset.x,
                      GAME_HRES * scale_multiplier * sizeof(uint32_t));
        }
    } else for (int y = 0; y < GAME_VRES; y++)
        for (int x = 0; x < GAME_HRES; x++)
            pixbuf[(offset.y + y) * window_width + (offset.x + x)]
                = mode13h_lut[front_buf->bitmap[y * GAME_HRES + x]];
    }

    wl_surface_attach(surface, wl_buf, 0, 0);
    wl_surface_damage_buffer(surface, offset.x, offset.y,
            offset.x + (GAME_HRES * scale_multiplier),
            offset.y + (GAME_VRES * scale_multiplier));
    wl_surface_commit(surface);
    if (!wl_display_dispatch(display))
        game_exit_flag = true;
}
void render_cleanup(void){
    if(keyboard) wl_keyboard_release(keyboard);
    wl_seat_release(seat);
    if(wl_buf) wl_buffer_destroy(wl_buf);
    xdg_toplevel_destroy(top);
    xdg_surface_destroy(xdg_surface);
    wl_surface_destroy(surface);
    wl_display_disconnect(display);
}
