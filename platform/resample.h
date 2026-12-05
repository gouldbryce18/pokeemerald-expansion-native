/*
 * resample.h: converts the sound's stereo 16-bit samples from one rate to
 * another (the GBA's 65536 Hz to a sound device's own, audio.c).
 */
#ifndef PLATFORM_RESAMPLE_H
#define PLATFORM_RESAMPLE_H

#include <stddef.h>
#include <stdint.h>

#define RESAMPLE_CHANNELS 2u

struct resample_state {
    uint64_t step;                       /* input frames per output frame, 32.32 fixed point */
    uint64_t position;                   /* the next output frame's place, in input frames (32.32) from `previous` */
    int16_t previous[RESAMPLE_CHANNELS]; /* the last input frame of the last call */
};

/* in_rate_hz and out_rate_hz are 1 or more. */
void resample_init(struct resample_state *state, uint32_t in_rate_hz, uint32_t out_rate_hz);

/* The most output frames resample_run gives for in_frames input frames. */
size_t resample_max_output(const struct resample_state *state, size_t in_frames);

/* Writes the output frames for in_frames more input frames (interleaved
 * stereo) to out, which holds out_capacity frames, at least
 * resample_max_output(state, in_frames); returns the frames written. Each
 * output frame is the straight line between the two input frames around it
 * (the output runs one input frame behind). */
size_t resample_run(struct resample_state *state, const int16_t *in, size_t in_frames, int16_t *out,
                    size_t out_capacity);

#endif /* PLATFORM_RESAMPLE_H */
