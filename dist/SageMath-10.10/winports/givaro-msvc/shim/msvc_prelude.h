/* msvc_prelude.h -- forced-include prelude for the Givaro MSVC port.
 *
 * glibc's <sys/types.h> exports the BSD typedefs "uint" and "ulong"; the
 * Microsoft CRT does not.  Givaro headers (and a few inline files) use
 * "uint" unqualified, so it is supplied here and the header is force
 * included (/FI) into every translation unit of the port.
 */
#ifndef __GIVARO_MSVC_PRELUDE_H
#define __GIVARO_MSVC_PRELUDE_H 1

#if defined(_MSC_VER) || defined(__clang__)
typedef unsigned int uint;
typedef unsigned long ulong;
#endif

/* In __GIVARO_GMP_NO_CXX mode src/kernel/gmp++/gmp++_int_misc.C deliberately
 * skips <sstream> (see its line 24), yet Integer::operator std::string() at
 * line 431 still uses std::ostringstream.  Pull the header in here so the
 * documented "no GMP C++ streams" configuration compiles unmodified. */
#include <sstream>
#include <iostream>
#include <string>

#endif
