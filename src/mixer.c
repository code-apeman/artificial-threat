#define MIXER_GLOBAL
#include "mixer.h"
#include "libxm/xm.h"
#include "error.h"
#include <string.h>
#include <stdlib.h>
#include <errno.h>

static xm_context_t *music;
char *context_buffer;

void mixer_refill(void);

void mixer_init(void){
    sample_count = 1;
    memset(samples, 0, sizeof(samples));
    memset(sample_buffer, 0, sizeof(sample_buffer) / sizeof(int16_t));
    sound_refill_callback = mixer_refill;
    music_sample = samples[0];
    sound_init();
}

bool load_and_play_module(memchunk *module){
    xm_prescan_data_t *prescan;
    prescan = malloc(XM_PRESCAN_DATA_SIZE);
    if (!prescan) { handle_load_error(strerror(errno),
            "load_and_play_module (mixer.c)"); return false;
    } if (!xm_prescan_module(module->pointer, module->size, prescan)) {
        handle_load_error("prescan failed", "load_and_play_module (mixer.c)");
        return false;
    } context_buffer = malloc(xm_size_for_context(prescan));
    if (!context_buffer) { handle_load_error(strerror(errno),
            "load_and_play_module (mixer.c)"); return false;
    } music = xm_create_context(context_buffer, prescan,
            module->pointer, module->size);
    free(prescan);
    return true;
}

void mixer_refill(void){
    // TODO: audio processing
}

void mixer_cleanup(void){
    sound_cleanup();
    for (uint8_t i = 0; i <= UINT8_MAX; i++)
        if (samples[i]) {
            if (samples[i]->buffer) {
                if (samples[i]->buffer->pcm_data) free(samples[i]->buffer->pcm_data);
                free(samples[i]->buffer);
            } free(samples[i]);
        }
    music_sample = NULL;
}
