#ifndef _FFLAS_FFPACK_CONFIG_H
#define _FFLAS_FFPACK_CONFIG_H 1

/* native Windows (MSVC/clang-cl) configuration, adapted from the
   autotools-generated config.h of FFLAS-FFPACK 2.5.0. */

/* Define whether to compile in DEBUG mode */
/* #undef __FFLASFFPACK_DEBUG */

/* endianness */
#define __FFLASFFPACK_HAVE_LITTLE_ENDIAN 1

/* BLAS/LAPACK are not used in this native build */
/* #undef __FFLASFFPACK_HAVE_BLAS */
/* #undef __FFLASFFPACK_HAVE_CBLAS */
/* #undef __FFLASFFPACK_HAVE_CLAPACK */
/* #undef __FFLASFFPACK_HAVE_LAPACK */
/* #undef __FFLASFFPACK_HAVE_MKL */

/* C++11 */
#define __FFLASFFPACK_HAVE_CXX11 1

/* int128: provided by clang-cl / cl >= 2019 */
#if defined(_MSC_VER) || defined(__clang__)
#define __FFLASFFPACK_HAVE_INT128 1
#else
/* #undef __FFLASFFPACK_HAVE_INT128 */
#endif

/* standard headers */
#define __FFLASFFPACK_HAVE_INTTYPES_H 1
#define __FFLASFFPACK_HAVE_LIMITS_H 1
#define __FFLASFFPACK_HAVE_MEMORY_H 1
#define __FFLASFFPACK_HAVE_STDDEF_H 1
#define __FFLASFFPACK_HAVE_STDINT_H 1
#define __FFLASFFPACK_HAVE_STDLIB_H 1
#define __FFLASFFPACK_HAVE_STRING_H 1
#define __FFLASFFPACK_HAVE_FLOAT_H 1
#define __FFLASFFPACK_HAVE_INTTYPES_H 1
/* pthreads are not used */
/* #undef __FFLASFFPACK_HAVE_PTHREAD_H */

#endif
