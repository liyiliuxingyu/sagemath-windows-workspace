# =====================================================================
#  SageMath for Windows - 启动器 / 管理器
#  SageMath 10.9（完整版，运行于 VirtualBox 虚拟机）
#  由 "启动 SageMath 终端.cmd" 等快捷方式调用；也可直接运行：
#      powershell -ExecutionPolicy Bypass -File tools\SageMath.ps1 -Action terminal
#  可用 Action: terminal | notebook | stop | shutdown | status | test
# =====================================================================
param(
    [ValidateSet('terminal','shell','notebook','stop','shutdown','status','test')]
    [string]$Action = 'terminal'
)
$ErrorActionPreference = 'Continue'

$script:DistDir      = Split-Path -Parent $PSScriptRoot
$script:VmName       = 'SageMath'
$script:Port         = 2222
$script:JupyterPort  = 8888
$script:JupyterToken = 'sage'
$script:SageVersion  = '10.9'

function Write-Step($msg) { Write-Host "[SageMath] $msg" -ForegroundColor Cyan }
function Write-Ok($msg)   { Write-Host "[SageMath] $msg" -ForegroundColor Green }
function Write-Warn2($msg){ Write-Host "[SageMath] $msg" -ForegroundColor Yellow }
function Write-Err2($msg) { Write-Host "[SageMath] $msg" -ForegroundColor Red }

function Find-VBoxManage {
    $cands = @()
    if ($env:ProgramFiles) {
        $cands += (Join-Path $env:ProgramFiles 'Oracle\VirtualBox\VBoxManage.exe')
    }
    $pf86 = [Environment]::GetEnvironmentVariable('ProgramFiles(x86)')
    if ($pf86) { $cands += (Join-Path $pf86 'Oracle\VirtualBox\VBoxManage.exe') }
    $vboxMsi = [Environment]::GetEnvironmentVariable('VBOX_MSI_INSTALL_PATH')
    if ($vboxMsi) { $cands += (Join-Path $vboxMsi 'VBoxManage.exe') }
    $reg = 'HKLM:\SOFTWARE\Oracle\VirtualBox'
    if (Test-Path $reg) {
        $dir = (Get-ItemProperty $reg).InstallDir
        if ($dir) { $cands += (Join-Path $dir 'VBoxManage.exe') }
    }
    foreach ($c in $cands) { if ($c -and (Test-Path $c)) { return $c } }
    return $null
}

$script:VBox = Find-VBoxManage
if (-not $script:VBox) {
    Write-Err2 '未找到 VirtualBox（VBoxManage.exe）。'
    Write-Err2 '请先安装 VirtualBox 6.1，详见 docs\使用手册.md。'
    exit 1
}
$script:Ssh        = Join-Path $script:DistDir 'tools\ssh\ssh.exe'
$script:Key        = Join-Path $script:DistDir 'tools\keys\id_ed25519'
$script:KnownHosts = Join-Path $script:DistDir 'tools\known_hosts'

# 确保 SSH 私钥权限符合 OpenSSH 要求（复制/移动目录后 ACL 可能失效）
try {
    $me = [Security.Principal.WindowsIdentity]::GetCurrent().Name
    $null = & icacls $script:Key /inheritance:r /grant:r ($me + ':F') 2>$null
} catch { }

function Invoke-VBox {
    param([string[]]$Arguments)
    $prev = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    try {
        $out = & $script:VBox @Arguments 2>&1 | ForEach-Object { "$_" }
        return @{ Output = $out; Code = $LASTEXITCODE }
    } finally {
        $ErrorActionPreference = $prev
    }
}

function Get-VmState {
    $r = Invoke-VBox @('showvminfo', $script:VmName, '--machinereadable')
    if ($r.Code -ne 0) { return 'notfound' }
    foreach ($line in $r.Output) {
        if ($line -match '^VMState="(.*)"') { return $Matches[1] }
    }
    return 'unknown'
}

function Test-TcpPort([int]$Port, [int]$TimeoutMs = 1200) {
    $client = New-Object System.Net.Sockets.TcpClient
    try {
        $iar = $client.BeginConnect('127.0.0.1', $Port, $null, $null)
        if (-not $iar.AsyncWaitHandle.WaitOne($TimeoutMs)) { return $false }
        $client.EndConnect($iar)
        return $true
    } catch {
        return $false
    } finally {
        $client.Close()
    }
}

function Test-SshBanner {
    $client = New-Object System.Net.Sockets.TcpClient
    try {
        $iar = $client.BeginConnect('127.0.0.1', $script:Port, $null, $null)
        if (-not $iar.AsyncWaitHandle.WaitOne(1500)) { return $false }
        $client.EndConnect($iar)
        $client.ReceiveTimeout = 3000
        $stream = $client.GetStream()
        $buf = New-Object byte[] 64
        $n = 0
        try { $n = $stream.Read($buf, 0, 64) } catch { $n = 0 }
        if ($n -le 0) { return $false }
        $text = [Text.Encoding]::ASCII.GetString($buf, 0, $n)
        return $text.StartsWith('SSH-')
    } catch {
        return $false
    } finally {
        $client.Close()
    }
}

function Test-Jupyter {
    try {
        $u = "http://127.0.0.1:$($script:JupyterPort)/api/status?token=$($script:JupyterToken)"
        $r = Invoke-WebRequest -Uri $u -UseBasicParsing -TimeoutSec 6
        return ($r.StatusCode -eq 200)
    } catch {
        return $false
    }
}

function Wait-Jupyter([int]$TimeoutSec = 120) {
    $deadline = (Get-Date).AddSeconds($TimeoutSec)
    while ((Get-Date) -lt $deadline) {
        if (Test-Jupyter) { return $true }
        Start-Sleep -Seconds 2
    }
    return $false
}

function Invoke-Ssh {
    param([string]$Command = '', [switch]$Tty, [switch]$Capture)
    $sshArgs = @('-i', $script:Key, '-p', $script:Port,
                 '-o', 'IdentitiesOnly=yes',
                 '-o', 'StrictHostKeyChecking=no',
                 '-o', "UserKnownHostsFile=$($script:KnownHosts)",
                 '-o', 'ConnectTimeout=15',
                 '-o', 'ServerAliveInterval=30',
                 '-o', 'LogLevel=ERROR')
    if ($Tty) { $sshArgs += '-t' }
    $sshArgs += 'sage@127.0.0.1'
    if ($Command) { $sshArgs += $Command }
    $prev = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    try {
        if ($Capture) {
            $out = & $script:Ssh @sshArgs 2>&1 | ForEach-Object { "$_" } | Out-String
            return @{ Output = $out; Code = $LASTEXITCODE }
        } else {
            & $script:Ssh @sshArgs
            return $LASTEXITCODE
        }
    } finally {
        $ErrorActionPreference = $prev
    }
}

function Invoke-SshTty {
    param([string]$Command = '')
    $sshArgs = @('-i', $script:Key, '-p', $script:Port,
                 '-o', 'IdentitiesOnly=yes',
                 '-o', 'StrictHostKeyChecking=no',
                 '-o', "UserKnownHostsFile=$($script:KnownHosts)",
                 '-o', 'ConnectTimeout=15',
                 '-o', 'ServerAliveInterval=30')
    $sshArgs += '-t'
    $sshArgs += 'sage@127.0.0.1'
    if ($Command) { $sshArgs += $Command }
    $prev = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    try {
        & $script:Ssh @sshArgs
        $script:LastSshExit = $LASTEXITCODE
    } finally {
        $ErrorActionPreference = $prev
    }
}

function Wait-Ssh {
    $deadline = (Get-Date).AddSeconds(300)
    while ((Get-Date) -lt $deadline) {
        if (Test-SshBanner) {
            for ($i = 0; $i -lt 10; $i++) {
                $r = Invoke-Ssh -Capture -Command 'true'
                if ($r.Code -eq 0) { return }
                Start-Sleep -Seconds 2
            }
            throw 'SSH 服务已启动，但身份验证失败。请检查 dist\tools\keys 目录是否完整。'
        }
        Start-Sleep -Milliseconds 1000
    }
    throw '等待虚拟机 SSH 服务超时（300 秒）。请查看 docs\常见问题.md。'
}

function Start-Vm {
    $state = Get-VmState
    switch ($state) {
        'running' {
            Write-Step 'SageMath 虚拟机已在运行。'
            Wait-Ssh
            return
        }
        'saved' {
            Write-Step '正在恢复 SageMath 虚拟机（已保存的状态，通常数秒）...'
        }
        'poweroff' {
            Write-Step '正在启动 SageMath 虚拟机（约 40-70 秒）...'
        }
        'aborted' {
            Write-Warn2 '检测到异常关闭的虚拟机，正在重新启动...'
        }
        'notfound' {
            throw "找不到名为 $($script:VmName) 的虚拟机。请确认 dist\vm 目录完整且已注册（见 docs\常见问题.md）。"
        }
        default {
            Write-Step "虚拟机当前状态：$state"
        }
    }
    $r = Invoke-VBox @('startvm', $script:VmName, '--type', 'headless')
    if ($r.Code -ne 0) {
        throw ('VirtualBox 无法启动虚拟机：' + ($r.Output -join ' '))
    }
    Wait-Ssh
    Write-Ok 'SageMath 虚拟机已就绪。'
}

function Show-Banner {
    Write-Host ''
    Write-Host '  ============================================================' -ForegroundColor DarkCyan
    Write-Host "   SageMath $($script:SageVersion)  ·  Windows 完整版" -ForegroundColor White
    Write-Host '   Ubuntu 22.04 LTS  ·  GAP / PARI-GP / Maxima / Singular / FLINT' -ForegroundColor DarkGray
    Write-Host '   ------------------------------------------------------------' -ForegroundColor DarkCyan
    Write-Host '   示例脚本: ~/examples/       Notebook: ~/notebooks/' -ForegroundColor DarkGray
    Write-Host '   退出 Sage: 输入 exit 或按 Ctrl-D（虚拟机保持运行）' -ForegroundColor DarkGray
    Write-Host '  ============================================================' -ForegroundColor DarkCyan
    Write-Host ''
}

try {
    switch ($Action) {
        'terminal' {
            try { $Host.UI.RawUI.WindowTitle = "SageMath $($script:SageVersion) 终端 (Linux 虚拟机内核)" } catch { }
            Start-Vm
            Show-Banner
            Write-Step '正在进入 SageMath 交互式命令行...'
            Write-Host ''
            Invoke-SshTty -Command 'sage'
            $code = $script:LastSshExit
            Write-Host ''
            if ($code -eq 0) { Write-Ok '已退出 SageMath 会话（虚拟机继续在后台运行）。' }
            else { Write-Warn2 "SageMath 会话结束（退出码 $code）。" }
        }
        'shell' {
            try { $Host.UI.RawUI.WindowTitle = "SageMath $($script:SageVersion) Shell" } catch { }
            Start-Vm
            Write-Step '正在进入虚拟机 Bash Shell...'
            Write-Host ''
            Invoke-SshTty -Command 'bash -l'
            $code = $script:LastSshExit
            Write-Host ''
            if ($code -eq 0) { Write-Ok '已退出 Shell（虚拟机继续在后台运行）。' }
            else { Write-Warn2 "Shell 会话结束（退出码 $code）。" }
        }
        'notebook' {
            try { $Host.UI.RawUI.WindowTitle = "SageMath $($script:SageVersion) Notebook" } catch { }
            Start-Vm
            if (-not (Wait-Jupyter 60)) {
                Write-Step '正在启动 JupyterLab 服务...'
                $null = Invoke-Ssh -Capture -Command 'sudo systemctl start sagemath-jupyter.service'
                if (-not (Wait-Jupyter 150)) {
                    throw 'JupyterLab 服务启动失败，请查看 docs\常见问题.md。'
                }
            }
            $url = "http://127.0.0.1:$($script:JupyterPort)/lab?token=$($script:JupyterToken)"
            Write-Ok 'JupyterLab 已就绪，正在打开浏览器...'
            Write-Host "    地址: $url" -ForegroundColor Gray
            Write-Host '    在浏览器中新建 Notebook，内核选择 “SageMath 10.9” 即可。' -ForegroundColor Gray
            Start-Process $url
        }
        'stop' {
            $state = Get-VmState
            if ($state -eq 'saved') {
                Write-Ok '虚拟机当前已处于“保存状态”，无需重复操作。'
                break
            }
            if ($state -ne 'running') {
                Write-Warn2 "虚拟机未在运行（状态：$state）。"
                break
            }
            Write-Step '正在保存虚拟机状态（下次启动可秒开）...'
            $r = Invoke-VBox @('controlvm', $script:VmName, 'savestate')
            for ($i = 0; $i -lt 90; $i++) {
                if ((Get-VmState) -eq 'saved') { break }
                Start-Sleep -Milliseconds 500
            }
            if ((Get-VmState) -eq 'saved') { Write-Ok '虚拟机状态已保存。' }
            else { Write-Warn2 '保存状态超时，可稍后重试或使用“关闭 SageMath 虚拟机（关机）”。' }
        }
        'shutdown' {
            $state = Get-VmState
            if ($state -ne 'running') {
                Write-Warn2 "虚拟机未在运行（状态：$state）。"
                break
            }
            Write-Step '正在正常关闭 SageMath 虚拟机（约 10-30 秒）...'
            $null = Invoke-VBox @('controlvm', $script:VmName, 'acpipowerbutton')
            for ($i = 0; $i -lt 120; $i++) {
                if ((Get-VmState) -eq 'poweroff') { break }
                Start-Sleep -Seconds 1
            }
            if ((Get-VmState) -eq 'poweroff') { Write-Ok '虚拟机已关闭。' }
            else { Write-Warn2 '等待超时。可稍后再次运行“查看 SageMath 状态”。' }
        }
        'status' {
            $state = Get-VmState
            Write-Host ''
            Write-Host '  SageMath for Windows 状态' -ForegroundColor White
            Write-Host '  -------------------------' -ForegroundColor DarkGray
            Write-Host ("  虚拟机状态 : {0}" -f $state)
            if ($state -eq 'running') {
                Write-Host ("  SSH (127.0.0.1:{0}) : {1}" -f $script:Port, (Test-TcpPort $script:Port))
                Write-Host ("  JupyterLab (127.0.0.1:{0}) : {1}" -f $script:JupyterPort, (Test-Jupyter))
                $r = Invoke-Ssh -Capture -Command "sage -c 'print(sage.version.version)'"
                if ($r.Code -eq 0) { Write-Host ("  SageMath 版本 : {0}" -f (($r.Output).Trim())) }
                Write-Host ''
                Write-Host "  Notebook 地址: http://127.0.0.1:$($script:JupyterPort)/lab?token=$($script:JupyterToken)" -ForegroundColor Gray
            }
            Write-Host ''
            Write-Host ("  VirtualBox: {0}" -f $script:VBox) -ForegroundColor DarkGray
            Write-Host ("  虚拟机目录: {0}" -f (Join-Path $script:DistDir 'vm\SageMath')) -ForegroundColor DarkGray
        }
        'test' {
            Write-Step '自检开始...'
            Start-Vm
            Write-Step '运行 SageMath 计算测试（GAP / PARI / Maxima / FLINT）...'
            $testCode = "print(factor(2024)); print(integrate(sin(x)*exp(x), x)); print(NumberField(x^3-2, 'a').class_number()); print(len(SymmetricGroup(5).conjugacy_classes())); print(12345679*9)"
            $b64 = [Convert]::ToBase64String([Text.Encoding]::UTF8.GetBytes($testCode))
            $r = Invoke-Ssh -Capture -Command ("echo " + $b64 + " | base64 -d > /tmp/sage_selftest.sage && sage /tmp/sage_selftest.sage 2>&1")
            Write-Host $r.Output
            $txt = [string]$r.Output
            if (($r.Code -eq 0) -and $txt.Contains('111111111') -and $txt.Contains('7') -and $txt.Contains('-1/2*(cos(x) - sin(x))*e^x')) {
                Write-Ok 'SageMath 计算测试通过（因子分解 / 符号积分 / 代数数域 / GAP 群论）。'
            } else {
                Write-Warn2 '部分计算测试未按预期返回，请查看上方输出。'
            }
            if (-not (Wait-Jupyter 60)) {
                Write-Step '正在启动 JupyterLab 服务...'
                $null = Invoke-Ssh -Capture -Command 'sudo systemctl start sagemath-jupyter.service'
                $null = Wait-Jupyter 120
            }
            if (Test-Jupyter) { Write-Ok 'JupyterLab 服务测试通过。' }
            else { Write-Err2 'JupyterLab 服务测试失败。' }
            Write-Ok '自检结束。'
        }
    }
} catch {
    Write-Host ''
    Write-Err2 ("出错了: " + $_.Exception.Message)
    Write-Host ''
    Write-Host '提示: 详见 dist\docs\常见问题.md' -ForegroundColor DarkGray
    exit 1
}
