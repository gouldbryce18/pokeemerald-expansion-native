/*
 * perf.h: the --perf report of how long each frame's work takes and how much
 * memory the game holds (the handheld's limits, CLAUDE.md H8).
 */
#ifndef PLATFORM_PERF_H
#define PLATFORM_PERF_H

/* Starts the report (--perf); without it the other functions do nothing. */
void perf_init(void);

/* Around the frame pacer's wait (frame.c): the work of a frame is the time
 * from the end of one wait to the start of the next. */
void perf_frame_work_done(void);
void perf_frame_wait_done(void);

void perf_shutdown(void);

#endif /* PLATFORM_PERF_H */
