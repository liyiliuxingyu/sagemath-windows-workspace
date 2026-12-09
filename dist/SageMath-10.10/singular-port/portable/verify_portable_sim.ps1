# verify_portable_sim.ps1 -- T80 portable bundle verification (simulated layout).
#
# Creates a fake bundle tree under D:\sn\winports\portable-sim, runs
# setup_portable.py stage on it (including the editable-loader and meson
# install-plan patches), then:
#   1. checks the generated/staged files and the bundle-internal patches,
#   2. checks the portable launcher resolves every root inside the fake bundle,
#   3. checks env_sage_dev.portable.bat exports bundle-relative paths,
#   4. copies the whole bundle to a different path and repeats the checks,
#   5. runs "setup_portable.py verify" on the relocated bundle (positive and
#      negative cases),
#   6. runs the real D:\sn\singular-port\portable_sage.bat on the development
#      machine ("--portable-info" and "--version").
#
# Output is written to D:\sn\singular-port\portable_sim_verify.log.

$ErrorActionPreference = 'Continue'
$Py    = 'D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev\python.exe'
$Setup = 'D:\sn\singular-port\portable\setup_portable.py'
$Sim   = 'D:\sn\winports\portable-sim'
$Log   = 'D:\sn\singular-port\portable_sim_verify.log'
$script:Failures = 0

function Record([string]$Text) {
    Add-Content -Path $Log -Value $Text
    Write-Host $Text
}

function Section([string]$Text) {
    $line = '=' * 78
    Add-Content -Path $Log -Value ''
    Add-Content -Path $Log -Value $line
    Add-Content -Path $Log -Value ('== ' + $Text)
    Add-Content -Path $Log -Value $line
    Write-Host ('== ' + $Text)
}

function Join-Text($Items) {
    return (($Items | ForEach-Object { [string]$_ }) -join [Environment]::NewLine)
}

function Run-Cmd([string]$Runner) {
    $out = & cmd.exe /c $Runner 2>&1
    $code = $LASTEXITCODE
    return @{ Code = $code; Text = (Join-Text $out) }
}

function Run-Cmd-ToFile([string]$Runner, [string]$OutFile) {
    Remove-Item -Path $OutFile -Force -ErrorAction SilentlyContinue
    $null = & cmd.exe /c $Runner 2>&1
    $code = $LASTEXITCODE
    $text = ''
    if (Test-Path $OutFile) { $text = Get-Content -Path $OutFile -Raw }
    return @{ Code = $code; Text = $text }
}

function New-TestBundle([string]$Root) {
    $dirs = @(
        'singular-port\portable',
        'singular-port\install\share\singular',
        'sage-10.10\build\cp312\meson-info',
        'env\sage-dev\Scripts',
        'env\sage-dev\etc\conda\activate.d',
        'env\sage-dev\Lib\site-packages',
        'winports\gap-msvc',
        'tmp',
        'data\reflexive_polytopes'
    )
    foreach ($d in $dirs) { New-Item -ItemType Directory -Path (Join-Path $Root $d) -Force | Out-Null }
    Set-Content -Path (Join-Path $Root 'sage-10.10\sage') -Value 'stub for path resolution' -Encoding ASCII
    Set-Content -Path (Join-Path $Root 'env\sage-dev\python.exe') -Value 'stub for path resolution' -Encoding ASCII
    Set-Content -Path (Join-Path $Root 'env\sage-dev\Scripts\sage.exe') -Value 'stub for path resolution' -Encoding ASCII

    # Stub meson-python editable loader and meson install plan, carrying the
    # same absolute source paths as the development machine so that stage mode
    # has to rewrite them.
    $loaderPath = Join-Path $Root 'env\sage-dev\Lib\site-packages\_sagemath_editable_loader.py'
    Set-Content -Path $loaderPath -Encoding ASCII -Value "BUILD_DIR = r'D:\sn\sage-10.10\build\cp312'"
    $oldBuild = 'D:\sn\sage-10.10\build\cp312'
    $planObject = [ordered]@{
        targets = @{
            ($oldBuild + '\src\stub.pyd') = @{ destination = '{py_platlib}/stub.pyd' }
            ($oldBuild + '\subprojects\stub.lib') = @{ destination = '{libdir_static}/stub.lib' }
        }
        python = @{}
        data = @{}
        configure = @{}
        headers = @{}
        install_subdirs = @{}
    }
    $planPath = Join-Path $Root 'sage-10.10\build\cp312\meson-info\intro-install_plan.json'
    $planObject | ConvertTo-Json -Depth 8 | Set-Content -Path $planPath -Encoding ASCII
}

function Assert-Contains([string]$Text, [string]$Needle, [string]$Label) {
    if ($Text.Contains($Needle)) { Record ('PASS ' + $Label); return }
    $script:Failures++
    Record ('FAIL ' + $Label + ' (expected to contain: ' + $Needle + ')')
}

function Assert-NotContains([string]$Text, [string]$Needle, [string]$Label) {
    if (-not $Text.Contains($Needle)) { Record ('PASS ' + $Label); return }
    $script:Failures++
    Record ('FAIL ' + $Label + ' (unexpected: ' + $Needle + ')')
}

function Assert-True([bool]$Condition, [string]$Label) {
    if ($Condition) { Record ('PASS ' + $Label); return }
    $script:Failures++
    Record ('FAIL ' + $Label)
}

function Invoke-Runner([string]$Root, [string]$Name, [string]$Body) {
    $runner = Join-Path $Root $Name
    Set-Content -Path $runner -Value $Body -Encoding ASCII
    $result = Run-Cmd $runner
    Record ('--- runner: ' + $Name + ' (exit ' + $result.Code + ') ---')
    Record $result.Text
    return $result
}

function Invoke-Runner-ToFile([string]$Root, [string]$Name, [string]$Body, [string]$OutFile) {
    $runner = Join-Path $Root $Name
    Set-Content -Path $runner -Value $Body -Encoding ASCII
    $result = Run-Cmd-ToFile $runner $OutFile
    $captured = ''
    if (Test-Path $OutFile) { $captured = Get-Content -Path $OutFile -Raw }
    Record ('--- runner: ' + $Name + ' (exit ' + $result.Code + ') ---')
    Record $captured
    return @{ Code = $result.Code; Text = $captured }
}

# ---------------------------------------------------------------------------
if (Test-Path $Sim) { Remove-Item -Path $Sim -Recurse -Force }
New-Item -ItemType Directory -Path $Sim -Force | Out-Null
Set-Content -Path $Log -Value ('T80 portable bundle verification @ ' + (Get-Date -Format 'yyyy-MM-dd HH:mm:ss')) -Encoding UTF8

$B1 = Join-Path $Sim 'first\bundle'
New-TestBundle $B1

Section '1. generate + stage into the simulated bundle'
$stageOut = & $Py $Setup stage --bundle-root $B1 --force 2>&1
$stageCode = $LASTEXITCODE
Record (Join-Text $stageOut)
Record ('stage exit code: ' + $stageCode)
Assert-True ($stageCode -eq 0) 'stage exit code is 0'
Assert-True (Test-Path (Join-Path $B1 'singular-port\portable_sage.bat')) 'launcher staged'
Assert-True (Test-Path (Join-Path $B1 'singular-port\env_sage_dev.portable.bat')) 'portable activation staged'
Assert-True (Test-Path (Join-Path $B1 'env\sage-dev\etc\conda\activate.d\zz_offline_tools.portable.bat')) 'offline-tools hook staged'
Assert-True (Test-Path (Join-Path $B1 'env\sage-dev\etc\conda\activate.d\zz_singular_cli.portable.bat')) 'singular-cli hook staged'
Assert-True (Test-Path (Join-Path $B1 'singular-port\portable\manifest\conda_manifest.txt')) 'manifest generated in the ports tree'
$loaderText = Get-Content -Path (Join-Path $B1 'env\sage-dev\Lib\site-packages\_sagemath_editable_loader.py') -Raw
Assert-Contains $loaderText ($B1 + '\sage-10.10\build\cp312') 'editable loader patched to the bundle build path'
Assert-NotContains $loaderText 'D:\sn\sage-10.10\build\cp312' 'editable loader no longer references the source build'
$planText = Get-Content -Path (Join-Path $B1 'sage-10.10\build\cp312\meson-info\intro-install_plan.json') -Raw
$planObject = $planText | ConvertFrom-Json
$planKeys = @($planObject.targets.PSObject.Properties.Name)
Assert-True ($planKeys -contains ($B1 + '\sage-10.10\build\cp312\src\stub.pyd')) 'install plan patched to the bundle sage root'
Assert-NotContains $planText 'D:\\sn\\sage-10.10' 'install plan no longer references the source sage root'

Section '2. portable launcher path resolution (dry run)'
$bodyA = @"
@echo off
set "SAGE_PORT_DRY_RUN=1"
call "$B1\singular-port\portable_sage.bat" -c "print(1+1)"
exit /b %ERRORLEVEL%
"@
$resA = Invoke-Runner $B1 'run_dry.bat' $bodyA
Assert-True ($resA.Code -eq 0) 'dry-run exit code is 0'
Assert-Contains $resA.Text ('root       = ' + $B1) 'launcher derives the bundle root from its own location'
Assert-Contains $resA.Text ($B1 + '\sage-10.10') 'launcher resolves sage root inside bundle'
Assert-Contains $resA.Text ($B1 + '\env\sage-dev') 'launcher resolves env root inside bundle'
Assert-Contains $resA.Text ($B1 + '\winports') 'launcher resolves winports inside bundle'
Assert-Contains $resA.Text ($B1 + '\data') 'launcher resolves data inside bundle'
Assert-Contains $resA.Text '-m sage.cli' 'launcher invokes python -m sage.cli'
Assert-NotContains $resA.Text 'D:\sn\sage-10.10' 'no development source path in launcher output'
Assert-NotContains $resA.Text 'D:\Users\liyi' 'no development env path in launcher output'

Section '3. portable activation script exports bundle-relative paths'
$bodyB = @"
@echo off
call "$B1\singular-port\env_sage_dev.portable.bat"
echo ACTIVATION_EXIT=%ERRORLEVEL%
echo CONDA_PREFIX=%CONDA_PREFIX%
echo CONDA_PYTHON_EXE=%CONDA_PYTHON_EXE%
echo SAGE_PORTABLE_BUNDLE_ROOT=%SAGE_PORTABLE_BUNDLE_ROOT%
echo SAGE_PORTABLE_SAGE_ROOT=%SAGE_PORTABLE_SAGE_ROOT%
echo SAGE_PORTABLE_WINPORTS_ROOT=%SAGE_PORTABLE_WINPORTS_ROOT%
echo SAGE_PORTABLE_DATA_ROOT=%SAGE_PORTABLE_DATA_ROOT%
echo SAGE_PORTABLE_PORTS_ROOT=%SAGE_PORTABLE_PORTS_ROOT%
echo SAGE_PORTABLE_TMP=%SAGE_PORTABLE_TMP%
echo SINGULAR_BIN=%SINGULAR_BIN%
echo SINGULARPATH=%SINGULARPATH%
echo POLYTOPE_DATA_DIR=%POLYTOPE_DATA_DIR%
echo GAP_PREFIX=%GAP_PREFIX%
echo MAXIMA_FAS=%MAXIMA_FAS%
echo SAGE_DOC_SRC=%SAGE_DOC_SRC%
echo TMP=%TMP%
"@
$resB = Invoke-Runner $B1 'run_activation.bat' $bodyB
Assert-True ($resB.Code -eq 0) 'activation runner exit code is 0'
Assert-Contains $resB.Text 'ACTIVATION_EXIT=0' 'portable activation completed successfully'
Assert-Contains $resB.Text ('CONDA_PREFIX=' + $B1 + '\env\sage-dev') 'CONDA_PREFIX points into bundle'
Assert-Contains $resB.Text ('SAGE_PORTABLE_BUNDLE_ROOT=' + $B1) 'bundle root is derived from script location'
Assert-Contains $resB.Text ('SAGE_PORTABLE_SAGE_ROOT=' + $B1 + '\sage-10.10') 'sage root is bundle-relative'
Assert-Contains $resB.Text ('SAGE_PORTABLE_WINPORTS_ROOT=' + $B1 + '\winports') 'winports root is bundle-relative'
Assert-Contains $resB.Text ('SAGE_PORTABLE_DATA_ROOT=' + $B1 + '\data') 'data root is bundle-relative'
Assert-Contains $resB.Text ('SAGE_PORTABLE_PORTS_ROOT=' + $B1 + '\singular-port') 'ports root is bundle-relative'
Assert-Contains $resB.Text ('SINGULAR_BIN=' + $B1 + '\env\sage-dev\Library\bin\Singular.exe') 'Singular binary stays in env'
Assert-Contains $resB.Text ('POLYTOPE_DATA_DIR=' + $B1 + '\data\reflexive_polytopes') 'polytope data is externalized'
Assert-Contains $resB.Text ('GAP_PREFIX=' + $B1 + '\winports\gap\runtime\opt\gap-4.16.1') 'GAP prefix is bundle-relative'
Assert-Contains $resB.Text ('MAXIMA_FAS=' + $B1.Replace('\', '/') + '/winports/maxima_loader.lisp') 'forward-slash MAXIMA path is bundle-relative'
Assert-Contains $resB.Text ('SAGE_DOC_SRC=' + $B1 + '\sage-10.10\build\cp312\src\doc') 'SAGE_DOC_SRC is bundle-relative'
Assert-NotContains $resB.Text 'D:\sn\winports\graphviz' 'no absolute winports path leaked'
Assert-NotContains $resB.Text 'D:\sn\sage-10.10' 'no absolute sage path leaked'

Section '4. relocate the whole bundle to a different path'
$B2 = Join-Path $Sim 'second\deeper\bundle'
New-Item -ItemType Directory -Path (Split-Path -Parent $B2) -Force | Out-Null
Copy-Item -Path $B1 -Destination $B2 -Recurse -Force
Remove-Item -Path (Join-Path $Sim 'first') -Recurse -Force
$bodyC = @"
@echo off
set "SAGE_PORT_DRY_RUN=1"
call "$B2\singular-port\portable_sage.bat" -c "print(2+2)"
exit /b %ERRORLEVEL%
"@
$resC = Invoke-Runner $B2 'run_relocated.bat' $bodyC
Assert-True ($resC.Code -eq 0) 'relocated dry-run exit code is 0'
Assert-Contains $resC.Text ('root       = ' + $B2) 'relocated bundle derives its own root'
Assert-Contains $resC.Text ($B2 + '\sage-10.10') 'relocated bundle resolves its own sage root'
Assert-Contains $resC.Text ($B2 + '\env\sage-dev') 'relocated bundle resolves its own env root'
Assert-NotContains $resC.Text ($B1 + '\env') 'relocated bundle does not reuse the old env path'

Section '5. setup_portable.py verify on the relocated bundle'
$verifyOut = & $Py $Setup verify --bundle-root $B2 2>&1
$verifyCode = $LASTEXITCODE
Record (Join-Text $verifyOut)
Record ('verify exit code: ' + $verifyCode)
Assert-True ($verifyCode -eq 0) 'verify exit code is 0'
Assert-Contains (Join-Text $verifyOut) 'RESULT: PASS' 'verify reports PASS'

Section '6. verify rejects a developer layout.local.txt inside a bundle'
$localFile = Join-Path $B2 'singular-port\portable\layout.local.txt'
Set-Content -Path $localFile -Value 'SAGE=D:\sn\sage-10.10' -Encoding ASCII
$verifyOut2 = & $Py $Setup verify --bundle-root $B2 2>&1
$verifyCode2 = $LASTEXITCODE
Record (Join-Text $verifyOut2)
Assert-True ($verifyCode2 -ne 0) 'verify fails when layout.local.txt is present'
Assert-Contains (Join-Text $verifyOut2) 'layout.local.txt' 'the failure names the offending local override'
Remove-Item -Path $localFile -Force

Section '7. real development machine: portable_sage.bat --portable-info'
$realOut = Join-Path $Sim 'real_info.out.txt'
$bodyD = @"
@echo off
call "D:\sn\singular-port\portable_sage.bat" --portable-info > "$realOut" 2>&1
exit /b %ERRORLEVEL%
"@
$resD = Invoke-Runner-ToFile $Sim 'run_real_info.bat' $bodyD $realOut
Assert-True ($resD.Code -eq 0) 'real --portable-info exit code is 0'
Assert-Contains $resD.Text 'D:\sn\sage-10.10' 'real launcher resolves the development sage tree'
Assert-Contains $resD.Text 'D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev' 'real launcher resolves the development env'
Assert-Contains $resD.Text 'D:\sn\winports' 'real launcher resolves winports'
Assert-Contains $resD.Text 'OK      SINGULAR_BIN' 'real launcher finds the Singular CLI'

Section '8. real development machine: portable_sage.bat --version'
$realVer = Join-Path $Sim 'real_version.out.txt'
$bodyE = @"
@echo off
for /l %%i in (1,1,3) do (
    call "D:\sn\singular-port\portable_sage.bat" --version > "$realVer" 2>&1
    if not errorlevel 1 exit /b 0
    echo [retry] sage --version failed, retrying >> "$realVer"
)
exit /b 1
"@
$resE = Invoke-Runner-ToFile $Sim 'run_real_version.bat' $bodyE $realVer
Assert-True ($resE.Code -eq 0) 'real --version exit code is 0'
Assert-Contains $resE.Text '10.10' 'real Sage reports version 10.10'

Section 'SUMMARY'
if ($script:Failures -eq 0) {
    Record 'RESULT: PASS (all portable bundle checks succeeded)'
    exit 0
}
Record ('RESULT: FAIL (' + $script:Failures + ' check(s) failed)')
exit 1
