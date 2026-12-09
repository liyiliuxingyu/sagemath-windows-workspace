"""Minimal pure-Python stub for the NTL error callback module.

This stub is used by the experimental native-Windows build when NTL itself is
disabled (there is no usable NTL build for MSVC in this environment).
"""


class NTLError(Exception):
    pass


def setup_NTL_error_callback(*args, **kwargs):
    return None
