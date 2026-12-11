from pathlib import Path

import sage

VERSION = "1.2.3"

# The path to the standalone maxima executable.
MAXIMA = ""

# Set this to the empty string if your ECL can load maxima without
# further prodding.
MAXIMA_FAS = ""
MAXIMA_PREFIX = ""

# Set this to the empty string if your ECL can load Kenzo without further prodding.
KENZO_FAS = ""

NTL_INCDIR = ""
NTL_LIBDIR = ""

# Path to the ecl-config script
ECL_CONFIG = ""

# Path to the nauty binaries; of the form "/path/to/" or "/path/to/nauty-" 
SAGE_NAUTY_BINS_PREFIX = ""

SAGE_ECMBIN = r"D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\bin\ecm.EXE"

# for sage_setup.setenv
SAGE_ARCHFLAGS = "unset"
SAGE_PKG_CONFIG_PATH = ""

# Used in sage.repl.ipython_kernel.install
THREEJS_DIR = "D:/Users/liyi/Documents/deepseek-harness/sagemath/native/miniforge3/envs/sage-dev/share/threejs-sage"

# OpenMP flags, if available.
OPENMP_CFLAGS = "-fopenmp"
OPENMP_CXXFLAGS = "-fopenmp"

# build-time feature flags
defer_feature_checks = 0
bliss_enabled = 1
brial_enabled = 0
coxeter3_enabled = 1
eclib_enabled = 1
libbraiding_enabled = 1
libhomfly_enabled = 1
mcqd_enabled = 1
meataxe_enabled = 1
rankwidth_enabled = 0
sirocco_enabled = 1
tdlib_enabled = 1

def is_editable_install() -> bool:
    """
    Check whether this is an editable install of Sage.

    EXAMPLES::

        sage: from sage.config import is_editable_install
        sage: is_editable_install()
        False
    """
    # This function relies on the fact that meson-python sets up a custom
    # loader for editable installs
    # Alternatively, one could use the distribution metadata as in:
    #  https://github.com/scientific-python/spin/blob/89e581c7201d0f6597ffc92c3e84894f99fc133b/spin/cmds/meson.py#L39
    return type(sage.__loader__).__module__ == "_sagemath_editable_loader"


def get_editable_root() -> tuple[Path, Path] | None:
    """
    Return the path to the Sage directory when using an editable
    install.
    Both the actual source directory and the build directory are returned, and are
    guaranteed to exist.
    If not using an editable install, or if the source/build directories do not
    exist, return None.

    EXAMPLES::

        sage: from sage.config import get_editable_root
        sage: get_editable_root() # random
        (WindowsPath('<path_to_sage>/sage'), WindowsPath('<path_to_sage>/sage/build/cp312'))
    """
    if (
        not is_editable_install()
        or r"D:\sn\sage-10.10" == ""
        or r"D:\sn\sage-10.10\build\cp312" == ""
    ):
        return None

    src = Path(r"D:\sn\sage-10.10").resolve()
    build = Path(r"D:\sn\sage-10.10\build\cp312").resolve()
    if src.is_dir() and build.is_dir():
        return src, build
    return None


def get_include_dirs() -> list[Path]:
    """
    Return a list of directories to be used as include directories
    when compiling Cython extensions that depend on Sage.

    Headers should be included with the prefix "sage/", e.g.,
    ``#include <sage/cpython/cython_metaclass.h>``.

    EXAMPLES::

        sage: from sage.config import get_include_dirs
        sage: dirs = get_include_dirs()
        sage: dirs # random
        [
            WindowsPath('<python>/site-packages'),
            WindowsPath('<path_to_sage>/src'),
            WindowsPath('<path_to_sage>/build/cp312/src'),
            WindowsPath('<python>/site-packages/numpy/core/include')
        ]
    """
    dirs: list[Path] = [Path(dir).parent for dir in sage.__path__]
    editable_root = get_editable_root()
    if editable_root is not None:
        # We return both the source and build directory,
        # because some headers are generated in the build directory.
        dirs.extend([root / "src" for root in editable_root])
    return [dir for dir in dirs if dir.is_dir()]
