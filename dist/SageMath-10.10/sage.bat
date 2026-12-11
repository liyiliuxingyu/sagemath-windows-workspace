@echo off
@REM Portable SageMath 10.10 launcher (root level).
setlocal EnableExtensions
for %%I in ("%~dp0.") do set "SAGE_PORTABLE_ROOT=%%~fI"
set "BOOT=%SAGE_PORTABLE_ROOT%\singular-port\portable_bootstrap.py"
if exist "%BOOT%" (
  "%SAGE_PORTABLE_ROOT%\env\sage-dev\python.exe" "%BOOT%" "%SAGE_PORTABLE_ROOT%" >nul 2>&1
)
call "%SAGE_PORTABLE_ROOT%\singular-port\portable_sage.bat" %*
exit /b %ERRORLEVEL%