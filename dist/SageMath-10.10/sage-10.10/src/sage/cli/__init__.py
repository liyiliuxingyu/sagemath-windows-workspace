import argparse
import logging
import os
import subprocess
import sys


HELP_EPILOG = """\
Compatibility commands provided by the native-Windows wrapper:
  -t, --test FILE...      run doctests (serial on Windows)
  --docbuild DOC FORMAT   build documentation (same driver as sage_docbuild)
  -sh [CMD...]            start a shell (or run CMD) with the Sage environment
  -b, --build             rebuild Sage (runs run_fullbuild.bat)
  -pip ARGS...            run pip in the Sage Python
  -i, --install PKG       install/register pure-data packages (see port notes)
  --package list          list the packages known to this Sage source tree
  --upgrade               not supported on native Windows
"""


def _sage_root():
    """Return the Sage source tree root of this (editable) installation."""
    import sage
    path = os.path.abspath(sage.__file__)
    return os.path.dirname(os.path.dirname(os.path.dirname(path)))


def _run_docbuild(argv):
    """Implement "sage --docbuild" using the sage_docbuild driver."""
    root = _sage_root()
    docdir = os.environ.get("SAGE_DOC") or os.path.join(
        root, "build", "cp312", "src", "doc")
    if not os.path.isdir(docdir):
        print("sage --docbuild: documentation directory not found:", docdir)
        return 1
    os.environ.setdefault("SAGE_DOC", docdir)
    os.environ.setdefault("SAGE_DOC_SRC", docdir)
    os.environ.setdefault("SAGE_NUM_THREADS", "1")
    os.environ.setdefault("SAGE_DOCBUILD_SKIP_SOURCES", "1")
    src = os.path.join(root, "src")
    if src not in sys.path:
        sys.path.append(src)
    from sage_docbuild import __main__ as docmain
    if os.environ.get("SAGE_DOCBUILD_SKIP_SOURCES") == "1":
        docmain.generate_doc_sources = lambda *args, **kwds: None
    sys.argv = ["sage-docbuild"] + list(argv)
    try:
        result = docmain.main()
        return 0 if result is None else int(result)
    except SystemExit as exc:
        code = exc.code
        return 0 if code in (None, 0) else (code if isinstance(code, int) else 1)


def _run_shell(argv):
    """Implement "sage -sh": shell (or run a command) with Sage environment."""
    if sys.platform == "win32":
        shell = os.environ.get("COMSPEC", "cmd.exe")
        if argv:
            return subprocess.call([shell, "/c"] + list(argv))
        return subprocess.call([shell, "/k"])
    shell = os.environ.get("SHELL", "/bin/bash")
    if argv:
        return subprocess.call([shell, "-c", " ".join(argv)])
    os.execvp(shell, [shell])


def _run_rebuild():
    """Implement "sage -b": rebuild Sage with the port build script."""
    root = _sage_root()
    default_script = os.path.join(
        os.path.dirname(root), "singular-port", "run_fullbuild.bat")
    script = os.environ.get("SAGE_REBUILD_BAT") or default_script
    if not os.path.exists(script):
        print("sage -b: rebuild script not found:", script)
        return 1
    if sys.platform == "win32":
        return subprocess.call(["cmd", "/c", script])
    return subprocess.call([script])


def _run_pip(argv):
    return subprocess.call([sys.executable, "-m", "pip"] + list(argv))


def _run_package(argv):
    root = _sage_root()
    pkgs = os.path.join(root, "build", "pkgs")
    if argv[:1] == ["list"]:
        if not os.path.isdir(pkgs):
            print("sage --package: package tree not found:", pkgs)
            return 1
        for name in sorted(os.listdir(pkgs)):
            if os.path.isdir(os.path.join(pkgs, name)):
                print(name)
        return 0
    print('sage --package: only "sage --package list" is implemented '
          'in this native-Windows port')
    return 1




# ---------------------------------------------------------------------------
# sage -i / --install (native-Windows port)
# ---------------------------------------------------------------------------
#: Pure-data packages that can be installed/registered on this port with pip
#: (they contain no compiled extension modules).
_PURE_DATA_PACKAGES = {
    "database_knotinfo",
    "database_matroids",
}

#: Where the port keeps track of the packages that sage -i registered.
_PORT_REGISTRY = r"D:\sn\winports\installed_spkgs.json"


def _load_registry():
    import json
    try:
        with open(_PORT_REGISTRY, encoding="utf-8") as f:
            return json.load(f)
    except (OSError, ValueError):
        return {}


def _save_registry(registry):
    import json
    import os
    os.makedirs(os.path.dirname(_PORT_REGISTRY), exist_ok=True)
    with open(_PORT_REGISTRY, "w", encoding="utf-8") as f:
        json.dump(registry, f, indent=2, sort_keys=True)
        f.write(chr(10))


def _run_install(rest):
    """[local native-Windows patch] Minimal sage -i implementation.

    Only pure-data packages can be installed automatically (with pip, which is
    allowed by the port policy); compiled spkg packages are not supported and
    produce a friendly message pointing at the conda_fetch.py workflow.
    """
    import datetime
    import importlib.util
    import subprocess
    import sys

    names = [a for a in rest if not a.startswith("-")]
    if not names:
        print("usage: sage -i PACKAGE [PACKAGE ...]")
        print("On this native-Windows port only pure-data packages (for example")
        print("database_knotinfo) can be installed automatically; compiled")
        print("packages must be built with MSVC (see HANDOFF.md).")
        return 1

    registry = _load_registry()
    failed = 0
    for pkg in names:
        if pkg not in _PURE_DATA_PACKAGES:
            print("sage -i %s: not supported by the native-Windows port." % pkg)
            print("  This is a compiled package (or unknown): build it with MSVC")
            print("  or fetch a prebuilt conda package with conda_fetch.py;")
            print("  see HANDOFF.md / STATUS.md for the supported packages.")
            failed += 1
            continue
        if importlib.util.find_spec(pkg) is None:
            print("sage -i %s: installing with pip ..." % pkg)
            rc = subprocess.call([sys.executable, "-m", "pip", "install", pkg])
            if rc != 0:
                print("sage -i %s: pip install failed (exit code %s)" % (pkg, rc))
                failed += 1
                continue
        registry[pkg] = {
            "installed_at": datetime.datetime.now().isoformat(timespec="seconds"),
            "method": "pip",
        }
        _save_registry(registry)
        print("sage -i %s: installed/registered (see %s)" % (pkg, _PORT_REGISTRY))
    return 0 if failed == 0 else 1

def _dispatch_compat_command(args):
    """Handle POSIX-sage-wrapper commands; return exit code or None."""
    if not args:
        return None
    cmd, rest = args[0], list(args[1:])
    if cmd in ("-t", "--test", "-bt"):
        from sage.doctest.__main__ import main as doctest_main
        if not any(a in ("-p", "--parallel", "--windows-isolated") for a in rest):
            rest = ["--serial"] + rest
        sys.argv = ["sage.doctest"] + rest
        return doctest_main()
    if cmd in ("--docbuild", "-docbuild"):
        return _run_docbuild(rest)
    if cmd in ("-sh", "--sh"):
        return _run_shell(rest)
    if cmd in ("-b", "--build"):
        return _run_rebuild()
    if cmd in ("-pip", "--pip"):
        return _run_pip(rest)
    if cmd in ("-i", "--install"):
        return _run_install(rest)
    if cmd == "--upgrade":
        print("sage --upgrade is not implemented on native Windows.")
        print("Use the port build scripts (run_fullbuild.bat) instead.")
        return 1
    if cmd == "--package":
        return _run_package(rest)
    return None


def main() -> int:
    input_args = sys.argv[1:]
    compat = _dispatch_compat_command(input_args)
    if compat is not None:
        return compat

    from sage.cli.eval_cmd import EvalCmd
    from sage.cli.version_cmd import VersionCmd
    from sage.cli.run_file_cmd import RunFileCmd
    from sage.cli.options import CliOptions
    from sage.cli.notebook_cmd import JupyterNotebookCmd

    parser = argparse.ArgumentParser(
        prog="sage",
        description="If no command is given, starts the interactive interpreter where you can enter statements and expressions, immediately execute them and see their results.",
        epilog=HELP_EPILOG,
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.add_argument(
        "-v",
        "--verbose",
        action="store_true",
        default=False,
        help="print additional information",
    )
    parser.add_argument(
        "-q",
        "--quiet",
        action="store_true",
        default=False,
        help="do not display the banner",
    )
    parser.add_argument(
        "--simple-prompt",
        action="store_true",
        default=False,
        help="use simple prompt IPython mode",
    )

    VersionCmd.extend_parser(parser)
    JupyterNotebookCmd.extend_parser(parser)
    EvalCmd.extend_parser(parser)
    RunFileCmd.extend_parser(parser)

    if not input_args:
        from sage.cli.interactive_shell_cmd import InteractiveShellCmd
        return InteractiveShellCmd(CliOptions()).run()

    args = parser.parse_args(input_args)
    options = CliOptions(**vars(args))

    logging.basicConfig(level=logging.DEBUG if options.verbose else logging.INFO)

    if args.file:
        return RunFileCmd(options).run()
    if args.command:
        return EvalCmd(options).run()
    if args.notebook:
        return JupyterNotebookCmd(options).run()
    from sage.cli.interactive_shell_cmd import InteractiveShellCmd
    return InteractiveShellCmd(options).run()
