#include <intrin.h>
#pragma once
/* [T86] Givaro prelude for Sage Cython modules.
 *
 * The standalone Givaro build (T76) used msvc_prelude.h which typedefs both
 * uint and ulong (glibc-isms).  In Sage modules PARI is also included and its
 * parigen.h already typedefs ulong (as unsigned long long), so redefining
 * ulong here would conflict.  Only provide uint; PARI provides a 64-bit
 * ulong which is compatible with Givaro's glibc assumption. */
#ifndef GIVARO_MSVC_PRELUDE_SAGE_H
#define GIVARO_MSVC_PRELUDE_SAGE_H
typedef unsigned int uint;
#include <sstream>
#endif

#if defined(__clang__) && defined(_MSC_VER)
/* clang-cl does not provide the VS2019 intrinsic _udiv128 (used by FLINT's
 * longlong.h); provide an equivalent implementation for the 128/64 division. */
typedef unsigned __int128 __sage_u128;
static inline unsigned __int64 _udiv128(unsigned __int64 high,
                                        unsigned __int64 low,
                                        unsigned __int64 divisor,
                                        unsigned __int64 *remainder)
{
    __sage_u128 n = ((__sage_u128)high << 64) | (__sage_u128)low;
    if (remainder)
        *remainder = (unsigned __int64)(n % (__sage_u128)divisor);
    return (unsigned __int64)(n / (__sage_u128)divisor);
}
#endif
