/*
 * =======================================================================================
 *
 *      Filename:  cpu_relax.h
 *
 *      Description:  Spin-wait helpers: a portable pause hint (x86 PAUSE,
 *                    Arm YIELD) and acquire/release accesses for the
 *                    counters that threads spin on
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

/* The lock counters are incremented with `omp atomic seq_cst` after a thread
 * has written its rows and read with an acquire load before a thread reads
 * them. Plain volatile reads and relaxed atomics (the OpenMP >= 5.0 default
 * for `omp atomic`) are enough on x86, whose stores are seen in program
 * order, but not on Arm or POWER. On x86 both macros compile to plain moves. */
#define RACE_LOAD_ACQUIRE(_x_) __atomic_load_n(&(_x_), __ATOMIC_ACQUIRE)
#define RACE_STORE_RELEASE(_x_, _v_) __atomic_store_n(&(_x_), (_v_), __ATOMIC_RELEASE)

#endif
