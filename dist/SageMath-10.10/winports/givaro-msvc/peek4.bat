@echo off
set ROOT=D:\sn\winports\linalg-src\givaro-4.2.0
cd /d %ROOT%
echo ##### relative includes in headers #####
findstr /s /c:"#include \"" src\kernel\*.h src\kernel\*\*.h src\library\*.h src\library\*\*.h > "%TEMP%\g3.txt"
type "%TEMP%\g3.txt"
