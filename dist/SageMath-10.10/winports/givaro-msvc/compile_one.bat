@echo off
call "D:\sn\singular-port\env_sage_dev.bat" >nul 2>&1
set ROOT=D:\sn\winports\linalg-src\givaro-4.2.0
set INC=D:\sn\winports\givaro-msvc\include
set SHIM=D:\sn\winports\givaro-msvc\shim
cd /d D:\sn\winports\givaro-msvc
if not exist obj mkdir obj
set SRC=%~1
set OBJ=%~2
clang-cl /nologo /c /EHsc /std:c++17 /MD /O2 /W0 /bigobj ^
  /FI"%SHIM%\msvc_prelude.h" /I"%SHIM%" /I"%INC%" /I"%ROOT%" /I"%ROOT%\src\kernel" ^
  "%SRC%" /Fo:"%OBJ%" > logs\one.log 2>&1
echo EXITCODE=%ERRORLEVEL%
type logs\one.log
