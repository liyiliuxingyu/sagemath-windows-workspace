@echo off
setlocal
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
call "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\condabin\activate.bat" sage-dev
set "LIB=%CONDA_PREFIX%\Library\lib;D:\sn\pariport\install\lib;%LIB%"
set "INCLUDE=D:\sn\shim;%CONDA_PREFIX%\Library\include;D:\sn\pariport\install\include;%INCLUDE%"
set "PATH=D:\sn\pariport\install\bin;%CONDA_PREFIX%;%CONDA_PREFIX%\Library\bin;%PATH%"
cd /d D:\sn\pariport\cypari2\cypari2-2.2.4
if exist build-msvc rmdir /s /q build-msvc
"%CONDA_PREFIX%\python.exe" -m mesonbuild.mesonmain setup build-msvc -Dbuildtype=release -Doptimization=0
echo MESON_SETUP_EXIT=%ERRORLEVEL%
"%CONDA_PREFIX%\python.exe" -m mesonbuild.mesonmain compile -C build-msvc -j 2
echo MESON_COMPILE_EXIT=%ERRORLEVEL%
"%CONDA_PREFIX%\python.exe" -m mesonbuild.mesonmain install -C build-msvc
echo MESON_INSTALL_EXIT=%ERRORLEVEL%
