#!/usr/bin/env python3
"""
[local native-Windows patch] Pure-Python fallback for sagespawn.pyx.

The Cython implementation in sagespawn.pyx relies on POSIX pseudo-terminals
(ptyprocess, fork, killpg) and is therefore not built on Windows.  This module
provides the same public API on top of pexpect's pipe-based PopenSpawn, so
that "from sage.interfaces.sagespawn import SageSpawn" works on the native
Windows port.  On POSIX the Cython .so takes precedence over this file
(extension modules are imported before source modules).
"""
import os
import re
import shlex
import threading
import time

import pexpect
from pexpect.popen_spawn import PopenSpawn

from sage.interfaces.process import ContainChildren


class SagePtyProcStub:
    """Stand-in for the ptyprocess object referenced by Expect._close."""

    terminated = False
    closed = False
    fd = -1



# ---------------------------------------------------------------------------
# [local native-Windows port] pexpect-compatible ConPTY spawn.
# ---------------------------------------------------------------------------

_ANSI_RE = re.compile(
    rb"\x1b\[[0-9;?]*[ -/]*[@-~]"      # CSI sequences
    rb"|\x1b\][^\x07]*(?:\x07|$)"     # OSC sequences
    rb"|\x1b[@-_]"                     # other two-byte escapes
)


class ConPTYSpawn:
    r"""
    pexpect-spawn compatible child process backed by a ConPTY (pywinpty).

    Sage's pexpect interfaces need a pty to get interactive prompts.  On
    native Windows WindowsSpawn uses plain pipes, which makes most programs
    run in non-interactive mode and hide their prompts (for example PARI/GP
    only prints "? " when it thinks it is on a terminal).  This class runs
    the child on a Windows pseudoconsole and implements the small subset of
    the pexpect API used by Expect.
    """

    def __init__(self, command, logfile=None, timeout=None, env=None,
                 name=None, echo=False, preexec_fn=None, quit_string=None,
                 maxread=4194304, cwd=None, **kwds):
        from sage.interfaces.sagespawn import _WinPtyProcess
        if _WinPtyProcess is None:
            raise RuntimeError("ConPTY backend needs the pywinpty package")
        self.quit_string = quit_string
        self.name = name or "ConPTYSpawn"
        self.logfile = logfile
        self.timeout = timeout
        self.closed = False
        self.flag_eof = False
        self.before = b""
        self.after = b""
        self.match = None
        self._buf = b""
        self._pending = b""
        self._lock = threading.Lock()
        self._stop = False
        if isinstance(command, str):
            args = shlex.split(command, posix=False)
            args = [a[1:-1] if (len(a) > 2 and a[0] == a[-1]
                                and a[0] in ("'", '"')) else a
                    for a in args]
        else:
            args = list(command)
        if not args:
            raise ValueError("empty command")
        self._proc = _WinPtyProcess.spawn(args, cwd=cwd, env=env,
                                          dimensions=(24, 500))
        self.pid = self._proc.pid
        # os.write(child_fd, ...) compatibility: a pipe pumped into the pty.
        self._send_r, self._send_w = os.pipe()
        self.child_fd = self._send_w
        self.ptyproc = SagePtyProcStub()
        self._reader = threading.Thread(target=self._reader_loop, daemon=True)
        self._reader.start()
        self._pump = threading.Thread(target=self._pump_loop, daemon=True)
        self._pump.start()
        self.delaybeforesend = None
        self.delayafterread = None

    # -- background threads -------------------------------------------------
    def _reader_loop(self):
        while not self._stop:
            try:
                data = self._proc.read(4096)
            except EOFError:
                with self._lock:
                    self._pending += b"\x00EOF\x00"
                return
            except Exception:
                with self._lock:
                    self._pending += b"\x00EOF\x00"
                return
            if data:
                try:
                    raw = data.encode("utf-8", "replace") if isinstance(data, str) else data
                except Exception:
                    raw = b""
                if raw:
                    with self._lock:
                        self._pending += raw

    def _pump_loop(self):
        while not self._stop:
            try:
                data = os.read(self._send_r, 4096)
            except OSError:
                return
            if not data:
                return
            try:
                self._proc.write(data.decode("utf-8", "replace"))
            except Exception:
                return

    # -- helpers ------------------------------------------------------------
    def _take(self):
        with self._lock:
            chunk, self._pending = self._pending, b""
        return chunk

    def _log(self, data):
        if self.logfile is not None:
            try:
                self.logfile.write(data)
            except TypeError:
                self.logfile.write(data.decode("utf-8", "replace"))

    def _compile(self, pattern):
        if isinstance(pattern, (list, tuple)):
            return [self._compile(p) for p in pattern]
        if hasattr(pattern, "search"):
            return pattern
        if isinstance(pattern, bytes):
            return re.compile(pattern)
        return re.compile(pattern.encode("utf-8"))

    def _read_available(self, timeout):
        deadline = None
        if timeout not in (None, -1) and timeout is not False:
            deadline = time.time() + float(timeout)
        elif self.timeout not in (None, -1):
            deadline = time.time() + float(self.timeout)
        while True:
            chunk = self._take()
            if chunk:
                eof = b"\x00EOF\x00" in chunk
                chunk = chunk.replace(b"\x00EOF\x00", b"")
                with self._lock:
                    self._buf += chunk
                    self._buf = _ANSI_RE.sub(b"", self._buf)
                if eof:
                    self.flag_eof = True
                return True
            if self.flag_eof:
                return True
            if deadline is not None and time.time() > deadline:
                return False
            time.sleep(0.02)

    def expect(self, pattern, timeout=-1):
        compiled = self._compile(pattern)
        if not isinstance(compiled, list):
            compiled = [compiled]
        while True:
            for i, rx in enumerate(compiled):
                m = rx.search(self._buf)
                if m:
                    self.before = self._buf[:m.start()]
                    self.after = m.group(0)
                    self.match = m
                    self._buf = self._buf[m.end():]
                    self._log(self.before)
                    return i
            if self.flag_eof and not self._buf:
                raise pexpect.EOF("End Of File (EOF).\n" + repr(self))
            if not self._read_available(timeout):
                raise pexpect.TIMEOUT("Timeout exceeded.")

    def read_nonblocking(self, size=1, timeout=None):
        deadline = None
        if timeout not in (None, -1):
            deadline = time.time() + float(timeout)
        while len(self._buf) < size:
            if not self._read_available(timeout):
                break
            if self.flag_eof:
                break
            if deadline is not None and time.time() > deadline:
                break
        out, self._buf = self._buf[:size], self._buf[size:]
        if not out and self.flag_eof:
            raise pexpect.EOF("End Of File (EOF).")
        self._log(out)
        return out

    def readline(self, size=-1):
        while b"\n" not in self._buf:
            if not self._read_available(None):
                break
            if self.flag_eof:
                break
        try:
            idx = self._buf.index(b"\n") + 1
        except ValueError:
            idx = len(self._buf)
        if size is not None and size > 0:
            idx = min(idx, size)
        out, self._buf = self._buf[:idx], self._buf[idx:]
        return out

    def read(self, size=4096):
        return self.read_nonblocking(size=size, timeout=None)

    # -- sending ------------------------------------------------------------
    def send(self, data):
        if isinstance(data, bytes):
            data = data.decode("utf-8", "replace")
        self._proc.write(data)
        self._log(data.encode("utf-8"))

    def sendline(self, line=""):
        self.send(line + "\r\n")

    def setecho(self, state):
        pass

    # -- lifecycle ----------------------------------------------------------
    def isalive(self):
        try:
            return self._proc.isalive()
        except Exception:
            return False

    def _keep_alive(self):
        pass

    def terminate(self, force=False):
        try:
            self._proc.terminate(force)
        except Exception:
            pass

    def kill(self, sig=None):
        try:
            self._proc.terminate(True)
        except Exception:
            pass

    def wait(self):
        try:
            return self._proc.wait()
        except Exception:
            return None

    def close(self, force=True):
        if getattr(self, "closed", False):
            return
        self._stop = True
        try:
            self._proc.close(force=force)
        except Exception:
            pass
        self.closed = True
        self.child_fd = -1
        self.ptyproc.closed = True
        self.ptyproc.fd = -1


class SageSpawn(PopenSpawn):
    """pexpect.spawn replacement for the native-Windows port.

    Accepts the subset of the pexpect.spawn API that Sage uses; the child is
    connected through pipes instead of a pseudo-terminal (no echo control and
    no line-buffering semantics).
    """

    def __init__(self, command, logfile=None, timeout=None, env=None,
                 name=None, echo=False, preexec_fn=None, quit_string=None,
                 maxread=4194304, ignore_sighup=True, **kwds):
        self.quit_string = quit_string
        self._spawn_name = name or "SageSpawn"
        self.ptyproc = SagePtyProcStub()
        self.closed = False
        if isinstance(command, str):
            args = shlex.split(command, posix=False)
            args = [a[1:-1] if (len(a) > 2 and a[0] == a[-1]
                                and a[0] in ("'", '"')) else a
                    for a in args]
        else:
            args = list(command)
        if not args:
            raise ValueError("empty command")
        self._spawn_args = list(args)
        with ContainChildren(silent=True):
            super().__init__(args, timeout=timeout, maxread=maxread,
                             logfile=logfile, env=env)
        self.name = self._spawn_name
        self.child_fd = self.proc.stdin.fileno()
        self.delaybeforesend = None
        self.delayafterread = None

    def __repr__(self):
        try:
            args = " ".join(getattr(self, "_spawn_args", []))
            if self.proc.poll() is None:
                return "%s with PID %s running %s" % (self._spawn_name, self.pid, args)
            return "%s finished running %s" % (self._spawn_name, args)
        except Exception:
            return object.__repr__(self)

    def _keep_alive(self):
        pass

    def setecho(self, state):
        pass

    def isalive(self):
        return self.proc.poll() is None

    def terminate(self, force=False):
        try:
            if self.isalive():
                self.proc.kill()
        except OSError:
            pass

    def close(self, force=True):
        try:
            if self.isalive():
                self.proc.kill()
        except OSError:
            pass
        self.closed = True


#: The Cython module also exports this name.
SagePtyProcess = SagePtyProcStub


def __getattr__(name):
    raise AttributeError(name)



# ---------------------------------------------------------------------------
# [local native-Windows patch] ConPTY backend (T09).
#
# Windows has no native pty. The Windows 10 1809+ pseudoconsole (ConPTY) API
# provides an equivalent; the optional pywinpty package wraps it. When it is
# installed we can offer POSIX-like interactive behaviour for child processes.
# ---------------------------------------------------------------------------
try:  # pragma: no cover - optional dependency
    from winpty import PtyProcess as _WinPtyProcess
except Exception:  # pragma: no cover
    _WinPtyProcess = None


def conpty_available():
    r"""
    Return whether the ConPTY backend (pywinpty) is available.
    """
    return _WinPtyProcess is not None


class WindowsConPTYSpawn:
    r"""
    ConPTY-backed child process with a pty-like interface.

    Mimics the small subset of the pexpect spawn API used by Sage's
    interfaces: send, sendline, read, isalive, wait and close.
    """

    def __init__(self, command, env=None, cwd=None, dimensions=(24, 80)):
        if _WinPtyProcess is None:
            raise RuntimeError("ConPTY backend needs the pywinpty package")
        self._proc = _WinPtyProcess.spawn(command, cwd=cwd, env=env,
                                          dimensions=dimensions)
        self.closed = False
        self.exitstatus = None

    def send(self, data):
        if isinstance(data, bytes):
            data = data.decode("utf-8", "replace")
        self._proc.write(data)

    def sendline(self, line=""):
        self.send(line + "\r\n")

    def read(self, size=4096):
        return self._proc.read(size)

    def isalive(self):
        return self._proc.isalive()

    def wait(self):
        import time
        while self._proc.isalive():
            time.sleep(0.05)
        try:
            self.exitstatus = self._proc.exitstatus
        except Exception:
            self.exitstatus = None
        return self.exitstatus

    def close(self, force=True):
        if not self.closed:
            self.closed = True
            try:
                self._proc.close(force=force)
            except Exception:
                pass
