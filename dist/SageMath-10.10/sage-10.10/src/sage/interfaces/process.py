"""
Utilities for subprocess management.

[local native-Windows patch] Pure-Python fallback for process.pyx.

The Cython implementation uses POSIX fork/pselect via cysignals.pselect and
posix.unistd and is skipped on Windows in sage/interfaces/meson.build.
This file provides the public API used by the rest of Sage: the terminate
context manager and ContainChildren (a no-op on Windows because there is no
fork).
"""

import contextlib
import errno
import signal
import time

if hasattr(signal, "SIGKILL"):
    _DEFAULT_SIGNALS = [signal.SIGTERM, signal.SIGKILL]
else:  # Windows: SIGKILL is not defined
    _DEFAULT_SIGNALS = [signal.SIGTERM]

_ESRCH = getattr(errno, "ESRCH", None)


class ContainChildren:
    """
    Context manager ensuring that forked child processes do not escape.

    No-op on Windows because there is no fork.
    """

    def __init__(self, exitcode=0, exceptcode=1, silent=False):
        self.exitcode = exitcode
        self.exceptcode = exceptcode
        self.silent = silent

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        return False


@contextlib.contextmanager
def terminate(sp, interval=1, signals=None):
    """
    Terminate or kill the given subprocess.Popen when it is no longer
    needed, in case the process does not end on its own.

    Before sending signals, the standard I/O pipes are closed, which might
    cause the application to quit by itself.
    """
    if signals is None:
        signals = list(_DEFAULT_SIGNALS)
    try:
        yield sp
    finally:
        if sp.poll() is not None:
            return
        for stream in (sp.stdin, sp.stdout, sp.stderr):
            try:
                if stream is not None:
                    stream.close()
            except Exception:
                pass
        for sig in signals:
            time.sleep(interval)
            if sp.poll() is not None:
                return
            try:
                sp.send_signal(sig)
            except OSError as exc:
                if _ESRCH is not None and exc.errno == _ESRCH:
                    return
            if sp.poll() is not None:
                return
        try:
            if sp.poll() is None:
                sp.kill()
        except OSError:
            pass
        try:
            sp.wait(timeout=interval)
        except Exception:
            pass
