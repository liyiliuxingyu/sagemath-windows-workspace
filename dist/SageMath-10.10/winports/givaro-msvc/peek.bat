@echo off
set ROOT=D:\sn\winports\linalg-src\givaro-4.2.0
echo ##### givaro-config.h #####
type "%ROOT%\givaro-config.h"
echo ##### src\Makefile.am #####
type "%ROOT%\src\Makefile.am"
echo ##### src\kernel\Makefile.am #####
type "%ROOT%\src\kernel\Makefile.am"
echo ##### headers top #####
dir /b "%ROOT%\src\kernel"
