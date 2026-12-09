@echo off
setlocal
echo ===== Sage native Windows build =====
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
if errorlevel 1 (echo VCVARS FAILED & exit /b 2)
set "CONDARC=D:\Users\liyi\Documents\deepseek-harness\sagemath\native\condarc"
call "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\condabin\activate.bat" sage-dev
if errorlevel 1 (echo CONDA ACTIVATE FAILED & exit /b 3)
set "LIB=%CONDA_PREFIX%\Library\lib;%LIB%"
set "INCLUDE=D:\sn\shim;%CONDA_PREFIX%\Library\include;%INCLUDE%"
echo CONDA_PREFIX=%CONDA_PREFIX%
where cl
cd /d D:\sn\sage-10.10
echo ===== pip install (editable, no build isolation) =====
python -m pip install --no-build-isolation --editable . -Csetup-args=-Dbuildtype=release -Csetup-args=-Dbuild-docs=false -Ccompile-args=-j1 2>&1
echo PIP_EXIT=%ERRORLEVEL%
exit /b %ERRORLEVEL%
