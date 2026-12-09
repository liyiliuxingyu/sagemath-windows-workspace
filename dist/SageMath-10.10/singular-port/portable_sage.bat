@echo off
@REM ==========================================================================
@REM portable_sage.bat  --  relocatable SageMath launcher for native Windows.
@REM
@REM T66: initial launcher.  T80: full root-relative relocation support.
@REM
@REM The launcher never needs to know the absolute install location: it derives
@REM the bundle root from its own path, reads the optional relocatable layout
@REM files (portable\layout.local.txt for a developer checkout, portable\layout.txt
@REM for a prepared bundle), activates the conda environment with the rewritten
@REM activation script (env_sage_dev.portable.bat) and runs "python -m sage.cli".
@REM The Python CLI entry point is used instead of the installed sage.exe console
@REM script because every pip/distlib console script stub embeds the absolute
@REM interpreter path and therefore breaks when the env directory is moved.
@REM
@REM Usage:
@REM   portable_sage.bat [sage options]     e.g. portable_sage.bat --version
@REM   portable_sage.bat --portable-info    print resolved paths, do not run
@REM
@REM Environment overrides (all optional):
@REM   SAGE_PORT_SAGE_ROOT, SAGE_PORT_ENV_ROOT, SAGE_PORT_WINPORTS_ROOT,
@REM   SAGE_PORT_DATA_ROOT     absolute overrides for the four trees
@REM   SAGE_PORT_DRY_RUN=1     print the command line instead of running Sage
@REM   SAGE_PORT_VERBOSE=1     do not silence the activation script output
@REM
@REM Exit codes: 0 Sage finished, 2 environment could not be resolved.
@REM ==========================================================================
setlocal EnableExtensions

@REM --- Derive the bundle root and the ports directory from this file --------
for %%I in ("%~dp0.") do set "SCRIPT_DIR=%%~fI"
for %%I in ("%SCRIPT_DIR%\..") do set "PARENT_DIR=%%~fI"
set "BUNDLE_ROOT=%PARENT_DIR%"
set "PORTS_DIR=%SCRIPT_DIR%"
@REM If the launcher was copied directly into the bundle root, detect that.
if exist "%SCRIPT_DIR%\sage-10.10\sage" (
    set "BUNDLE_ROOT=%SCRIPT_DIR%"
    set "PORTS_DIR=%SCRIPT_DIR%\singular-port"
)
if exist "%SCRIPT_DIR%\env\sage-dev\python.exe" (
    set "BUNDLE_ROOT=%SCRIPT_DIR%"
    set "PORTS_DIR=%SCRIPT_DIR%\singular-port"
)

@REM --- Optional relocatable layout files -----------------------------------
set "LAYOUT_LOCAL=%PORTS_DIR%\portable\layout.local.txt"
set "LAYOUT_FILE=%PORTS_DIR%\portable\layout.txt"
if exist "%LAYOUT_LOCAL%" for /f "usebackq eol=# tokens=1,* delims==" %%A in ("%LAYOUT_LOCAL%") do (
    if /i "%%A"=="SAGE" call :set_layout_path LAY_SAGE "%%B"
    if /i "%%A"=="ENV" call :set_layout_path LAY_ENV "%%B"
    if /i "%%A"=="WINPORTS" call :set_layout_path LAY_WINPORTS "%%B"
    if /i "%%A"=="DATA" call :set_layout_path LAY_DATA "%%B"
)
if exist "%LAYOUT_FILE%" for /f "usebackq eol=# tokens=1,* delims==" %%A in ("%LAYOUT_FILE%") do (
    if /i "%%A"=="SAGE" if not defined LAY_SAGE call :set_layout_path LAY_SAGE "%%B"
    if /i "%%A"=="ENV" if not defined LAY_ENV call :set_layout_path LAY_ENV "%%B"
    if /i "%%A"=="WINPORTS" if not defined LAY_WINPORTS call :set_layout_path LAY_WINPORTS "%%B"
    if /i "%%A"=="DATA" if not defined LAY_DATA call :set_layout_path LAY_DATA "%%B"
)

@REM --- Resolve SAGE_ROOT (explicit env var > layout > bundle probe) -------
set "SAGE_ROOT="
if defined SAGE_PORT_SAGE_ROOT set "SAGE_ROOT=%SAGE_PORT_SAGE_ROOT%"
if not defined SAGE_ROOT if defined LAY_SAGE set "SAGE_ROOT=%LAY_SAGE%"
if not defined SAGE_ROOT if exist "%BUNDLE_ROOT%\sage-10.10\sage" set "SAGE_ROOT=%BUNDLE_ROOT%\sage-10.10"

@REM --- Resolve ENV_ROOT ----------------------------------------------------
set "ENV_ROOT="
if defined SAGE_PORT_ENV_ROOT set "ENV_ROOT=%SAGE_PORT_ENV_ROOT%"
if not defined ENV_ROOT if defined LAY_ENV set "ENV_ROOT=%LAY_ENV%"
if not defined ENV_ROOT if exist "%BUNDLE_ROOT%\env\sage-dev\python.exe" set "ENV_ROOT=%BUNDLE_ROOT%\env\sage-dev"
if not defined ENV_ROOT if exist "%BUNDLE_ROOT%\envs\sage-dev\python.exe" set "ENV_ROOT=%BUNDLE_ROOT%\envs\sage-dev"
if not defined ENV_ROOT if exist "%BUNDLE_ROOT%\native\miniforge3\envs\sage-dev\python.exe" set "ENV_ROOT=%BUNDLE_ROOT%\native\miniforge3\envs\sage-dev"

@REM --- Resolve WINPORTS_ROOT ----------------------------------------------
set "WINPORTS_ROOT="
if defined SAGE_PORT_WINPORTS_ROOT set "WINPORTS_ROOT=%SAGE_PORT_WINPORTS_ROOT%"
if not defined WINPORTS_ROOT if defined LAY_WINPORTS set "WINPORTS_ROOT=%LAY_WINPORTS%"
if not defined WINPORTS_ROOT if exist "%BUNDLE_ROOT%\winports\." set "WINPORTS_ROOT=%BUNDLE_ROOT%\winports"

@REM --- Resolve DATA_ROOT (4d polytope data is deliberately external) ------
set "DATA_ROOT="
if defined SAGE_PORT_DATA_ROOT set "DATA_ROOT=%SAGE_PORT_DATA_ROOT%"
if not defined DATA_ROOT if defined LAY_DATA set "DATA_ROOT=%LAY_DATA%"
if not defined DATA_ROOT if exist "%BUNDLE_ROOT%\data\." set "DATA_ROOT=%BUNDLE_ROOT%\data"
if not defined DATA_ROOT if defined WINPORTS_ROOT if exist "%WINPORTS_ROOT%\sage-data\." set "DATA_ROOT=%WINPORTS_ROOT%\sage-data"

@REM --- Export the resolved roots for the portable activation scripts -------
set "SAGE_PORTABLE_BUNDLE_ROOT=%BUNDLE_ROOT%"
set "SAGE_PORTABLE_PORTS_ROOT=%PORTS_DIR%"
if defined SAGE_ROOT set "SAGE_PORTABLE_SAGE_ROOT=%SAGE_ROOT%"
if defined ENV_ROOT set "SAGE_PORTABLE_ENV_ROOT=%ENV_ROOT%"
if defined WINPORTS_ROOT set "SAGE_PORTABLE_WINPORTS_ROOT=%WINPORTS_ROOT%"
if defined DATA_ROOT set "SAGE_PORTABLE_DATA_ROOT=%DATA_ROOT%"
if defined WINPORTS_ROOT set "SAGE_PORTABLE_WINPORTS_FWD=%WINPORTS_ROOT:\=/%"

@REM --- Detect the informational mode --------------------------------------
set "INFO_ONLY="
if /i "%~1"=="--portable-info" set "INFO_ONLY=1"
if /i "%~1"=="-portable-info" set "INFO_ONLY=1"

@REM --- Activate the environment (portable script first, legacy second) ----
set "ACT_SCRIPT="
if defined ENV_ROOT if exist "%ENV_ROOT%\python.exe" if exist "%PORTS_DIR%\env_sage_dev.portable.bat" set "ACT_SCRIPT=%PORTS_DIR%\env_sage_dev.portable.bat"
if not defined ACT_SCRIPT if exist "%PORTS_DIR%\env_sage_dev.bat" set "ACT_SCRIPT=%PORTS_DIR%\env_sage_dev.bat"
if defined ACT_SCRIPT (
    if defined SAGE_PORT_VERBOSE (
        call "%ACT_SCRIPT%"
    ) else (
        call "%ACT_SCRIPT%" >nul 2>&1
    )
) else (
    @REM Built-in fallback: set the conda environment variables by hand.
    if defined ENV_ROOT (
        set "CONDA_PREFIX=%ENV_ROOT%"
        set "CONDA_DEFAULT_ENV=sage-dev"
        set "CONDA_PYTHON_EXE=%ENV_ROOT%\python.exe"
        set "PATH=%ENV_ROOT%;%ENV_ROOT%\Library\mingw-w64\bin;%ENV_ROOT%\Library\usr\bin;%ENV_ROOT%\Library\bin;%ENV_ROOT%\Scripts;%PATH%"
        set "LIB=%ENV_ROOT%\Library\lib;%LIB%"
        set "INCLUDE=%ENV_ROOT%\Library\include;%INCLUDE%"
        set "PYTHONUTF8=1"
        set "PYTHONIOENCODING=utf-8"
    )
)

@REM --- Keep the previously exported values authoritative ------------------
if not defined CONDA_PREFIX if defined ENV_ROOT set "CONDA_PREFIX=%ENV_ROOT%"
if defined SAGE_PORTABLE_SAGE_ROOT set "SAGE_ROOT=%SAGE_PORTABLE_SAGE_ROOT%"
if defined SAGE_PORTABLE_ENV_ROOT set "ENV_ROOT=%SAGE_PORTABLE_ENV_ROOT%"
if defined SAGE_PORTABLE_WINPORTS_ROOT set "WINPORTS_ROOT=%SAGE_PORTABLE_WINPORTS_ROOT%"
if defined SAGE_PORTABLE_DATA_ROOT set "DATA_ROOT=%SAGE_PORTABLE_DATA_ROOT%"

@REM --- Add the GAP Windows runtime shim used by the port -----------------
if defined WINPORTS_ROOT if exist "%WINPORTS_ROOT%\gap-msvc\." set "PATH=%WINPORTS_ROOT%\gap-msvc;%PATH%"

@REM --- Report or run -------------------------------------------------------
if /i "%INFO_ONLY%"=="1" goto :portable_info
if defined SAGE_PORT_DRY_RUN goto :portable_dry_run

if not defined CONDA_PREFIX goto :portable_no_env
if not exist "%CONDA_PREFIX%\python.exe" goto :portable_no_env

"%CONDA_PREFIX%\python.exe" -m sage.cli %*
set "PORTABLE_EC=%ERRORLEVEL%"
endlocal & exit /b %PORTABLE_EC%

:portable_no_env
echo [portable] ERROR: could not resolve a usable conda environment.
echo [portable]   bundle root : %BUNDLE_ROOT%
echo [portable]   env root    : %ENV_ROOT%
echo [portable]   Hint: run "portable_sage.bat --portable-info" for details,
echo [portable]   or set SAGE_PORT_ENV_ROOT to the relocated env directory.
endlocal & exit /b 2

:portable_dry_run
echo [portable] root       = %BUNDLE_ROOT%
echo [portable] ports dir  = %PORTS_DIR%
echo [portable] sage root  = %SAGE_ROOT%
echo [portable] env root   = %ENV_ROOT%
echo [portable] con prefix = %CONDA_PREFIX%
echo [portable] winports   = %WINPORTS_ROOT%
echo [portable] data root  = %DATA_ROOT%
echo [portable] python     = %CONDA_PREFIX%\python.exe
echo [portable] command    = "%CONDA_PREFIX%\python.exe" -m sage.cli %*
endlocal & exit /b 0

:portable_info
echo [portable] bundle root : %BUNDLE_ROOT%
echo [portable] ports dir   : %PORTS_DIR%
echo [portable] launcher    : %~f0
echo [portable] layout file : %LAYOUT_FILE%
echo [portable] sage root   : %SAGE_ROOT%
echo [portable] env root    : %ENV_ROOT%
echo [portable] con prefix  : %CONDA_PREFIX%
echo [portable] winports    : %WINPORTS_ROOT%
echo [portable] data root   : %DATA_ROOT%
echo [portable] activation  : %ACT_SCRIPT%
call :check_path "sage-10.10/sage" "%SAGE_ROOT%\sage"
call :check_path "env/python.exe" "%ENV_ROOT%\python.exe"
call :check_path "env/Scripts/sage.exe" "%CONDA_PREFIX%\Scripts\sage.exe"
call :check_path "winports" "%WINPORTS_ROOT%"
call :check_path "data/reflexive_polytopes" "%DATA_ROOT%\reflexive_polytopes"
call :check_path "singular-port install" "%SAGE_PORTABLE_PORTS_ROOT%\install"
call :check_path "SINGULAR_BIN" "%SINGULAR_BIN%"
call :check_path "POLYTOPE_DATA_DIR" "%POLYTOPE_DATA_DIR%"
endlocal & exit /b 0

:check_path
@REM %1 = label, %2 = path to test
if exist "%~2" (
    echo [portable]   OK      %~1
) else (
    echo [portable]   MISSING %~1  [%~2]
)
exit /b 0

:set_layout_path
@REM %1 = target variable name, %2 = layout value (relative to bundle root or absolute)
@REM Detect an absolute drive path by its drive letter (second character).
set "LAY_ARG=%~2"
if "%LAY_ARG:~1,1%"==":" (
    for %%P in ("%LAY_ARG%") do set "%~1=%%~fP"
) else (
    for %%P in ("%BUNDLE_ROOT%\%LAY_ARG%") do set "%~1=%%~fP"
)
exit /b 0
