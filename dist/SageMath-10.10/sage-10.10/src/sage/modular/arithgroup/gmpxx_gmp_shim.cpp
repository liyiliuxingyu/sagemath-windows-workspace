/* [local native-Windows patch] Minimal GMP C++ (gmpxx) support for farey_symbol.
 *
 * We use MPIR's gmpxx.h header (API-compatible with GMP) but link only against
 * the GMP C library (libgmp-10.dll).  gmpxx.h classes are header-only except for
 * the stream operators and the memory-hook globals, which we provide here.
 */
#include <gmpxx.h>

#include <cstddef>
#include <cstdlib>
#include <istream>
#include <ostream>
#include <string>

extern "C" {
    void *__gmp_default_allocate(std::size_t);
    void *__gmp_default_reallocate(void *, std::size_t, std::size_t);
    void __gmp_default_free(void *, std::size_t);

    void *(*__gmp_allocate_func)(std::size_t) = __gmp_default_allocate;
    void *(*__gmp_reallocate_func)(void *, std::size_t, std::size_t) = __gmp_default_reallocate;
    void (*__gmp_free_func)(void *, std::size_t) = __gmp_default_free;
}

std::ostream& operator<<(std::ostream& os, mpz_srcptr z)
{
    std::size_t n = mpz_sizeinbase(z, 10) + 2;
    std::string s(n, '\0');
    mpz_get_str(&s[0], 10, z);
    return os << s.c_str();
}

std::ostream& operator<<(std::ostream& os, mpq_srcptr q)
{
    std::size_t n = mpz_sizeinbase(mpq_numref(q), 10)
                  + mpz_sizeinbase(mpq_denref(q), 10) + 4;
    std::string s(n, '\0');
    mpq_get_str(&s[0], 10, q);
    return os << s.c_str();
}

std::istream& operator>>(std::istream& is, mpz_ptr z)
{
    std::string s;
    is >> s;
    if (!s.empty())
        mpz_set_str(z, s.c_str(), 0);
    return is;
}

std::istream& operator>>(std::istream& is, mpq_ptr q)
{
    std::string s;
    is >> s;
    if (!s.empty())
        mpq_set_str(q, s.c_str(), 0);
    return is;
}
