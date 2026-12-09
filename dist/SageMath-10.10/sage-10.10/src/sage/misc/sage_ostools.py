"""
Miscellaneous operating system functions.

[local native-Windows patch] Pure-Python fallback for sage_ostools.pyx.

The Cython implementation uses POSIX dup/dup2 via posix.unistd cimport and is
skipped on Windows in sage/misc/meson.build.  This file provides the same
public API using os.dup/os.dup2, which also work on Windows.
"""

import contextlib
import os


def have_program(program, path=None) -> bool:
    '''
    Return True if a program executable is found in the path given by
    path (or in PATH if path is None).
    '''
    from sage.misc.superseded import deprecation
    deprecation(32957, "have_program is deprecated; use shutil.which instead")
    if path is None:
        path = os.environ.get("PATH", "")
    for p in path.split(os.pathsep):
        try:
            if os.access(os.path.join(p, program), os.X_OK):
                return True
        except OSError:
            pass
    return False


@contextlib.contextmanager
def restore_cwd(chdir=None):
    '''
    Context manager that restores the original working directory upon exiting.
    '''
    orig_cwd = os.getcwd()
    if chdir is not None:
        os.chdir(chdir)
    try:
        yield
    finally:
        os.chdir(orig_cwd)


def _file_and_fd(x):
    '''
    If x is a file, return (x, x.fileno()).  If x is an integer, return
    (None, x).  Otherwise raise TypeError.
    '''
    try:
        fileno = x.fileno
    except AttributeError:
        try:
            fd = int(x)
        except Exception:
            raise TypeError("%s must be a Python file or an integer" % (x,))
        return None, fd
    return x, fileno()


class redirection:
    '''
    Context to implement redirection of files, analogous to the >file or
    1>&2 syntax in POSIX shells (OS level, not Python level).
    '''

    def __init__(self, source, dest, close=None):
        self.source_file, self.source_fd = _file_and_fd(source)
        self.dest_file, self.dest_fd = _file_and_fd(dest)
        if self.dest_file is None:
            if close:
                raise ValueError("close=True requires a Python destination file")
        elif close is None:
            close = True
        self.close_dest = close
        self.dup_source_fd = -1

    def _flush(self):
        for f in (self.source_file, self.dest_file):
            if f is not None:
                f.flush()

    def __enter__(self):
        if self.source_fd == -1:
            raise ValueError("invalid source file")
        if self.dest_fd == -1:
            raise ValueError("invalid destination file")
        if self.dup_source_fd != -1:
            raise ValueError("source already redirected")
        self._flush()
        dupsrc = os.dup(self.source_fd)
        try:
            os.dup2(self.dest_fd, self.source_fd)
        except OSError:
            os.close(dupsrc)
            raise
        self.dup_source_fd = dupsrc
        return self

    def __exit__(self, *args):
        try:
            self._flush()
        finally:
            os.dup2(self.dup_source_fd, self.source_fd)
            os.close(self.dup_source_fd)
            self.dup_source_fd = -1
            if self.close_dest:
                self.dest_file.close()
                self.dest_fd = -1
