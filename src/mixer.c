#define MIXER_GLOBAL
#include "mixer.h"
#include <stdlib.h>

struct module *music;

void mixer_init(){
    sample_count = 1;
    samples = malloc(sizeof(active_sample*) * 256);
    for (uint8_t i = 0; i <= UINT8_MAX; i++)
        samples[i] = NULL;
    music_sample = samples[0];
}

bool load_and_play_module(memchunk *module){
    struct data module_data = { (char*) module->pointer, module->size };
    char message[64];
    music = module_load(&module_data, message);
    if (!music) return false;

    return true;
}


