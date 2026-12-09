@echo off
setlocal
chcp 65001 >nul
cd /d "%~dp0"
title SageMath 10.9 Shell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\SageMath.ps1" -Action shell
echo.
pause
