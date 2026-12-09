import os
import sys

# [local native-Windows patch] add the GAP binary directories to the DLL
# search path; libgap.dll is MinGW-built and needs the MSYS2 runtime DLLs.
_gap_dll_handles = []
if sys.platform == "win32":
    for _env in ("GAP_PREFIX", "GAP_RUNTIME_BIN"):
        _d = os.environ.get(_env)
        if _d and os.path.isdir(_d):
            try:
                _gap_dll_handles.append(os.add_dll_directory(_d))
            except OSError:
                pass
    _bin = os.path.join(os.environ.get("GAP_PREFIX", ""), "bin")
    if os.path.isdir(_bin):
        try:
            _gap_dll_handles.append(os.add_dll_directory(_bin))
        except OSError:
            pass

# [local native-Windows patch] GAP_Initialize can hit a UCRT invalid-parameter
# condition on this port; the default handler aborts the process with a
# fast-fail (0xC0000409).  Install a benign handler so that the CRT call
# returns instead of terminating the interpreter.  This is process-wide and
# only changes behaviour that would otherwise be a fatal abort.
_gap_invalid_parameter_handler = None
if sys.platform == "win32":
    try:
        import ctypes as _ctypes_gap

        _ucrt_gap = _ctypes_gap.CDLL("ucrtbase")
        _IPH = _ctypes_gap.CFUNCTYPE(None,
                                     _ctypes_gap.c_wchar_p, _ctypes_gap.c_wchar_p,
                                     _ctypes_gap.c_wchar_p, _ctypes_gap.c_uint,
                                     _ctypes_gap.c_void_p)
        _gap_invalid_parameter_handler = _IPH(lambda *args: None)
        _ucrt_gap._set_invalid_parameter_handler(_gap_invalid_parameter_handler)
    except Exception:  # pragma: no cover - diagnostics only
        import warnings
        warnings.warn("could not install the UCRT invalid-parameter handler")

# Resolve a cyclic import (libgap > [utils >] element > libgap)
import sage.libs.gap.element  # noqa: F401
