@echo off
setlocal
chcp 65001 >nul
cd /d "%~dp0"
title SageMath 10.10 Native (experimental)
set "SAGE_ENV=%~dp0miniforge3\envs\sage-dev"
set "PATH=%SAGE_ENV%;%SAGE_ENV%\Scripts;%SAGE_ENV%\Library\bin;%PATH%"
"%SAGE_ENV%\python.exe" "%~dp0sage_native\sage_native.py" %*
echo.
pause
