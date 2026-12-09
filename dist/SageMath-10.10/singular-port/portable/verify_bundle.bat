@echo off
@REM ==========================================================================
@REM verify_bundle.bat -- real portable-bundle verification (T90).
@REM Checks: launcher path resolution (dev + simulated root), dry-run command,
@REM gftables installation in both SAGE_LOCAL and the ports install tree, and
@REM the core CI check_final.  Run from the ports directory.
@REM ==========================================================================
setlocal EnableExtensions
set P=%~dp0
set PORTS=%P%..
call "%PORTS%\env_sage_dev.bat" >nul
set "PATH=D:\sn\winports\gap-msvc;%PATH%"
set "DOT_SAGE=D:\sn\winports\sage-tmp-dot"
set FAIL=0
echo ==== [1] dev-checkout launcher info ====
call "%PORTS%\portable_sage.bat" --portable-info
if errorlevel 1 set FAIL=1
echo ==== [2] dev-checkout launcher dry-run ====
set "SAGE_PORT_DRY_RUN=1"
call "%PORTS%\portable_sage.bat" --version
if errorlevel 1 set FAIL=1
set "SAGE_PORT_DRY_RUN="
echo ==== [3] gftables in ports install tree ====
if exist "%PORTS%\install\share\singular\gftables\64" (echo PASS gftables install) else (echo FAIL gftables install & set FAIL=1)
if exist "%CONDA_PREFIX%\share\singular\gftables\64" (echo PASS gftables env) else (echo FAIL gftables env & set FAIL=1)
echo ==== [4] simulated portable root (junctions) ====
if exist "D:\sn\portable-test\singular-port\portable_sage.bat" (
  call "D:\sn\portable-test\singular-port\portable_sage.bat" --portable-info
  if errorlevel 1 set FAIL=1
) else ( echo SKIP no simulated root )
echo ==== [5] core CI check_final ====
pushd "%PORTS%"
python ci_check.py check_final
if errorlevel 1 set FAIL=1
popd
echo ==== SUMMARY ====
if %FAIL%==0 (echo RESULT: PASS) else (echo RESULT: FAIL)
endlocal & exit /b %FAIL%
