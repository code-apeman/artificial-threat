#include <stdint.h>
#define MIXER_GLOBAL
#include "mixer.h"
#include "libxm/xm.h"
#include "error.h"
#include <string.h>
#include <stdlib.h>
#include <errno.h>

static xm_context_t *music;
char *context_buffer;

void mixer_refill(uint16_t sample_count);

bool music_end_callback(uint8_t sample_id, uint16_t sample_count);

void mixer_init(void){
    sample_count = 1;
    memset(samples, 0, sizeof(samples));
    memset(sample_buffer, 0, sizeof(sample_buffer));
    sound_refill_callback = mixer_refill;
    music_sample = samples[0] = malloc(sizeof(active_sample));
    *music_sample = (active_sample){
        .id = 0,
        .pos = 0,
        .volume = 255,
        .end_callback = music_end_callback,
        .buffer = malloc(sizeof(active_sample_buffer))
    };
    *music_sample->buffer = (active_sample_buffer){
        .length = BUFFER_SIZE,
        .sample_rate = SAMPLE_RATE,
        .flags = MF_PCM16 | MF_LOOP,
        .pcm_data = malloc(sizeof(output_sample) * BUFFER_SIZE)
    };
    sound_init();
}

bool music_end_callback(uint8_t sample_id, uint16_t sample_count){
    if (!(context_buffer
        && music
        && music_sample->buffer
        && music_sample->buffer->length == BUFFER_SIZE
        && music_sample->buffer->pcm_data
    )) return false;
    float floatbuf[sample_count];
    xm_generate_samples_noninterleaved(music, floatbuf, floatbuf, sample_count);
    for (int i = 0; i < sample_count; i++) {
        signed int pcm_sample = (floatbuf[i] * .5f * 32768);
        if (pcm_sample > 32767) pcm_sample = 32767;
        else if (pcm_sample < -32768) pcm_sample = -32768;
        ((output_sample*) music_sample->buffer->pcm_data)[i] = (output_sample) pcm_sample;
    }
    return true;
    (void) sample_id; // unused; always zero - referred to as music_sample
}

bool load_and_play_module(memchunk *module){
    if (music) { free(music); music = NULL; }
    if (context_buffer) { free(context_buffer); context_buffer = NULL; }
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
    music_end_callback(0, BUFFER_SIZE);
    return true;
}

void mixer_refill(uint16_t sample_count){
    // TODO: audio processing
    memcpy(sample_buffer, music_sample->buffer->pcm_data, sizeof(output_sample) * sample_count);
    music_end_callback(0, sample_count);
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
