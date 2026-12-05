/*
 * perf.c: the --perf report, for the handheld (CLAUDE.md H8: memory well
 * under 512 MB, watch frame time).
 *
 * Real hardware: nothing; the GBA's CPU always had a whole frame, 280896
 * cycles (GBATEK "LCD Dimensions and Timings"). Here a frame's work (the
 * game, the picture, the sound) must fit in the same 1/59.7275 s, or the
 * game runs slow. Every PERF_REPORT_FRAMES frames one line goes to stderr
 * (the handheld launcher's log.txt): the frames' average and longest work,
 * how many went over the frame's time, and the most memory the process has
 * held (host_process_peak_memory_kib).
 */
#include "perf.h"

#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include <SDL.h>

#include "audio.h"
#include "gba_timing.h"
#include "host_process.h"

#define MODULE "perf"
/* About ten seconds of frames between reports. */
#define PERF_REPORT_FRAMES 600u
#define US_PER_SECOND UINT64_C(1000000)
#define US_PER_MS 1000.0
#define KIB_PER_MIB 1024

struct perf_state {
    bool on;
    uint64_t counter_hz;
    uint64_t budget_ticks; /* one GBA frame */
    uint64_t wait_end;     /* 0: no wait has ended yet */
    uint64_t frame_count;  /* frames in the reports so far */
    uint32_t frames;
    uint32_t over_budget;
    uint64_t work_sum;
    uint64_t work_max;
    uint64_t report_start;     /* the counter at the start of this report's frames */
    uint64_t played_before;    /* audio_device_frames_played at that time */
    uint64_t underruns_before; /* the audio counts at the last report */
    uint64_t dropped_before;
};

static struct perf_state state;

void perf_init(void)
{
    uint64_t hz = SDL_GetPerformanceFrequency();
    state = (struct perf_state){0};
    if (hz == 0u)
        return;
    state.on = true;
    state.counter_hz = hz;
    state.report_start = SDL_GetPerformanceCounter();
    state.budget_ticks = hz * GBA_CYCLES_PER_FRAME / GBA_CPU_HZ;
    (void)fprintf(stderr, MODULE ": a frame has %.2f ms; a report every %u frames\n",
                  (double)state.budget_ticks * US_PER_SECOND / (double)hz / US_PER_MS, PERF_REPORT_FRAMES);
}

static double ticks_to_ms(uint64_t ticks)
{
    return (double)ticks * US_PER_SECOND / (double)state.counter_hz / US_PER_MS;
}

static void report(void)
{
    long peak_kib = host_process_peak_memory_kib();
    /* Real time: the frames should take frames / 59.7275 s, and the device
     * should play its own rate's worth of sound a second. */
    const uint64_t now = SDL_GetPerformanceCounter();
    const uint64_t played = audio_device_frames_played();
    const double seconds = state.report_start != 0u ? (double)(now - state.report_start) / (double)state.counter_hz
                                                    : 0.0;
    if (seconds > 0.0)
        (void)fprintf(
            stderr, MODULE ": %u frames in %.2f s (%.2f a second); the sound device played %.0f samples a second\n",
            (unsigned)state.frames, seconds, state.frames / seconds, (double)(played - state.played_before) / seconds);
    state.report_start = now;
    state.played_before = played;
    (void)fprintf(stderr,
                  MODULE ": frames %" PRIu64 "-%" PRIu64
                         ": work average %.2f ms, longest %.2f ms, %u over the frame's time; ",
                  state.frame_count + 1u, state.frame_count + state.frames, ticks_to_ms(state.work_sum / state.frames),
                  ticks_to_ms(state.work_max), (unsigned)state.over_budget);
    if (peak_kib < 0)
        (void)fprintf(stderr, "peak memory unknown; ");
    else
        (void)fprintf(stderr, "peak memory %ld MiB; ", peak_kib / KIB_PER_MIB);
    /* The sound ran dry (underruns: the game fell behind), or was too far ahead
     * and a frame's sound was thrown away (dropped). Either is heard as a crackle. */
    uint64_t underruns = audio_underruns();
    uint64_t dropped = audio_dropped_frames();
    (void)fprintf(stderr, "sound: %llu underruns, %llu samples dropped, %u bytes queued\n",
                  (unsigned long long)(underruns - state.underruns_before),
                  (unsigned long long)(dropped - state.dropped_before), (unsigned)audio_queued_bytes());
    state.underruns_before = underruns;
    state.dropped_before = dropped;
    state.frame_count += state.frames;
    state.frames = 0;
    state.over_budget = 0;
    state.work_sum = 0;
    state.work_max = 0;
}

void perf_frame_work_done(void)
{
    if (!state.on || state.wait_end == 0u)
        return;
    uint64_t work = SDL_GetPerformanceCounter() - state.wait_end;
    state.work_sum += work;
    if (work > state.work_max)
        state.work_max = work;
    if (work > state.budget_ticks)
        state.over_budget++;
    if (++state.frames == PERF_REPORT_FRAMES)
        report();
}

void perf_frame_wait_done(void)
{
    if (state.on)
        state.wait_end = SDL_GetPerformanceCounter();
}

void perf_shutdown(void)
{
    if (state.on && state.frames > 0u)
        report();
    state.on = false;
}
