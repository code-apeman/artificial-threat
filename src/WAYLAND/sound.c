#include "../includes.h"
#include <string.h>
#define SOUND_GLOBAL
#include "../mixer.h"
#include "../error.h"
#define MA_NO_DECODING
#define MA_NO_ENCODING
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

ma_device_config sound_device_config;
ma_device sound_device;

typedef struct {
    ma_data_source_base base;
} mixer_ma_data_source;

mixer_ma_data_source sound_data_source;

ma_result mixer_ma_data_source_read(ma_data_source *data_source,
        void *frames, ma_uint64 frame_count, ma_uint64* frames_read){
    sound_refill_callback(frame_count);
    memcpy(frames, sample_buffer, frame_count * sizeof(output_sample));
    if (frames_read) *frames_read = frame_count;
    return MA_SUCCESS;
}

ma_result mixer_ma_data_source_seek(ma_data_source *data_source,
        ma_uint64 frame_index){
    return MA_NOT_IMPLEMENTED;
    (void) data_source; (void) frame_index; // unused
}

ma_result mixer_ma_data_source_get_data_format(ma_data_source* data_source,
        ma_format* format, ma_uint32* channels, ma_uint32* sample_rate,
        ma_channel* channel_map, size_t channel_map_cap){
    *format = ma_format_s16;
    *channels = 1;
    *sample_rate = SAMPLE_RATE;
    *channel_map = MA_CHANNEL_MONO;
    return MA_SUCCESS;
}

ma_result mixer_ma_data_source_get_cursor(ma_data_source* data_source,
        ma_uint64* cursor){
    *cursor = 0;
    return MA_NOT_IMPLEMENTED;
    (void) data_source; // unused
}

ma_result mixer_ma_data_source_get_length(ma_data_source* data_source,
        ma_uint64* length){
    *length = BUFFER_SIZE;
    return MA_SUCCESS;
    (void) data_source; // unused
}

ma_data_source_vtable mixer_ma_data_source_vtable = {
    mixer_ma_data_source_read,
    mixer_ma_data_source_seek,
    mixer_ma_data_source_get_data_format,
    mixer_ma_data_source_get_cursor,
    mixer_ma_data_source_get_length
};

ma_result mixer_ma_data_source_init(mixer_ma_data_source *source){
    ma_result result;
    ma_data_source_config base_config;

    base_config = ma_data_source_config_init();
    base_config.vtable = &mixer_ma_data_source_vtable;
    result = ma_data_source_init(&base_config, &source->base);
    if (result != MA_SUCCESS) return result;
    return MA_SUCCESS;
}

void mixer_ma_data_source_uninit(mixer_ma_data_source *source){
    ma_data_source_uninit(&source->base);
}

void data_callback(ma_device *device, void *output, const void *input,
        ma_uint32 frame_count){
    mixer_ma_data_source_read((mixer_ma_data_source*)device->pUserData, output,
            frame_count, NULL);
}

void sound_init(){
    sound_device_config = ma_device_config_init(ma_device_type_playback);
    sound_device_config.playback.format = ma_format_s16;
    sound_device_config.playback.channels = 1;
    sound_device_config.sampleRate = 48000;
    sound_device_config.dataCallback = data_callback;
    sound_device_config.pUserData = &sound_data_source;

    if (ma_device_init(NULL, &sound_device_config, &sound_device) != MA_SUCCESS)
        handle_init_error("Could not initialize the sound device",
                "sound_init (sound.c)");
    if (ma_device_start(&sound_device) != MA_SUCCESS)
        handle_init_error("Could not start the sound device",
                "sound_init (sound.c)");
}

void sound_cleanup(){
    ma_device_uninit(&sound_device);
}
