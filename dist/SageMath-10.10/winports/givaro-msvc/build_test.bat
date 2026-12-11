@echo off
call "D:\sn\singular-port\env_sage_dev.bat" >nul 2>&1
setlocal enabledelayedexpansion
set OUT=D:\sn\winports\givaro-msvc
cd /d "%OUT%"
clang-cl /nologo /c /EHsc /std:c++17 /MD /O2 /W0 /bigobj /D__GIVARO_GMP_NO_CXX /FI"%OUT%\shim\msvc_prelude.h" /I"%OUT%\include" /I"%OUT%\shim" test_givaro.cpp /Fo:obj\test_givaro.obj > logs\test_compile.log 2>&1
set CE=!ERRORLEVEL!
echo TEST_COMPILE_EXIT=!CE!
type logs\test_compile.log
if not "!CE!"=="0" exit /b 1
clang-cl /nologo /std:c++17 /MD /O2 obj\test_givaro.obj givaro.lib "%CONDA_PREFIX%\Library\lib\gmp.lib" /Fe:test_givaro.exe > logs\test_link.log 2>&1
set LE=!ERRORLEVEL!
echo TEST_LINK_EXIT=!LE!
type logs\test_link.log
if not "!LE!"=="0" exit /b 1
echo ---- running test ----
test_givaro.exe
set RE=!ERRORLEVEL!
echo TEST_RUN_EXIT=!RE!
