@echo off
call "D:\sn\singular-port\env_sage_dev.bat" >nul 2>&1
cd /d D:\sn\winports\givaro-msvc
clang-cl /nologo /EHsc /std:c++17 /MD /O2 t128.cpp /Fe:t128.exe > test128.log 2>&1
echo exit=%ERRORLEVEL%
type test128.log
t128.exe
