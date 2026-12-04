/*
 * device_report.h: --device-report, what a new device offers the game, for
 * bringing the game up on the handheld (docs/BUILDING.md, "The handheld
 * package").
 */
#ifndef PLATFORM_DEVICE_REPORT_H
#define PLATFORM_DEVICE_REPORT_H

union SDL_Event;

/* Prints SDL's versions, drivers, display and every joystick to stderr, and
 * opens each joystick that SDL does not take for a game controller, so its
 * presses can be logged. Without --device-report it is not called. */
int device_report_init(void);

/* Logs a key press or an unmapped joystick's button, hat or axis, up to
 * DEVICE_REPORT_MAX_EVENTS lines; nothing before device_report_init. */
void device_report_handle_event(const union SDL_Event *event);

void device_report_shutdown(void);

#endif /* PLATFORM_DEVICE_REPORT_H */
