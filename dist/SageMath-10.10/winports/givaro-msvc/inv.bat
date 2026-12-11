@echo off
set ROOT=D:\sn\winports\linalg-src\givaro-4.2.0
cd /d %ROOT%
echo === .C files ===
dir /s /b *.C > "%TEMP%\giv_C.txt"
type "%TEMP%\giv_C.txt"
echo === counts ===
find /c /v "" "%TEMP%\giv_C.txt"
