@echo off
cd /d D:\sn\winports\givaro-msvc
call build_all.bat
call link_all.bat
call build_test.bat
