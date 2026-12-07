#ifndef RACE_TIMER_H
#define RACE_TIMER_H

#include <stdio.h>
#include <sys/time.h>

/* Wall-clock timers for the perf tests. INIT_TIMER(r) declares the timer
 * variables of region r in the current scope, so it is not wrapped in a
 * block; the other statement macros are do { } while(0). GET_TIMER(r) is the
 * time between the last START_TIMER and STOP_TIMER, in seconds. */
#ifdef TIMING
#define INIT_TIMER(region)\
    timeval start##region, end##region;\
    double start_tym##region = 0, end_tym##region = 0

#define START_TIMER(region)\
do {\
    gettimeofday(&start##region, NULL);\
    start_tym##region = start##region.tv_sec + start##region.tv_usec*1e-6;\
} while(0)

#define STOP_TIMER(region)\
do {\
    gettimeofday(&end##region, NULL);\
    end_tym##region = end##region.tv_sec + end##region.tv_usec*1e-6;\
} while(0)

#define PRINT_TIMER(region)\
    printf("%s : Time = %f\n", #region, GET_TIMER(region))

#define GET_TIMER(region) (end_tym##region-start_tym##region)

#else

#define INIT_TIMER(region) do { } while(0)
#define START_TIMER(region) do { } while(0)
#define STOP_TIMER(region) do { } while(0)
#define PRINT_TIMER(region) do { } while(0)
#define GET_TIMER(region) (0.0)

#endif

#endif
