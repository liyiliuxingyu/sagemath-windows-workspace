@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
cd /d D:\sn\pariport
"D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\python.exe" D:\sn\pariport\driver_dll.py > D:\sn\pariport\build_dll.log 2>&1
echo DRIVER_EXIT=%ERRORLEVEL%
cd /d D:\sn\pariport\pari-2.17.3\obj-msvc
link /nologo /DLL /MACHINE:x64 /OUT:libpari.dll /DEF:libpari.def /IMPLIB:pari.lib obj\*.obj advapi32.lib > dll_link.log 2>&1
echo DLL_LINK_EXIT=%ERRORLEVEL%
