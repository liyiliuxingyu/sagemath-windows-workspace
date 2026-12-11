@echo off
call "D:\sn\singular-port\env_sage_dev.bat" >nul 2>&1
set INC=%CONDA_PREFIX%\Library\include
set LIB=%CONDA_PREFIX%\Library\lib
echo ##### gmp.h includes (first 40) #####
findstr /n /c:"#include" "%INC%\gmp.h" > "%TEMP%\gh.txt"
powershell -NoProfile -Command "Get-Content $env:TEMP\gh.txt -TotalCount 12"
echo ##### gmpxx.lib members #####
lib /list "%LIB%\gmpxx.lib" > "%TEMP%\gx.txt" 2>&1
powershell -NoProfile -Command "Get-Content $env:TEMP\gx.txt -TotalCount 10"
echo ##### gmp.lib members #####
lib /list "%LIB%\gmp.lib" > "%TEMP%\gg.txt" 2>&1
powershell -NoProfile -Command "Get-Content $env:TEMP\gg.txt -TotalCount 6"
echo ##### does dll export C++ stream op? #####
dumpbin /exports "%CONDA_PREFIX%\Library\bin\libgmp-10.dll" > "%TEMP%\gde.txt" 2>&1
findstr /c:"mpz_struct" "%TEMP%\gde.txt"
echo ##### gmpxx.lib symbols for ostream mpz #####
dumpbin /symbols "%LIB%\gmpxx.lib" > "%TEMP%\gxs.txt" 2>&1
findstr /c:"mpz_struct" "%TEMP%\gxs.txt" | findstr /c:"operator" | findstr /c:"<<" 
