@echo off
set OUT=D:\sn\winports\givaro-msvc\shim
if not exist "%OUT%\sys" mkdir "%OUT%\sys"
copy /y "D:\sn\winports\gap-msvc\include\unistd.h" "%OUT%\unistd.h" >nul
copy /y "D:\sn\winports\gap-msvc\include\sys\time.h" "%OUT%\sys\time.h" >nul
echo copied
