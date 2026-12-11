#ifndef _LINBOX_CONFIG_H
#define _LINBOX_CONFIG_H 1

/* Native Windows (MSVC ABI) configuration adapted for the Sage port. */

/* C++11 */
#define __LINBOX_HAVE_CXX11 1

/* endianness */
#define __LINBOX_HAVE_LITTLE_ENDIAN 1

/* int128 supported by clang-cl and MSVC 2019+ */
#define __LINBOX_HAVE_INT128 1

/* standard headers available in MSVC */
#define __LINBOX_HAVE_FLOAT_H 1
#define __LINBOX_HAVE_INTTYPES_H 1
#define __LINBOX_HAVE_LIMITS_H 1
#define __LINBOX_HAVE_MEMORY_H 1
#define __LINBOX_HAVE_STDDEF_H 1
#define __LINBOX_HAVE_STDINT_H 1
#define __LINBOX_HAVE_STDLIB_H 1
#define __LINBOX_HAVE_STRING_H 1
#define __LINBOX_HAVE_SYS_STAT_H 1
#define __LINBOX_HAVE_SYS_TYPES_H 1

/* external libraries: FLINT, MPFR, NTL are provided by Sage's environment */
#define __LINBOX_HAVE_FLINT 1
#define __LINBOX_HAVE_MPFR 1
#define __LINBOX_HAVE_NTL 1

/* not available / not used on this native build */
/* #undef __LINBOX_HAVE_BIG_ENDIAN */
/* #undef __LINBOX_HAVE_DLFCN_H */
/* #undef __LINBOX_HAVE_FPLLL */
/* #undef __LINBOX_HAVE_GHOSTSCRIPT */
/* #undef __LINBOX_HAVE_GNUPLOT */
/* #undef __LINBOX_HAVE_IML */
/* #undef __LINBOX_HAVE_LAPACK */
/* #undef __LINBOX_HAVE_MAPLE */
/* #undef __LINBOX_HAVE_MPI */
/* #undef __LINBOX_HAVE_OCL */
/* #undef __LINBOX_HAVE_PTHREAD_H */
/* #undef __LINBOX_HAVE_SACLIB */
/* #undef __LINBOX_HAVE_STRINGS_H */
/* #undef __LINBOX_HAVE_SYS_TIME_H */
/* #undef __LINBOX_HAVE_TINYXML2 */
/* #undef __LINBOX_HAVE_UNISTD_H */
/* #undef __LINBOX_DEBUG */

/* avoid requesting GNU-only checks */
#define __LINBOX_HAVE_OPENMP 0

/* LinBox 1.7 / Givaro / FFLAS versions */
#ifndef __LINBOX_HAVE_GIVARO
#define __LINBOX_HAVE_GIVARO 1

/* sizes on Windows (LLP64): long is 4 bytes, size_t 8 */
#define __LINBOX_SIZEOF_CHAR 1
#define __LINBOX_SIZEOF_SHORT 2
#define __LINBOX_SIZEOF_INT 4
#define __LINBOX_SIZEOF_LONG 4
#define __LINBOX_SIZEOF_LONG_LONG 8
#define __LINBOX_SIZEOF___INT64_T 8
#define __LINBOX_SIZEOF_SIZE_T 8
#define __LINBOX_SIZEOF_VOID_P 8

#define __LINBOX_VERSION "1.7.0"
#define __LINBOX_PACKAGE_VERSION "1.7.0"
#define __LINBOX_PACKAGE_STRING "LinBox 1.7.0"

#endif

#endif
