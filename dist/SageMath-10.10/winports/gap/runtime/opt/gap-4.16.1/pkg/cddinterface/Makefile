#
# Makefile rules for the CddInterface package
#
KEXT_NAME = CddInterface
KEXT_SOURCES = src/CddInterface.cc

KEXT_CFLAGS = -DGMPRATIONAL -I/usr/include/cdd -I/usr/include/cddlib
KEXT_LDFLAGS = -lcddgmp -lgmp

KEXT_USE_AUTOCONF = 1

# include shared GAP package build system
GAPPATH = /opt/gap-4.16.1
include Makefile.gappkg
