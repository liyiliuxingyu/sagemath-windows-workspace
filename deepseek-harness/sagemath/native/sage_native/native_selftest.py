"""Self-test for the experimental native Windows build of SageMath 10.10."""
import sys

results = []


def check(label, fn):
    try:
        value = fn()
        text = str(value)
        if len(text) > 120:
            text = text[:117] + "..."
        print("PASS  %-34s %s" % (label, text))
        results.append((label, True, text))
    except BaseException as e:
        print("FAIL  %-34s %s: %s" % (label, type(e).__name__, str(e).replace(chr(10), " ")[:150]))
        results.append((label, False, str(e)))


def main():
    print("=" * 70)
    print(" SageMath 10.10 native Windows build - self test")
    print(" Python:", sys.version.split()[0])
    print("=" * 70)
    import sage
    print(" sage package:", sage.__file__)
    import sage.all as sa
    print(" sage.all curated namespace: OK")
    print("-" * 70)
    check("2 + 2 (Integer)", lambda: sa.Integer(2) + sa.Integer(2))
    check("2^100", lambda: 2 ** 100)
    check("factor(2024)", lambda: sa.factor(2024))
    check("Rational(1,3)+Rational(1,6)", lambda: sa.Rational(1, 3) + sa.Rational(1, 6))
    check("RR(2).sqrt()", lambda: sa.RR(2).sqrt())
    check("symbolic SR('x')**2 + 2*x + 1", lambda: sa.SR("x") ** 2 + 2 * sa.SR("x") + 1)
    check("diff(x^3, x)", lambda: (sa.SR("x") ** 3).diff(sa.SR("x")))
    check("matrix([[1,2],[3,4]]).det()", lambda: sa.matrix([[1, 2], [3, 4]]).det())
    check("GF(7)(3)^100", lambda: sa.GF(7)(3) ** 100)
    check("binomial(100,50)", lambda: sa.binomial(100, 50))
    check("Partitions(20).cardinality()", lambda: sa.Partitions(20).cardinality())
    check("Graph([(1,2),(2,3)]).vertices()", lambda: sa.Graph([(1, 2), (2, 3)]).vertices())
    from sage.plot.plot import list_plot
    check("list_plot(...).save()", lambda: list_plot([(0, 0), (1, 1), (2, 4)]).save("native_selftest_plot.png") or "saved native_selftest_plot.png")
    from sage.repl.preparse import preparse
    check("preparse('2^3')", lambda: preparse("2^3"))
    check("symbolic plot", lambda: sa.plot(sa.SR("x")**2, (sa.SR("x"), -1, 1)).save("native_selftest_plot2.png") or "saved native_selftest_plot2.png")
    from sage.rings.integer_ring import ZZ as _ZZ
    _R = _ZZ["x"]; _f = _R.gen()
    check("factor ZZ (x^2-1)", lambda: (_f**2 - 1).factor())
    from sage.rings.rational_field import QQ as _QQ
    _RQ = _QQ["x"]; _g = _RQ.gen()
    check("factor QQ (x^2-1)", lambda: (_g**2 - 1).factor())
    check("pi", lambda: sa.pi)
    check("I**2", lambda: sa.I ** 2)
    check("exp(1)", lambda: sa.exp(1))
    check("sqrt(-1)", lambda: sa.sqrt(-1))
    print("-" * 70)
    ok = sum(1 for _, passed, _ in results if passed)
    print("RESULT: %d/%d checks passed" % (ok, len(results)))
    print("=" * 70)
    return 0 if ok == len(results) else 1


if __name__ == "__main__":
    sys.exit(main())
