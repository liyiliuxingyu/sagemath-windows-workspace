"""SageMath native-Windows experimental REPL.

This launcher is part of an experimental *native* Windows build of SageMath
10.10 (MSVC 2019, no WSL/Cygwin/MSYS2).  It uses a curated subset of the Sage
namespace because several optional components (PARI, GAP, Maxima, Singular
full distribution, NTL, LinBox, ...) have no native Windows build.

Usage:
    python sage_native.py                 interactive REPL
    python sage_native.py -c "CODE"      evaluate code
    python sage_native.py FILE.sage      run a file
"""
import sys
import os
import traceback


BANNER = r"""
  ================================================================
   SageMath 10.10  -  Native Windows build (experimental)
   Built locally with MSVC 2019 + conda-forge + FLINT + mpfi
  ----------------------------------------------------------------
   Working : integers/rationals/reals, symbolic expressions and
             derivatives, matrices, finite fields, integer
             factorization, combinatorics, list_plot, basic graphs
   Missing : PARI/GP, GAP, Maxima, full Singular, NTL, LinBox, ...
             (no native Windows builds available upstream)
   Type exit or Ctrl-D to quit.  Docs: ..\\docs\\README-native.txt
  ================================================================
"""


def make_namespace():
    import sage.all as sa
    ns = {}
    for name in dir(sa):
        if not name.startswith("_"):
            ns[name] = getattr(sa, name)
    ns["__name__"] = "__main__"
    ns["__builtins__"] = __builtins__
    return ns


def execute(source, ns):
    from sage.repl.preparse import preparse
    code = preparse(source)
    exec(compile(code, "<sage-native>", "exec"), ns)


def interactive(ns):
    print(BANNER)
    buffer = []
    prompt = "sage: "
    while True:
        try:
            line = input(prompt if not buffer else "....: ")
        except EOFError:
            print()
            break
        except KeyboardInterrupt:
            print()
            buffer = []
            prompt = "sage: "
            continue
        if not buffer and line.strip() in ("exit", "quit"):
            break
        if not buffer and line.startswith("%"):
            continue
        buffer.append(line)
        source = "\n".join(buffer)
        try:
            code = compile(source, "<sage-native>", "exec")
        except SyntaxError as e:
            if e.msg and ("unexpected EOF" in e.msg or "was never closed" in e.msg):
                continue
            buffer = []
            prompt = "sage: "
            traceback.print_exc()
            continue
        buffer = []
        prompt = "sage: "
        try:
            from sage.repl.preparse import preparse
            exec(compile(preparse(source), "<sage-native>", "single"), ns)
        except KeyboardInterrupt:
            print("KeyboardInterrupt")
        except SystemExit:
            break
        except BaseException:
            traceback.print_exc()


def main(argv):
    ns = make_namespace()
    if len(argv) >= 3 and argv[1] in ("-c", "--command"):
        try:
            execute(argv[2], ns)
        except BaseException:
            traceback.print_exc()
            return 1
        return 0
    if len(argv) >= 2 and not argv[1].startswith("-"):
        filename = argv[1]
        with open(filename, "r", encoding="utf-8") as f:
            source = f.read()
        try:
            execute(source, ns)
        except BaseException:
            traceback.print_exc()
            return 1
        return 0
    interactive(ns)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
