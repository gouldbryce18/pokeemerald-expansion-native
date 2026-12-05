/*
 * audio.c: the speaker, via SDL2's queue API.
 *
 * Real hardware: the sound mixer's output is a continuous stream at the PWM
 * stage's sampling rate (65536 Hz in the mode Emerald selects, GBATEK
 * SOUNDBIAS), consumed in real time; frame.h says what rate the platform
 * opens the device at.
 * Here: a push model, SDL_OpenAudioDevice (not the legacy SDL_OpenAudio)
 * with no callback, and SDL_QueueAudio once per frame, as the reference
 * ports do (docs/research/); the ports' pitfalls avoided here are the
 * unbounded queue, unchecked calls and missing cleanup.
 *
 * Format: signed 16-bit native-endian stereo. allowed_changes = 0 makes SDL
 * convert internally (an SDL_AudioStream between the queue and the driver)
 * so the obtained spec equals the request even where the driver or the
 * hardware only runs at 48000 or 44100 Hz, which most do: the 65536 Hz grid
 * reaches them resampled by SDL, as 32768 Hz did. The obtained spec is still
 * compared and a mismatch is an error.
 *
 * Except on the handheld (64-bit ARM): there SDL 2.0.12 consumed the queue
 * at half speed (the RG35XXSP, 2026-12-04: half the sound dropped, heard as
 * choppy). There the device may open at its own rate, and the sound is
 * converted to it here (resample.c) before it is queued.
 *
 * Queue bound: the GBA frame period is 280896 cycles at 16777216 Hz
 * (59.7275 Hz, GBATEK "LCD Dimensions and Timings"). Four frame periods
 * (67 ms) is the most audio allowed to wait: enough to absorb a late frame
 * or two, small enough that the sound does not lag the picture visibly.
 *
 * SDL docs: https://wiki.libsdl.org/SDL2/CategoryAudio
 */
#include "audio.h"
#include "resample.h"

#include <stdio.h>

#include <SDL.h>

#include "gba_timing.h"

#define MODULE "audio"

#define CHANNELS 2u
#define BYTES_PER_SAMPLE_FRAME ((size_t)CHANNELS * sizeof(int16_t))
/* SDL wants a power of two. 512 frames is 11 ms at 44.1 kHz. The handheld
 * (64-bit ARM: the RG35XXSP's ALSA under SDL 2.0.12, which also converts the
 * GBA's rate to the codec's) gets 2048, about 31 ms at 65536 Hz: with 512 its
 * sound was choppy (2026-12-04). */
#if defined(__aarch64__)
#define DEVICE_BUFFER_SAMPLES 2048u
#else
#define DEVICE_BUFFER_SAMPLES 512u
#endif

/* The most sound kept queued, in GBA frames: more on the handheld (64-bit
 * ARM), where the queue must cover its slower frames (frame.h,
 * FRAME_AUDIO_PREROLL_FRAMES): about 167 ms there, 67 ms elsewhere. */
#if defined(__aarch64__)
#define MAX_QUEUED_VIDEO_FRAMES 10u
#else
#define MAX_QUEUED_VIDEO_FRAMES 4u
#endif

static struct {
    bool initialised;
    bool silent;
    bool paused;
    uint32_t sample_rate_hz;
    SDL_AudioDeviceID device;
    bool owns_audio_subsystem;
    uint64_t dropped_frames;
    uint64_t underruns;
    uint64_t total_frames;
    uint16_t device_buffer_samples; /* what SDL gave, which may differ from DEVICE_BUFFER_SAMPLES */
    uint32_t device_rate_hz;        /* the device's rate: sample_rate_hz unless converted (above) */
    struct resample_state resample; /* used when device_rate_hz differs */
    uint64_t device_frames_queued;  /* every frame handed to SDL, at the device's rate */
} state = {.paused = true};

#define MS_PER_SECOND 1000.0 /* audio_report's milliseconds */

/* The rate asked of the handheld's sound device (open_device). */
#define HANDHELD_DEVICE_RATE_HZ 32000u

/* The converted sound of one call to SDL_QueueAudio, at most. */
#define RESAMPLE_BUFFER_FRAMES 4096u
static int16_t resample_buffer[RESAMPLE_BUFFER_FRAMES * CHANNELS];

static int sdl_error(const char *call)
{
    (void)fprintf(stderr, MODULE ": %s failed: %s\n", call, SDL_GetError());
    return -1;
}

size_t audio_max_queued_frames(uint32_t sample_rate_hz)
{
    /* Frames per video frame, rounded up, times the allowed video frames. */
    uint64_t per_video_frame = ((uint64_t)sample_rate_hz * GBA_CYCLES_PER_FRAME + GBA_CPU_HZ - 1u) / GBA_CPU_HZ;
    return (size_t)(per_video_frame * MAX_QUEUED_VIDEO_FRAMES);
}

static int open_device(void)
{
    SDL_AudioSpec want;
    SDL_AudioSpec have;
    SDL_zero(want);
    SDL_zero(have);
#if defined(__aarch64__)
    /* The RG35XXSP's SDL 2.0.12 reported 64000 Hz for a 65536 Hz request but
     * its device took 32000 frames a second (2026-12-04): ask for that rate
     * outright, and convert to it here. */
    want.freq = (int)HANDHELD_DEVICE_RATE_HZ;
#else
    want.freq = (int)state.sample_rate_hz;
#endif
    want.format = AUDIO_S16SYS;
    want.channels = (Uint8)CHANNELS;
    want.samples = (Uint16)DEVICE_BUFFER_SAMPLES;
    want.callback = NULL;
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0)
        return sdl_error("SDL_InitSubSystem(SDL_INIT_AUDIO)");
    state.owns_audio_subsystem = true;
#if defined(__aarch64__)
    const int allowed_changes = SDL_AUDIO_ALLOW_FREQUENCY_CHANGE;
#else
    const int allowed_changes = 0;
#endif
    state.device = SDL_OpenAudioDevice(NULL, 0, &want, &have, allowed_changes);
    if (state.device == 0)
        return sdl_error("SDL_OpenAudioDevice");
#if defined(__aarch64__)
    const bool rate_ok = have.freq > 0; /* any rate: converted to (resample.c) */
#else
    const bool rate_ok = have.freq == want.freq;
#endif
    if (!rate_ok || have.format != want.format || have.channels != want.channels) {
        (void)fprintf(stderr, MODULE ": SDL_OpenAudioDevice returned a different spec than requested\n");
        return -1;
    }
    state.device_buffer_samples = have.samples;
    state.device_rate_hz = (uint32_t)have.freq;
    resample_init(&state.resample, state.sample_rate_hz, state.device_rate_hz);
    return 0; /* SDL opens devices paused */
}

int audio_init(uint32_t sample_rate_hz, enum audio_output output)
{
    if (sample_rate_hz == 0u || sample_rate_hz > AUDIO_MAX_SAMPLE_RATE_HZ) {
        (void)fprintf(stderr, MODULE ": audio_init: sample rate %u Hz out of range 1..%u\n", sample_rate_hz,
                      AUDIO_MAX_SAMPLE_RATE_HZ);
        return -1;
    }
    if (state.initialised) {
        (void)fprintf(stderr, MODULE ": audio_init: already initialised\n");
        return -1;
    }
    state.sample_rate_hz = sample_rate_hz;
    state.device_rate_hz = sample_rate_hz;
    state.silent = (output == AUDIO_SILENT);
    state.paused = true;
    state.dropped_frames = 0;
    state.device_frames_queued = 0;
    state.underruns = 0;
    state.total_frames = 0;
    state.initialised = true;
    if (!state.silent && open_device() != 0) {
        audio_shutdown();
        return -1;
    }
    return 0;
}

int audio_set_paused(bool paused)
{
    if (!state.initialised) {
        (void)fprintf(stderr, MODULE ": audio_set_paused: not initialised\n");
        return -1;
    }
    state.paused = paused;
    if (state.silent)
        return 0;
    SDL_PauseAudioDevice(state.device, paused ? 1 : 0); /* returns void */
    return 0;
}

bool audio_paused(void)
{
    return state.paused;
}

/* Converts to the device's rate and queues, in pieces that fit resample_buffer. */
static int queue_converted(const int16_t *stereo, size_t frames)
{
    while (frames > 0u) {
        size_t piece = frames;
        while (piece > 1u && resample_max_output(&state.resample, piece) > RESAMPLE_BUFFER_FRAMES)
            piece /= 2u;
        const size_t out = resample_run(&state.resample, stereo, piece, resample_buffer, RESAMPLE_BUFFER_FRAMES);
        if (out > 0u && SDL_QueueAudio(state.device, resample_buffer, (Uint32)(out * BYTES_PER_SAMPLE_FRAME)) != 0)
            return sdl_error("SDL_QueueAudio");
        state.device_frames_queued += out;
        stereo += piece * CHANNELS;
        frames -= piece;
    }
    return 0;
}

int audio_queue(const int16_t *stereo, size_t frames)
{
    if (!state.initialised || (stereo == NULL && frames != 0u)) {
        (void)fprintf(stderr, MODULE ": audio_queue: not initialised or no samples\n");
        return -1;
    }
    if (frames == 0u)
        return 0;
    size_t max_frames = audio_max_queued_frames(state.sample_rate_hz);
    if (frames > max_frames) { /* also keeps the byte count inside Uint32 */
        state.dropped_frames += frames;
        return 0;
    }
    if (state.silent) {
        state.total_frames += frames;
        return 0;
    }
    uint32_t queued = SDL_GetQueuedAudioSize(state.device);
    if (queued == 0u && !state.paused)
        state.underruns++;
    /* The queue holds the device's frames: compare in those. */
    const size_t device_max = audio_max_queued_frames(state.device_rate_hz);
    const size_t device_frames = (size_t)((uint64_t)frames * state.device_rate_hz / state.sample_rate_hz);
    if ((size_t)queued / BYTES_PER_SAMPLE_FRAME + device_frames > device_max) {
        state.dropped_frames += frames;
        return 0;
    }
    if (state.device_rate_hz == state.sample_rate_hz) {
        if (SDL_QueueAudio(state.device, stereo, (Uint32)(frames * BYTES_PER_SAMPLE_FRAME)) != 0)
            return sdl_error("SDL_QueueAudio");
        state.device_frames_queued += frames;
    } else if (queue_converted(stereo, frames) != 0) {
        return -1;
    }
    state.total_frames += frames;
    return 0;
}

void audio_clear(void)
{
    if (state.initialised && !state.silent)
        SDL_ClearQueuedAudio(state.device);
}

void audio_shutdown(void)
{
    if (state.device != 0)
        SDL_CloseAudioDevice(state.device);
    if (state.owns_audio_subsystem)
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    state.device = 0;
    state.owns_audio_subsystem = false;
    state.initialised = false;
    state.silent = false;
    state.paused = true;
}

uint32_t audio_queued_bytes(void)
{
    if (!state.initialised || state.silent)
        return 0;
    return SDL_GetQueuedAudioSize(state.device);
}

uint64_t audio_dropped_frames(void)
{
    return state.dropped_frames;
}
uint64_t audio_underruns(void)
{
    return state.underruns;
}
uint64_t audio_total_frames(void)
{
    return state.total_frames;
}

void audio_report(void)
{
    if (!state.initialised || state.silent) {
        (void)fprintf(stderr, MODULE ": no audio device\n");
        return;
    }
    (void)fprintf(stderr,
                  MODULE ": the game's sound %u Hz, the device's %u Hz%s; device buffer %u samples (%.1f ms; "
                         "asked for %u), queue up to %u frames\n",
                  (unsigned)state.sample_rate_hz, (unsigned)state.device_rate_hz,
                  state.device_rate_hz != state.sample_rate_hz ? " (converted here)" : "",
                  (unsigned)state.device_buffer_samples,
                  MS_PER_SECOND * state.device_buffer_samples / state.device_rate_hz, DEVICE_BUFFER_SAMPLES,
                  MAX_QUEUED_VIDEO_FRAMES);
}

uint64_t audio_device_frames_played(void)
{
    if (!state.initialised || state.silent)
        return 0;
    const uint64_t waiting = SDL_GetQueuedAudioSize(state.device) / BYTES_PER_SAMPLE_FRAME;
    return state.device_frames_queued > waiting ? state.device_frames_queued - waiting : 0u;
}
