/*
 * =======================================================================================
 *
 *      Filename:  omp_compat.h
 *
 *      Description:  OpenMP constructs that changed between OpenMP 4.5 and 5.1
 *
 *      This file is part of RACE and is distributed under the same license.
 *
 * =======================================================================================
 */

#ifndef RACE_OMP_COMPAT_H
#define RACE_OMP_COMPAT_H

#include <omp.h>

/* OpenMP 5.0 deprecated omp_set_nested()/omp_get_nested(): nesting is
 * controlled by max-active-levels alone, which RACE sets anyway. Older
 * runtimes (e.g. Intel 2019 and earlier) also need the nested flag. */
#if defined(_OPENMP) && (_OPENMP < 201811)
#define RACE_OMP_NEEDS_SET_NESTED 1
#else
#define RACE_OMP_NEEDS_SET_NESTED 0
#endif

/* OpenMP 5.1 replaced `master` by `masked` (GCC 16 warns about `master`).
 * Compilers support `masked` before they advertise OpenMP 5.1 in _OPENMP, so
 * select it by version: GCC >= 12, LLVM clang >= 14 (also Apple clang and
 * Intel icx), but not the classic Intel compiler. Use as RACE_OMP_MASTER
 * followed by a structured block. */
#if (defined(_OPENMP) && (_OPENMP >= 202011)) || \
    (!defined(__INTEL_COMPILER) && \
     ((defined(__clang__) && (__clang_major__ >= 14)) || \
      (!defined(__clang__) && defined(__GNUC__) && (__GNUC__ >= 12))))
#define RACE_OMP_MASTER _Pragma("omp masked")
#else
#define RACE_OMP_MASTER _Pragma("omp master")
#endif

#endif
