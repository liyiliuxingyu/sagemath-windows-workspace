@echo off
set ROOT=D:\sn\winports\linalg-src\givaro-4.2.0
set OUT=D:\sn\winports\givaro-msvc\include
if exist "%OUT%\givaro" rmdir /s /q "%OUT%\givaro"
mkdir "%OUT%\givaro"
for %%d in ("%ROOT%\src\kernel") do (
  for /d %%e in ("%%~d\*") do call :stage "%%~e"
)
for %%d in ("%ROOT%\src\library") do (
  for /d %%e in ("%%~d\*") do call :stage "%%~e"
)
echo staged flat:
dir /b "%OUT%\givaro\*.h" | find /c /v ""
echo staged subdirs:
dir /b /ad "%OUT%\givaro"
exit /b 0

:stage
set S=%~1
set D=%~nx1
for %%f in ("%S%\*.h" "%S%\*.inl") do (
  if exist "%%~f" (
    copy /y "%%~f" "%OUT%\givaro\" >nul
    if not exist "%OUT%\givaro\%D%" mkdir "%OUT%\givaro\%D%"
    copy /y "%%~f" "%OUT%\givaro\%D%\" >nul
  )
)
exit /b 0
