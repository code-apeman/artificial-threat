#ifndef MIXER_H
#define MIXER_H
#include "sound.h"
#ifdef MIXER_GLOBAL
#define GLOBAL
#else
#define GLOBAL extern
#endif

#include <stdint.h>
#include <stdbool.h>
#include "memchunk.h"
#define MF_NONE 0           // 8-bit mono sample, not to be looped
#define MF_PCM16 1 << 0     // sample is int16, not uint8
#define MF_STEREO 1 << 1    // sample is stereo
#define MF_LOOP 1 << 2      // loop the sample
typedef struct active_sample_buffer {
    uint32_t length;        // in samples
    unsigned char flags;    // MF_ flags ORed with each other, or MF_NONE
    uint16_t sample_rate;   // not like i know interpolation, but whatever
    void *pcm_data;
} active_sample_buffer;
typedef struct active_sample {
    uint8_t id;
    active_sample_buffer *buffer;
    uint32_t pos;
    uint8_t volume;
    bool (*end_callback)(uint8_t sample_id);  // to e. g. refill the buffer;
                                            // if returns true, restart playback
                                            // else, clean up
} active_sample;

GLOBAL uint8_t sample_count;
GLOBAL active_sample *samples[256];
GLOBAL active_sample *music_sample;

GLOBAL int16_t sample_buffer[BUFFER_SIZE];

void mixer_init(void);
bool load_and_play_module(memchunk *module_chunk);
void mixer_cleanup(void);

#undef GLOBAL
#else
#warning "Multiple inclusions of \"mixer.h\""
#endif
