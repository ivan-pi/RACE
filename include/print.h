//Taken from RACE

#ifndef RACE_PRINT_H
#define RACE_PRINT_H

#ifdef __cplusplus
#include <cstdio>
#include <cstring>
#else
#include <stdio.h>
#include <string.h>
#endif
#include "config.h"

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

#define FILE_BASERACE (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__)


/* Helpers to split a printf-style argument list into the format string and
 * the rest (from http://stackoverflow.com/a/11172679). Prefixed with RACE_
 * because this header is installed and included by RACE/interface.h. */
/* expands to the first argument */
#define RACE_PRINT_FIRST(...) RACE_PRINT_FIRST_HELPER(__VA_ARGS__, throwaway)
#define RACE_PRINT_FIRST_HELPER(first, ...) first

/*
 * if there's only one argument, expands to nothing.  if there is more
 * than one argument, expands to a comma followed by everything but
 * the first argument.  only supports up to 19 arguments but can be
 * trivially expanded.
 */
#define RACE_PRINT_REST(...) RACE_PRINT_REST_HELPER(RACE_PRINT_NUM(__VA_ARGS__), __VA_ARGS__)
#define RACE_PRINT_REST_HELPER(qty, ...) RACE_PRINT_REST_HELPER2(qty, __VA_ARGS__)
#define RACE_PRINT_REST_HELPER2(qty, ...) RACE_PRINT_REST_HELPER_##qty(__VA_ARGS__)
#define RACE_PRINT_REST_HELPER_ONE(first)
#define RACE_PRINT_REST_HELPER_TWOORMORE(first, ...) , __VA_ARGS__
#define RACE_PRINT_NUM(...) \
    RACE_PRINT_SELECT_20TH(__VA_ARGS__, TWOORMORE, TWOORMORE, TWOORMORE, TWOORMORE,\
            TWOORMORE, TWOORMORE, TWOORMORE, TWOORMORE, TWOORMORE, TWOORMORE, TWOORMORE, TWOORMORE, TWOORMORE, TWOORMORE, TWOORMORE, TWOORMORE, TWOORMORE, TWOORMORE, ONE, throwaway)
#define RACE_PRINT_SELECT_20TH(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, ...) a20


/* All printing macros are single statements: use them as RACE_PRINT(...); */
#ifdef RACE_HAVE_MPI

#define RACE_PRINT(type,color,...)\
do {\
    int logmacrome;\
    int logmacroerr = MPI_Comm_rank(MPI_COMM_WORLD,&logmacrome);\
    if (logmacroerr != MPI_SUCCESS) {\
        logmacrome = -1;\
    }\
    if (logmacrome == RACE_PRINT_RANK || -1 == RACE_PRINT_RANK) {\
        fprintf(stderr, color "[RACE] PE%d " #type " at %s() <%s:%d>: " RACE_PRINT_FIRST(__VA_ARGS__) ANSI_COLOR_RESET "\n", logmacrome, __func__, FILE_BASERACE, __LINE__ RACE_PRINT_REST(__VA_ARGS__));\
        fflush(stderr);\
    }\
} while(0)

#else

#define RACE_PRINT(type,color,...)\
do {\
    fprintf(stderr, color "[RACE] " #type " at %s() <%s:%d>: " RACE_PRINT_FIRST(__VA_ARGS__) ANSI_COLOR_RESET "\n", __func__, FILE_BASERACE, __LINE__ RACE_PRINT_REST(__VA_ARGS__));\
} while(0)

#endif


#define TIME_PRINT(...) do { if (RACE_VERBOSITY) { RACE_PRINT(TIMING,ANSI_COLOR_GREEN,__VA_ARGS__); } } while(0)


#ifdef RACE_PRINT_ONLYFIRST
    #define RACE_PRINT_ONCE_(type,color,...) do { static int race_printed_ = 0; if(!race_printed_ && RACE_VERBOSITY) { RACE_PRINT(type,color,__VA_ARGS__); race_printed_=1; } } while(0)
    #define INFO_PRINT(...) RACE_PRINT_ONCE_(INFO,ANSI_COLOR_BLUE,__VA_ARGS__)
    #define WARNING_PRINT(...) RACE_PRINT_ONCE_(WARNING,ANSI_COLOR_YELLOW,__VA_ARGS__)
    #define PERFWARNING_PRINT(...) RACE_PRINT_ONCE_(PERFWARNING,ANSI_COLOR_MAGENTA,__VA_ARGS__)
    #define ERROR_PRINT(...) RACE_PRINT_ONCE_(ERROR,ANSI_COLOR_RED,__VA_ARGS__)
#else
    #define INFO_PRINT(...) do { if (RACE_VERBOSITY) { RACE_PRINT(INFO,ANSI_COLOR_BLUE,__VA_ARGS__); } } while(0)
    #define WARNING_PRINT(...) do { if (RACE_VERBOSITY) { RACE_PRINT(WARNING,ANSI_COLOR_YELLOW,__VA_ARGS__); } } while(0)
    #define PERFWARNING_PRINT(...) do { if (RACE_VERBOSITY) { RACE_PRINT(PERFWARNING,ANSI_COLOR_MAGENTA,__VA_ARGS__); } } while(0)
    #define ERROR_PRINT(...) do { if (RACE_VERBOSITY) { RACE_PRINT(ERROR,ANSI_COLOR_RED,__VA_ARGS__); } } while(0)
#endif

#endif
