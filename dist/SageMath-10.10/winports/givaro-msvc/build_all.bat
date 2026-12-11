@echo off
call "D:\sn\singular-port\env_sage_dev.bat" >nul 2>&1
setlocal enabledelayedexpansion
set ROOT=D:\sn\winports\linalg-src\givaro-4.2.0
set OUT=D:\sn\winports\givaro-msvc
set INC=%OUT%\include
set SHIM=%OUT%\shim
cd /d "%OUT%"
if not exist obj mkdir obj
if not exist logs mkdir logs
del /q obj\*.obj >nul 2>&1
del /q logs\status.txt >nul 2>&1
del /q logs\build_all.log >nul 2>&1
del /q givaro.lib >nul 2>&1
set /a N=0
set /a OKN=0
set /a FAILN=0
rem NOTE: gmp++_int.C is a "unity" file used only when GIVARO_INLINE_ALL is
rem enabled (see src/kernel/gmp++/Makefile.am); it #includes all other
rem gmp++ .C files, so it must NOT be built as a separate translation unit.
for /f "delims=" %%f in ('dir /s /b "%ROOT%\src\*.C"') do (
  if /i not "%%~nxf"=="gmp++_int.C" (
    set /a N+=1
    call :compile "%%f" !N!
  )
)
set /a N+=1
call :compile "%OUT%\src_shim\posixshim.cpp" %N%
echo === TOTAL ok=!OKN! fail=!FAILN! ===>> logs\status.txt
echo === TOTAL ok=!OKN! fail=!FAILN! ===
echo ---- failures ----
findstr /b "FAIL" logs\status.txt
exit /b 0

:compile
set SRC=%~1
set IDX=%~2
set OBJ=obj\g%IDX%.obj
echo [%IDX%] %SRC%>> logs\status.txt
clang-cl /nologo /c /EHsc /std:c++17 /MD /O2 /W0 /bigobj /D_CRT_SECURE_NO_WARNINGS /D_CRT_NONSTDC_NO_WARNINGS /DNOMINMAX /D_USE_MATH_DEFINES /D__GIVARO_GMP_NO_CXX ^
  /FI"%SHIM%\msvc_prelude.h" /I"%SHIM%" /I"%INC%" /I"%ROOT%" /I"%ROOT%\src\kernel" ^
  "%SRC%" /Fo:"%OBJ%" >> logs\build_all.log 2>&1
if errorlevel 1 (
  set /a FAILN+=1
  echo FAIL %IDX% %SRC%>> logs\status.txt
) else (
  set /a OKN+=1
  echo OK   %IDX% %SRC%>> logs\status.txt
)
exit /b 0
