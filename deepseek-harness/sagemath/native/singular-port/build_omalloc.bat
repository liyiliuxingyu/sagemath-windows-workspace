@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
set "PATH=D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\bin;%PATH%"
set "INCLUDE=D:\sn\posixshim;D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include;%INCLUDE%"
cd /d D:\sn\singular-port\omalloc
if not exist obj mkdir obj
clang-cl.exe /nologo /c /MD /O1 /TC /W0 /DOM_ALLOC_INTERNAL /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omBinPage.c" /Fo"obj\omBinPage.obj"
echo omBinPage=%ERRORLEVEL%
clang-cl.exe /nologo /c /MD /O1 /TC /W0 /DOM_ALLOC_INTERNAL /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omList.c" /Fo"obj\omList.obj"
echo omList=%ERRORLEVEL%
clang-cl.exe /nologo /c /MD /O1 /TC /W0 /DOM_ALLOC_INTERNAL /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omDebug.c" /Fo"obj\omDebug.obj"
echo omDebug=%ERRORLEVEL%
clang-cl.exe /nologo /c /MD /O1 /TC /W0 /DOM_ALLOC_INTERNAL /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\om_Alloc.c" /Fo"obj\om_Alloc.obj"
echo om_Alloc=%ERRORLEVEL%
clang-cl.exe /nologo /c /MD /O1 /TC /W0 /DOM_ALLOC_INTERNAL /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omDebugCheck.c" /Fo"obj\omDebugCheck.obj"
echo omDebugCheck=%ERRORLEVEL%
clang-cl.exe /nologo /c /MD /O1 /TC /W0 /DOM_ALLOC_INTERNAL /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omOpts.c" /Fo"obj\omOpts.obj"
echo omOpts=%ERRORLEVEL%
clang-cl.exe /nologo /c /MD /O1 /TC /W0 /DOM_ALLOC_INTERNAL /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omGetBackTrace.c" /Fo"obj\omGetBackTrace.obj"
echo omGetBackTrace=%ERRORLEVEL%
clang-cl.exe /nologo /c /MD /O1 /TC /W0 /DOM_ALLOC_INTERNAL /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omAllocSystem.c" /Fo"obj\omAllocSystem.obj"
echo omAllocSystem=%ERRORLEVEL%
clang-cl.exe /nologo /c /MD /O1 /TC /W0 /DOM_ALLOC_INTERNAL /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omError.c" /Fo"obj\omError.obj"
echo omError=%ERRORLEVEL%
clang-cl.exe /nologo /c /MD /O1 /TC /W0 /DOM_ALLOC_INTERNAL /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omStats.c" /Fo"obj\omStats.obj"
echo omStats=%ERRORLEVEL%
clang-cl.exe /nologo /c /MD /O1 /TC /W0 /DOM_ALLOC_INTERNAL /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omRet2Info.c" /Fo"obj\omRet2Info.obj"
echo omRet2Info=%ERRORLEVEL%
clang-cl.exe /nologo /c /MD /O1 /TC /W0 /DOM_ALLOC_INTERNAL /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omBin.c" /Fo"obj\omBin.obj"
echo omBin=%ERRORLEVEL%
clang-cl.exe /nologo /c /MD /O1 /TC /W0 /DOM_ALLOC_INTERNAL /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omDebugTrack.c" /Fo"obj\omDebugTrack.obj"
echo omDebugTrack=%ERRORLEVEL%
clang-cl.exe /nologo /c /MD /O1 /TC /W0 /DOM_ALLOC_INTERNAL /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omalloc_provide.c" /Fo"obj\omalloc_provide.obj"
echo omalloc_provide=%ERRORLEVEL%
clang-cl.exe /nologo /c /MD /O1 /TC /W0 /DOM_ALLOC_INTERNAL /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omAllocFunc.c" /Fo"obj\omAllocFunc.obj"
echo omAllocFunc=%ERRORLEVEL%
clang-cl.exe /nologo /c /MD /O1 /std:c++14 /W0 /DOM_ALLOC_INTERNAL /I "D:\sn\singular-port\omalloc" /I "D:\sn\singular-port\omalloc\omalloc" /I "D:\sn\sage-10.10\subprojects\singular\omalloc" /I "D:\sn\sage-10.10\subprojects\singular" /I "D:\sn\posixshim" /I "D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\Library\include" "D:\sn\sage-10.10\subprojects\singular\omalloc\omallocClass.cc" /Fo"obj\omallocClass.obj"
echo omallocClass=%ERRORLEVEL%
lib /nologo /OUT:omalloc.lib obj\*.obj
echo LIB=%ERRORLEVEL%
