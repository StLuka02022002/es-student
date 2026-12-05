#include "stream-task.h"
#include <stddef.h>

#include "platform/platform.h"
#include "systime/systime.h"

stream_task_callback_t stream_task_callback;
stream_state_t state;
uint8_t stream_bits;
uint32_t number;
uint32_t frames;
uint32_t samples;

bool stream_task_init(stream_task_callback_t on_frame)
{
    stream_task_callback = on_frame;
    state = STREAM_STATE_IDLE;
    number = 0;
    frames = 0;
    samples = 0;
}

void stream_task_handle(void)
{
    if (state != STREAM_STATE_RUN)
    {
        return;
    }

    uint32_t nuw_samples;
    uint8_t *next = platform_stream_next(&nuw_samples);

    if (next != NULL)
    {
        stream_header_t header = {0};
        header.sync_word = STREAM_SYNC_WORD;
        header.number = number;
        header.count = nuw_samples;

        number++;
        frames++;
        samples += nuw_samples;

        stream_task_callback(&header, next, 2*nuw_samples);
        platform_stream_release();
    }
}

bool stream_task_start(uint8_t bits)
{
    if (state == STREAM_STATE_IDLE && platform_stream_start(bits))
    {
        stream_bits = bits;
        state = STREAM_STATE_RUN;
        number = 0;
        frames = 0;
        return true;
    }
    return false;
}

void stream_task_stop(void)
{
    platform_stream_stop();
    state = STREAM_STATE_IDLE;
}

stream_state_t stream_task_get_state(void)
{
    return state;
}

uint8_t stream_task_get_bits(void)
{
    return stream_bits;
}

uint32_t stream_task_get_frames(void)
{
    return frames;
}

uint32_t stream_task_get_samples(void)
{
    return samples;
}

uint32_t stream_task_get_overruns(void)
{
    return platform_stream_overruns();
}