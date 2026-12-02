#define MIXER_GLOBAL
#include "mixer.h"
#include "libxm/xm.h"
#include <stdlib.h>

void mixer_init(void){
    sample_count = 1;
    samples = malloc(sizeof(active_sample*) * 256);
    for (uint8_t i = 0; i <= UINT8_MAX; i++)
        samples[i] = NULL;
    music_sample = samples[0];
}

bool load_and_play_module(memchunk *module){
    return true;
}

void mixer_cleanup(void){
    for (uint8_t i = 0; i <= UINT8_MAX; i++)
        if (samples[i]) {
            if (samples[i]->buffer) {
                if (samples[i]->buffer->pcm_data) free(samples[i]->buffer->pcm_data);
                free(samples[i]->buffer);
            } free(samples[i]);
        }
    free(samples);
    samples = NULL;
    music_sample = NULL;
}
