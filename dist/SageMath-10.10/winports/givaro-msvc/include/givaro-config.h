/* givaro-config.h -- MSVC/clang-cl native Windows configuration.
 *
 * Hand-written replacement for the autotools-generated givaro-config.h
 * (givaro 4.2.0).  Only the macros that Givaro itself consumes are set;
 * POSIX-only features (unistd.h, pthread.h, dlfcn.h, sys/time.h) are left
 * undefined so that the library takes its portable code paths.
 */
#ifndef _GIVARO_CONFIG_H
#define _GIVARO_CONFIG_H 1

#define __GIVARO_HAVE_CXX11 1
#define __GIVARO_HAVE_FLOAT_H 1
#define __GIVARO_HAVE_GMP 1
/* clang-cl (LLVM 19) supports __int128 on x86_64-pc-windows-msvc. */
#define __GIVARO_HAVE_INT128 1
#define __GIVARO_HAVE_INTTYPES_H 1
#define __GIVARO_HAVE_LIMITS_H 1
#define __GIVARO_HAVE_LITTLE_ENDIAN 1
#define __GIVARO_HAVE_MEMORY_H 1
#define __GIVARO_HAVE_STDDEF_H 1
#define __GIVARO_HAVE_STDINT_H 1
#define __GIVARO_HAVE_STDLIB_H 1
#define __GIVARO_HAVE_STRING_H 1
#define __GIVARO_HAVE_STRINGS_H 1
#define __GIVARO_HAVE_SYS_STAT_H 1
#define __GIVARO_HAVE_SYS_TYPES_H 1
/* Deliberately NOT defined (no POSIX headers under MSVC):
 *   __GIVARO_HAVE_DLFCN_H, __GIVARO_HAVE_PTHREAD_H, __GIVARO_HAVE_UNISTD_H,
 *   __GIVARO_HAVE_SYS_TIME_H
 */

#define __GIVARO_LT_OBJDIR ".libs/"
#define __GIVARO_PACKAGE "givaro"
#define __GIVARO_PACKAGE_BUGREPORT "http://github.com/linbox-team/givaro"
#define __GIVARO_PACKAGE_NAME "Givaro"
#define __GIVARO_PACKAGE_STRING "Givaro 4.2.0"
#define __GIVARO_PACKAGE_TARNAME "givaro"
#define __GIVARO_PACKAGE_URL "https://casys.gricad-pages.univ-grenoble-alpes.fr/givaro"
#define __GIVARO_PACKAGE_VERSION "4.2.0"

/* MSVC is LLP64: sizeof(long) == 4. */
#define __GIVARO_SIZEOF_CHAR 1
#define __GIVARO_SIZEOF_INT 4
#define __GIVARO_SIZEOF_LONG 4
#define __GIVARO_SIZEOF_LONG_LONG 8
#define __GIVARO_SIZEOF_SHORT 2
#define __GIVARO_SIZEOF___INT64_T 8

#define __GIVARO_STDC_HEADERS 1
#define __GIVARO_VERSION "4.2.0"

#endif
