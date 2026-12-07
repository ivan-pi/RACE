#ifndef RACE_TIMER_H
#define RACE_TIMER_H

#include <stdio.h>
#include <sys/time.h>

/* Wall-clock timers for the examples. INIT_TIMER(r) declares the timer
 * variables of region r in the current scope, so it is not wrapped in a
 * block; the other statement macros are do { } while(0). PAUSE_TIMER adds the
 * time since START_TIMER to the region's total, STOP_TIMER also resets the
 * running sum, and GET_TIMER(r) is the accumulated time in seconds. */
#ifdef TIMING
#define INIT_TIMER(region)\
    timeval start##region, end##region;\
    double start_tym##region = 0, end_tym##region = 0, exec_tym##region = 0, prevExec_tym##region = 0

#define START_TIMER(region)\
do {\
    gettimeofday(&start##region, NULL);\
    start_tym##region = start##region.tv_sec + start##region.tv_usec*1e-6;\
} while(0)

#define PAUSE_TIMER(region)\
do {\
    gettimeofday(&end##region, NULL);\
    end_tym##region = end##region.tv_sec + end##region.tv_usec*1e-6;\
    exec_tym##region = prevExec_tym##region + (end_tym##region - start_tym##region);\
    prevExec_tym##region = exec_tym##region;\
} while(0)

#define STOP_TIMER(region)\
do {\
    PAUSE_TIMER(region);\
    prevExec_tym##region = 0;\
} while(0)

#define PRINT_TIMER(region)\
    printf("%s : Time = %f\n", #region, GET_TIMER(region))

#define GET_TIMER(region) (exec_tym##region)

#else

#define INIT_TIMER(region) do { } while(0)
#define START_TIMER(region) do { } while(0)
#define PAUSE_TIMER(region) do { } while(0)
#define STOP_TIMER(region) do { } while(0)
#define PRINT_TIMER(region) do { } while(0)
#define GET_TIMER(region) (0.0)

#endif

#endif
