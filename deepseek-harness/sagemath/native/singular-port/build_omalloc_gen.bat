@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
set "INCLUDE=D:\sn\posixshim;D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include;%INCLUDE%"
cd /d D:\sn\singular-port\omalloc
cl /nologo /c /MD /O1 /TC /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omTables.c" /Fo"omTables.obj"
echo CL1=%ERRORLEVEL%
cl /nologo /c /MD /O1 /TC /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omTables1.c" /Fo"omTables1.obj"
echo CL2=%ERRORLEVEL%
link /nologo /OUT:omTables.exe omTables.obj
echo L1=%ERRORLEVEL%
link /nologo /OUT:omTables1.exe omTables1.obj
echo L2=%ERRORLEVEL%
omTables.exe > omalloc\omTables.inc
echo G1=%ERRORLEVEL%
omTables1.exe > omalloc\omTables.h
echo G2=%ERRORLEVEL%
dir omalloc
