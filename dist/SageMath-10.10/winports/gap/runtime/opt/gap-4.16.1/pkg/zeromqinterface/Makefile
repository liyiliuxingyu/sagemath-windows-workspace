#
# Makefile rules for the ZeroMQInterface package
#
KEXT_NAME = zeromqinterface
KEXT_SOURCES = src/zmqgap.c

KEXT_CFLAGS = 
KEXT_LDFLAGS =  -lzmq

KEXT_USE_AUTOCONF = 1

# include shared GAP package build system
GAPPATH = /opt/gap-4.16.1
include Makefile.gappkg
