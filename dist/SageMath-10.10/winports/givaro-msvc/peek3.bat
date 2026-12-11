@echo off
set ROOT=D:\sn\winports\linalg-src\givaro-4.2.0
cd /d %ROOT%
echo ##### givconfig.h 1-90 #####
powershell -NoProfile -Command "Get-Content 'src\kernel\system\givconfig.h' -TotalCount 90"
echo ##### gmp++.h 1-60 #####
powershell -NoProfile -Command "Get-Content 'src\kernel\gmp++\gmp++.h' -TotalCount 60"
echo ##### grep include patterns #####
findstr /s /c:"#include <givaro" src\kernel\*.h src\kernel\*\*.h > "%TEMP%\g2.txt"
powershell -NoProfile -Command "Get-Content $env:TEMP\g2.txt -TotalCount 40"
