#ifndef SOUND_H
#include <stddef.h>
#include "memchunk.h"
// the game has audio in 48kHz 16-bit mono at all times
#define BUFFER_SIZE 2048
#define SAMPLE_RATE 48000
#ifdef SOUND_GLOBAL
#define GLOBAL
#else
#define GLOBAL extern
#endif
GLOBAL void (*sound_refill_callback)(uint16_t sample_count);
void sound_init(void);
void sound_cleanup(void);
#undef GLOBAL
#define SOUND_H
#else
#warning "Multiple inclusions of sound.h"
#endif
