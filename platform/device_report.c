/*
 * device_report.c: --device-report. What the device's SDL offers the game,
 * printed once at start, and the presses of any joystick SDL does not know as
 * a game controller, printed as they come.
 *
 * Real hardware: none; the GBA's keypad was fixed (GBATEK "GBA Keypad
 * Input"). A handheld's built-in buttons reach SDL as a joystick, and only a
 * joystick with a mapping (SDL's own list, or SDL_GAMECONTROLLERCONFIG) is a
 * game controller the game reads (input.c). For one without, this log says
 * which button, hat or axis each press is, which is what a mapping line for
 * gamecontrollerdb.txt needs.
 */
#include "device_report.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include <SDL.h>

#include "audio.h"
#include "video.h"

#define MODULE "device_report"
/* Enough for every button a few times, without filling the log. */
#define DEVICE_REPORT_MAX_EVENTS 300u
#define DEVICE_REPORT_MAX_JOYSTICKS 8
/* SDL's axes run -32768..32767: a press is past half. */
#define AXIS_PRESS_THRESHOLD 16384
#define GUID_TEXT_SIZE 33

struct device_report_state {
    bool on;
    unsigned events_logged;
    SDL_Joystick *unmapped[DEVICE_REPORT_MAX_JOYSTICKS];
    /* Each unmapped joystick's axes past the threshold, a bit an axis, so an
     * axis is logged when it crosses, not on every motion. */
    unsigned axes_pressed[DEVICE_REPORT_MAX_JOYSTICKS];
};

static struct device_report_state state;

static void report_versions(void)
{
    SDL_version compiled;
    SDL_version linked;
    SDL_VERSION(&compiled);
    SDL_GetVersion(&linked);
    (void)fprintf(stderr, MODULE ": SDL compiled %u.%u.%u, running %u.%u.%u\n", compiled.major, compiled.minor,
                  compiled.patch, linked.major, linked.minor, linked.patch);
    const char *video = SDL_GetCurrentVideoDriver();
    const char *audio = SDL_GetCurrentAudioDriver();
    (void)fprintf(stderr, MODULE ": video driver %s, audio driver %s\n", video != NULL ? video : "(none)",
                  audio != NULL ? audio : "(none)");
    SDL_DisplayMode mode;
    if (SDL_GetCurrentDisplayMode(0, &mode) == 0)
        (void)fprintf(stderr, MODULE ": display 0: %dx%d at %d Hz\n", mode.w, mode.h, mode.refresh_rate);
    else
        (void)fprintf(stderr, MODULE ": display 0: unknown (%s)\n", SDL_GetError());
    video_report();
    audio_report();
}

static void open_unmapped(int device_index)
{
    for (int slot = 0; slot < DEVICE_REPORT_MAX_JOYSTICKS; slot++) {
        if (state.unmapped[slot] != NULL)
            continue;
        state.unmapped[slot] = SDL_JoystickOpen(device_index);
        if (state.unmapped[slot] == NULL)
            (void)fprintf(stderr, MODULE ": SDL_JoystickOpen(%d) failed: %s\n", device_index, SDL_GetError());
        else
            (void)fprintf(stderr, MODULE ":   no mapping: its presses are logged below (\"joystick %d\")\n",
                          (int)SDL_JoystickInstanceID(state.unmapped[slot]));
        return;
    }
}

static void report_joysticks(void)
{
    int count = SDL_NumJoysticks();
    if (count < 0) {
        (void)fprintf(stderr, MODULE ": SDL_NumJoysticks failed: %s\n", SDL_GetError());
        return;
    }
    (void)fprintf(stderr, MODULE ": %d joystick(s)\n", count);
    for (int i = 0; i < count; i++) {
        char guid[GUID_TEXT_SIZE];
        const char *name = SDL_JoystickNameForIndex(i);
        SDL_JoystickGetGUIDString(SDL_JoystickGetDeviceGUID(i), guid, (int)sizeof guid);
        bool mapped = SDL_IsGameController(i) == SDL_TRUE;
        (void)fprintf(stderr, MODULE ": joystick %d: \"%s\", GUID %s, %s\n", i, name != NULL ? name : "(no name)", guid,
                      mapped ? "a game controller" : "NOT a game controller");
        if (mapped) {
            char *mapping = SDL_GameControllerMappingForDeviceIndex(i);
            if (mapping != NULL) {
                (void)fprintf(stderr, MODULE ":   mapping: %s\n", mapping);
                SDL_free(mapping);
            }
        } else {
            open_unmapped(i);
        }
    }
}

int device_report_init(void)
{
    state = (struct device_report_state){0};
    state.on = true;
    report_versions();
    report_joysticks();
    (void)fprintf(stderr, MODULE ": logging the first %u presses\n", DEVICE_REPORT_MAX_EVENTS);
    return 0;
}

static int unmapped_slot(SDL_JoystickID instance_id)
{
    for (int slot = 0; slot < DEVICE_REPORT_MAX_JOYSTICKS; slot++) {
        if (state.unmapped[slot] != NULL && SDL_JoystickInstanceID(state.unmapped[slot]) == instance_id)
            return slot;
    }
    return -1;
}

/* An axis is logged when it crosses AXIS_PRESS_THRESHOLD either way. */
static void log_axis(const SDL_JoyAxisEvent *axis)
{
    int slot = unmapped_slot(axis->which);
    if (slot < 0 || axis->axis >= sizeof(unsigned) * 8u)
        return;
    unsigned bit = 1u << axis->axis;
    bool pressed = abs((int)axis->value) >= AXIS_PRESS_THRESHOLD;
    if (pressed == ((state.axes_pressed[slot] & bit) != 0u))
        return;
    state.axes_pressed[slot] ^= bit;
    const char *what = "released";
    if (pressed)
        what = axis->value < 0 ? "pressed -" : "pressed +";
    (void)fprintf(stderr, MODULE ": joystick %d axis %u %s (%d)\n", (int)axis->which, (unsigned)axis->axis, what,
                  (int)axis->value);
    state.events_logged++;
}

void device_report_handle_event(const union SDL_Event *event)
{
    if (!state.on || event == NULL || state.events_logged >= DEVICE_REPORT_MAX_EVENTS)
        return;
    switch (event->type) {
    case SDL_KEYDOWN:
        if (event->key.repeat == 0) {
            (void)fprintf(stderr, MODULE ": key %s (scancode %d)\n", SDL_GetScancodeName(event->key.keysym.scancode),
                          (int)event->key.keysym.scancode);
            state.events_logged++;
        }
        break;
    case SDL_JOYBUTTONDOWN:
        if (unmapped_slot(event->jbutton.which) >= 0) {
            (void)fprintf(stderr, MODULE ": joystick %d button %u\n", (int)event->jbutton.which,
                          (unsigned)event->jbutton.button);
            state.events_logged++;
        }
        break;
    case SDL_JOYHATMOTION:
        if (unmapped_slot(event->jhat.which) >= 0 && event->jhat.value != SDL_HAT_CENTERED) {
            (void)fprintf(stderr, MODULE ": joystick %d hat %u value %u\n", (int)event->jhat.which,
                          (unsigned)event->jhat.hat, (unsigned)event->jhat.value);
            state.events_logged++;
        }
        break;
    case SDL_JOYAXISMOTION:
        log_axis(&event->jaxis);
        break;
    case SDL_CONTROLLERBUTTONDOWN:
        (void)fprintf(stderr, MODULE ": controller %d button %s\n", (int)event->cbutton.which,
                      SDL_GameControllerGetStringForButton((SDL_GameControllerButton)event->cbutton.button));
        state.events_logged++;
        break;
    default:
        break;
    }
    if (state.events_logged == DEVICE_REPORT_MAX_EVENTS)
        (void)fprintf(stderr, MODULE ": %u presses logged; no more\n", DEVICE_REPORT_MAX_EVENTS);
}

void device_report_shutdown(void)
{
    for (int slot = 0; slot < DEVICE_REPORT_MAX_JOYSTICKS; slot++) {
        if (state.unmapped[slot] != NULL)
            SDL_JoystickClose(state.unmapped[slot]);
        state.unmapped[slot] = NULL;
    }
    state.on = false;
}
