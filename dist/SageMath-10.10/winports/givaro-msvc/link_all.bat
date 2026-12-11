@echo off
call "D:\sn\singular-port\env_sage_dev.bat" >nul 2>&1
cd /d D:\sn\winports\givaro-msvc
lib /nologo /OUT:givaro.lib obj\*.obj > logs\link.log 2>&1
echo LINK_EXIT=%ERRORLEVEL%
type logs\link.log
if exist givaro.lib dir givaro.lib
