/*
 * resample.c: the sound from one rate to another (resample.h).
 *
 * Real hardware: none; the GBA's speaker took the mixer's output at the PWM
 * rate (65536 Hz in Emerald's mode, GBATEK SOUNDBIAS). A host's sound device
 * runs at its own rate (48000 Hz on most), and SDL converts on the way; the
 * RG35XXSP's SDL 2.0.12 played 65536 Hz sound at half speed (2026-12-04), so
 * there the platform converts first (audio.c). Linear interpolation: enough
 * for the GBA's sound, whose own samples are 8-bit.
 */
#include "resample.h"

#define FRACTION_BITS 32u
#define FRACTION_MASK ((UINT64_C(1) << FRACTION_BITS) - 1u)

void resample_init(struct resample_state *state, uint32_t in_rate_hz, uint32_t out_rate_hz)
{
    *state = (struct resample_state){0};
    state->step = ((uint64_t)in_rate_hz << FRACTION_BITS) / out_rate_hz;
    if (state->step == 0u)
        state->step = 1u;
}

size_t resample_max_output(const struct resample_state *state, size_t in_frames)
{
    /* Each step moves position on by step; it starts below 1 input frame. */
    return (size_t)((((uint64_t)in_frames + 1u) << FRACTION_BITS) / state->step) + 1u;
}

/* The input frame at index i of the stream [previous, in[0], in[1], ...]. */
static const int16_t *frame_at(const struct resample_state *state, const int16_t *in, size_t i)
{
    return i == 0u ? state->previous : in + (i - 1u) * RESAMPLE_CHANNELS;
}

size_t resample_run(struct resample_state *state, const int16_t *in, size_t in_frames, int16_t *out,
                    size_t out_capacity)
{
    if (in_frames == 0u)
        return 0;
    size_t written = 0;
    while ((state->position >> FRACTION_BITS) < in_frames && written < out_capacity) {
        const size_t i = (size_t)(state->position >> FRACTION_BITS);
        const int64_t fraction = (int64_t)(state->position & FRACTION_MASK);
        const int16_t *a = frame_at(state, in, i);
        const int16_t *b = frame_at(state, in, i + 1u);
        for (size_t c = 0; c < RESAMPLE_CHANNELS; c++) {
            const int64_t delta = (int64_t)b[c] - a[c];
            out[written * RESAMPLE_CHANNELS + c] = (int16_t)(a[c] + ((delta * fraction) >> FRACTION_BITS));
        }
        written++;
        state->position += state->step;
    }
    /* What is left of position counts from the new previous frame. */
    const uint64_t consumed = (uint64_t)in_frames << FRACTION_BITS;
    state->position = state->position > consumed ? state->position - consumed : 0u;
    for (size_t c = 0; c < RESAMPLE_CHANNELS; c++)
        state->previous[c] = in[(in_frames - 1u) * RESAMPLE_CHANNELS + c];
    return written;
}
