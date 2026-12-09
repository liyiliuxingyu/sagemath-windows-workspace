@echo off
setlocal
chcp 65001 >nul
cd /d "%~dp0"
title SageMath 10.9 Create shortcuts
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\CreateShortcuts.ps1"
echo.
pause
