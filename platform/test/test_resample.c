/*
 * test_resample.c: the sound's rate conversion (resample.c): the number of
 * frames out for a second in, a steady signal kept steady, a ramp kept a
 * straight line, the same rate as a copy one frame late, and chunks of any
 * size giving the same output as one call.
 */
#include "resample.h"
#include "ptest.h"

#include <stdint.h>
#include <stdlib.h>

#define GBA_RATE 65536u
#define DEVICE_RATE 48000u
#define CHUNK 1097u /* about one GBA frame's samples */

static int16_t *steady(size_t frames, int16_t left, int16_t right)
{
    int16_t *in = malloc(frames * RESAMPLE_CHANNELS * sizeof *in);
    for (size_t i = 0; i < frames; i++) {
        in[i * 2u] = left;
        in[i * 2u + 1u] = right;
    }
    return in;
}

/* out holds the values of expected, count of them. */
static void expect_frames(const int16_t *out, const int16_t *expected, size_t count)
{
    for (size_t i = 0; i < count; i++)
        PT_ASSERT_EQ_INT(out[i], expected[i]);
}

PTEST(a_second_at_65536_gives_a_second_at_48000)
{
    struct resample_state state;
    resample_init(&state, GBA_RATE, DEVICE_RATE);
    int16_t *in = steady(CHUNK, 1, 2);
    int16_t *out = malloc(resample_max_output(&state, CHUNK) * RESAMPLE_CHANNELS * sizeof *out);
    size_t total = 0;
    size_t fed = 0;
    while (fed < GBA_RATE) {
        size_t n = GBA_RATE - fed < CHUNK ? GBA_RATE - fed : CHUNK;
        total += resample_run(&state, in, n, out, resample_max_output(&state, n));
        fed += n;
    }
    PT_ASSERT(total >= DEVICE_RATE - 1u && total <= DEVICE_RATE + 1u);
    free(in);
    free(out);
}

PTEST(a_steady_signal_stays_steady)
{
    struct resample_state state;
    resample_init(&state, GBA_RATE, DEVICE_RATE);
    int16_t *in = steady(CHUNK, -1234, 5678);
    int16_t *out = malloc(resample_max_output(&state, CHUNK) * RESAMPLE_CHANNELS * sizeof *out);
    (void)resample_run(&state, in, CHUNK, out, resample_max_output(&state, CHUNK)); /* leaves the silent start */
    size_t n = resample_run(&state, in, CHUNK, out, resample_max_output(&state, CHUNK));
    PT_ASSERT(n > 0u);
    for (size_t i = 0; i < n; i++) {
        PT_ASSERT_EQ_INT(out[i * 2u], -1234);
        PT_ASSERT_EQ_INT(out[i * 2u + 1u], 5678);
    }
    free(in);
    free(out);
}

PTEST(the_same_rate_is_a_copy_one_frame_late)
{
    struct resample_state state;
    resample_init(&state, DEVICE_RATE, DEVICE_RATE);
    const int16_t in[8] = {10, 11, 20, 21, 30, 31, 40, 41};
    int16_t out[16] = {0};
    size_t n = resample_run(&state, in, 4u, out, 8u);
    PT_ASSERT_EQ_INT((int)n, 4);
    int16_t expected[8] = {0, 0, 10, 11, 20, 21, 30, 31};
    expect_frames(out, expected, sizeof expected / sizeof expected[0]);
}

PTEST(half_the_rate_takes_every_other_frame)
{
    struct resample_state state;
    resample_init(&state, 2u, 1u);
    const int16_t in[8] = {10, 11, 20, 21, 30, 31, 40, 41};
    int16_t out[16] = {0};
    size_t n = resample_run(&state, in, 4u, out, 8u);
    PT_ASSERT_EQ_INT((int)n, 2);
    int16_t expected[4] = {0, 0, 20, 21};
    expect_frames(out, expected, sizeof expected / sizeof expected[0]);
}

PTEST(twice_the_rate_draws_the_line_between)
{
    struct resample_state state;
    resample_init(&state, 1u, 2u);
    const int16_t in[4] = {100, -100, 200, -200};
    int16_t out[16] = {0};
    size_t n = resample_run(&state, in, 2u, out, 8u);
    PT_ASSERT_EQ_INT((int)n, 4);
    int16_t expected[8] = {0, 0, 50, -50, 100, -100, 150, -150};
    expect_frames(out, expected, sizeof expected / sizeof expected[0]);
}

PTEST(chunks_of_any_size_give_the_same_output)
{
    enum { FRAMES = 5000 };
    int16_t *in = malloc(FRAMES * RESAMPLE_CHANNELS * sizeof *in);
    for (size_t i = 0; i < FRAMES * RESAMPLE_CHANNELS; i++)
        in[i] = (int16_t)((int)((i * 7919u) % 20000u) - 10000);
    struct resample_state whole;
    resample_init(&whole, GBA_RATE, DEVICE_RATE);
    size_t capacity = resample_max_output(&whole, FRAMES);
    int16_t *one = calloc(capacity * RESAMPLE_CHANNELS, sizeof *one);
    size_t n_one = resample_run(&whole, in, FRAMES, one, capacity);
    struct resample_state parts;
    resample_init(&parts, GBA_RATE, DEVICE_RATE);
    int16_t *many = calloc(capacity * RESAMPLE_CHANNELS, sizeof *many);
    size_t n_many = 0;
    static const size_t sizes[] = {1u, 7u, 1097u, 3u, 500u};
    size_t fed = 0;
    for (size_t k = 0; fed < FRAMES; k++) {
        size_t n = sizes[k % 5u];
        if (n > FRAMES - fed)
            n = FRAMES - fed;
        n_many += resample_run(&parts, in + fed * RESAMPLE_CHANNELS, n, many + n_many * RESAMPLE_CHANNELS,
                               capacity - n_many);
        fed += n;
    }
    PT_ASSERT_EQ_INT((int)n_many, (int)n_one);
    PT_ASSERT_MEM_EQ(many, one, n_one * RESAMPLE_CHANNELS * sizeof *one);
    free(in);
    free(one);
    free(many);
}

PTEST_MAIN()
