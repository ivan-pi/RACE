/*
 * =======================================================================================
 *
 *      Filename:  cpu_relax.h
 *
 *      Description:  Portable spin-wait hint (x86 PAUSE, Arm YIELD)
 *
 *      This file is part of RACE and is distributed under the same license.
 *
 * =======================================================================================
 */

#ifndef RACE_CPU_RELAX_H
#define RACE_CPU_RELAX_H

#if defined(__x86_64__) || defined(__i386__) || defined(_M_X64) || defined(_M_IX86)
#include <emmintrin.h>
#define RACE_CPU_RELAX() _mm_pause()
#elif defined(__aarch64__) || defined(__arm__)
#define RACE_CPU_RELAX() __asm__ __volatile__("yield" ::: "memory")
#elif defined(__powerpc__) || defined(__powerpc64__)
#define RACE_CPU_RELAX() __asm__ __volatile__("or 27,27,27" ::: "memory")
#else
#define RACE_CPU_RELAX() do { } while(0)
#endif

#endif
