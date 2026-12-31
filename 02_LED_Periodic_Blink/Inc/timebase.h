/*
 * The time module is an abstraction for the clock of the system to offer an
 * interface to manage periodic tasks, timeouts, delays, etc.
 */


#ifndef TIMEBASE_H_
#define TIMEBASE_H_

#include <stdbool.h>
#include <stdint.h>


typedef struct {
    uint32_t start;
    uint32_t length;
} timer_t;

typedef enum {
    SYS_CLOCK_NONE,
    SYS_CLOCK_HSI,
    SYS_CLOCK_HSE
} sys_clock_t;

void timebase_init(const sys_clock_t sys_clock);

uint32_t get_current_time_ms();

void timer_start(timer_t *timer, const uint32_t length);

void set_system_clock_source(
    const uint32_t source,
    const uint32_t ready_flag,
    const uint32_t sw_flag,
    const uint32_t selected_flag);

void set_hse_system_clock_source();

void set_hsi_system_clock_source();

bool timer_expired(const timer_t *timer);


#endif /* TIMEBASE_H_ */
