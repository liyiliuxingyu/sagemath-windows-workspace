@echo off
set ROOT=D:\sn\winports\linalg-src\givaro-4.2.0
cd /d %ROOT%
echo ##### find givaro-config.h includes #####
findstr /s /n /c:"givaro-config.h" *.h *.C *.in > "%TEMP%\g1.txt"
type "%TEMP%\g1.txt"
echo ##### find givaro.h #####
dir /s /b givaro.h 2>nul
echo ##### system dir files #####
dir /b src\kernel\system
