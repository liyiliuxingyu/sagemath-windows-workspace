/* test_givaro.cpp -- minimal MSVC acceptance test for the Givaro port.
 *
 * Exercises
 *   - Givaro::Integer        (arbitrary precision integers over GMP): + - * / gcd pow
 *   - Givaro::ZRing<Integer> (unparametric integer ring interface)
 *   - Givaro::Modular<Integer> (Z/pZ: add sub mul div inv)
 */
#include <givaro/givinteger.h>
#include <givaro/zring.h>
#include <givaro/modular.h>

#include <cstdio>
#include <string>

using namespace Givaro;

static int failures = 0;
static void check(bool ok, const char* what)
{
    std::printf("%s : %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok) ++failures;
}

int main()
{
    /* ---------------- Givaro::Integer ---------------- */
    Integer a(123456789), b(987654321);
    check(a + b == Integer(1111111110), "Integer add");
    check(b - a == Integer(864197532), "Integer sub");
    check(a * b == Integer("121932631112635269"), "Integer mul");

    Integer q = b / a;
    Integer r = b - q * a;
    check(q == Integer(8) && r == Integer(9), "Integer div/mod");

    check(gcd(a, b) == Integer(9), "Integer gcd");
    check(pow(Integer(2), (uint64_t)100) ==
              Integer("1267650600228229401496703205376"), "Integer pow");

    Integer big("123456789012345678901234567890");
    std::string s = (std::string)big;
    check(s == "123456789012345678901234567890", "Integer <-> string conversion");

    /* ---------------- ZRing<Integer> ---------------- */
    ZRing<Integer> Z;
    ZRing<Integer>::Element za, zb, zc;
    Z.init(za, 17);
    Z.init(zb, 5);
    Z.mul(zc, za, zb);
    check(zc == Integer(85), "ZRing mul");
    Z.add(zc, za, zb);
    check(zc == Integer(22), "ZRing add");

    /* ---------------- Modular<Integer> = Z/pZ ---------------- */
    Modular<Integer> F(1000000007u);
    typedef Modular<Integer>::Element E;
    E x, y, z, w;
    F.init(x, Integer(123456));
    F.init(y, Integer(654321));

    F.add(z, x, y);
    F.sub(w, z, y);
    check(F.areEqual(w, x), "Modular add/sub");

    F.mul(z, x, y);
    F.inv(w, x);
    F.mul(z, z, w);
    check(F.areEqual(z, y), "Modular mul/inv");

    F.init(w, Integer(999));
    F.mul(z, x, w);
    F.div(z, z, w);
    check(F.areEqual(z, x), "Modular div");

    std::printf(failures == 0 ? "ALL TESTS PASSED\n" : "%d TEST(S) FAILED\n", failures);
    return failures == 0 ? 0 : 1;
}
