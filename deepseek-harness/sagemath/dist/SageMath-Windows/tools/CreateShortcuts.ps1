param(
    [switch]$Silent
)
$ErrorActionPreference = 'Continue'
$distDir = Split-Path -Parent $PSScriptRoot
$ws = New-Object -ComObject WScript.Shell
$ico = Join-Path $distDir 'tools\sagemath.ico'
$desktop = [Environment]::GetFolderPath('Desktop')
$startmenu = Join-Path ([Environment]::GetFolderPath('Programs')) 'SageMath'
New-Item -ItemType Directory -Force -Path (Join-Path $distDir '快捷方式'), $startmenu | Out-Null

$items = @(
    @{ name = 'SageMath 终端';        target = (Join-Path $distDir '启动 SageMath 终端.cmd');          desc = 'SageMath 10.9 完整版 - 交互式终端' },
    @{ name = 'SageMath Notebook';    target = (Join-Path $distDir '启动 SageMath Notebook.cmd');      desc = 'SageMath 10.9 完整版 - JupyterLab Notebook' },
    @{ name = 'SageMath Shell';       target = (Join-Path $distDir '打开 SageMath Shell.cmd');         desc = 'SageMath 10.9 完整版 - 虚拟机 Shell' },
    @{ name = '停止 SageMath';        target = (Join-Path $distDir '停止 SageMath（保存状态）.cmd');    desc = '保存 SageMath 虚拟机状态（下次秒开）' }
)

foreach ($it in $items) {
    foreach ($dir in @($desktop, (Join-Path $distDir '快捷方式'), $startmenu)) {
        $lnkPath = Join-Path $dir ($it.name + '.lnk')
        $lnk = $ws.CreateShortcut($lnkPath)
        $lnk.TargetPath = $it.target
        $lnk.WorkingDirectory = $distDir
        $lnk.Description = $it.desc
        if (Test-Path $ico) { $lnk.IconLocation = $ico + ',0' }
        $lnk.WindowStyle = 1
        $lnk.Save()
    }
}
if (-not $Silent) {
    Write-Host ''
    Write-Host '  桌面快捷方式已创建：' -ForegroundColor Green
    foreach ($it in $items) { Write-Host ('    ' + $it.name) }
    Write-Host ''
    Write-Host ('  开始菜单：' + $startmenu) -ForegroundColor Gray
    Write-Host ''
}
