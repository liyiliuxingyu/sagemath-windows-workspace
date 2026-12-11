@echo off
call "D:\sn\singular-port\env_sage_dev.bat" >nul 2>&1
set INC=%CONDA_PREFIX%\Library\include
set OUT=D:\sn\winports\givaro-msvc\include
if not exist "%INC%\gmp.h" goto :err
copy /y "%INC%\gmp.h" "%OUT%\gmp.h" >nul
copy /y "%INC%\gmpxx.h" "%OUT%\gmpxx.h" >nul
powershell -NoProfile -Command "(Get-Content '%OUT%\gmp.h' -Raw) -replace '#define __GMP_LIBGMP_DLL  1', '#define __GMP_LIBGMP_DLL  0' | Set-Content '%OUT%\gmp.h' -NoNewline"
findstr /n /c:"__GMP_LIBGMP_DLL " "%OUT%\gmp.h"
echo ##### gmpxx __imp_ refs #####
dumpbin /symbols "%CONDA_PREFIX%\Library\lib\gmpxx.lib" > "%TEMP%\gxs2.txt" 2>&1
findstr /c:"__imp_" "%TEMP%\gxs2.txt" | find /c /v ""
echo ##### gmp.lib __imp_ defs #####
dumpbin /symbols "%CONDA_PREFIX%\Library\lib\gmp.lib" > "%TEMP%\ggs.txt" 2>&1
findstr /c:"__imp_" "%TEMP%\ggs.txt" | find /c /v ""
exit /b 0
:err
echo GMP_H_NOT_FOUND
