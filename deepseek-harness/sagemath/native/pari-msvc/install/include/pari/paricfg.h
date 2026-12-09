/* PARI configuration for MSVC x64 (local Windows port) */
#ifndef __PARICFG_H__
#define __PARICFG_H__
#define GPHELP "gphelp"
#define GPDATADIR "."
#define SHELL_Q '"'
#define PARIVERSION "GP/PARI CALCULATOR Version 2.17.3 (released)"
#define PARIINFO "amd64 running Windows (MSVC x64 port)"
#define PARI_VERSION_CODE 135427
#define PARI_VERSION(a,b,c) (((a) << 16) + ((b) << 8) + (c))
#define PARI_VERSION_SHIFT 8
#define PARI_VCSVERSION ""
#define PARI_MT_ENGINE "single"
#define PARI_DOUBLE_FORMAT -
#define LONG_IS_64BIT
#define HAS_EXP2
#define HAS_LOG2
#define HAS_RINT
#define HAS_ISATTY
#define HAS_GETENV
#define HAS_SYSTEM
#define HAS_STRFTIME
#define USE_FTIME 1
#endif
