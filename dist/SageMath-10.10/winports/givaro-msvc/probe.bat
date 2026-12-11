@echo off
call "D:\sn\singular-port\env_sage_dev.bat" >nul 2>&1
echo === clang-cl ===
where clang-cl
clang-cl --version
echo === cl ===
where cl
echo === link ===
where link
echo === gmp.h ===
if exist "%CONDA_PREFIX%\Library\include\gmp.h" (echo GMP_HEADER_OK) else (echo GMP_HEADER_MISSING)
dir /b "%CONDA_PREFIX%\Library\include\gmp*.h"
echo === gmp libs ===
dir /b "%CONDA_PREFIX%\Library\lib\*gmp*"
echo === ntl ===
dir /b "%CONDA_PREFIX%\Library\include\NTL" 2>nul | findstr /i "ZZ.h" 
dir /b "%CONDA_PREFIX%\Library\lib\*ntl*" 2>nul
echo === flint ===
dir /b "%CONDA_PREFIX%\Library\include\flint\flint.h" 2>nul
dir /b "%CONDA_PREFIX%\Library\lib\*flint*" 2>nul
echo === clang include dirs ===
dir /b "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\bin\clang-cl.exe" 2>nul
