@echo off
set G=D:\sn\winports\gap-msvc\include
echo ##### sys\time.h #####
type "%G%\sys\time.h"
echo ##### unistd.h (first 80) #####
powershell -NoProfile -Command "Get-Content '%G%\unistd.h' -TotalCount 80"
echo ##### gettimeofday usage in givaro #####
cd /d D:\sn\winports\linalg-src\givaro-4.2.0
findstr /s /n /c:"gettimeofday" /c:"sys/time.h" /c:"unistd.h" /c:"pthread" src\kernel\*.h src\kernel\*\*.h src\kernel\*\*.C src\library\*.h src\library\*\*.h src\library\*\*.C > "%TEMP%\g5.txt"
type "%TEMP%\g5.txt"
