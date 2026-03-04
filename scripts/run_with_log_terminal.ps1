# 在新建的 PowerShell 窗口中运行应用，专门用于输出日志
# 用法: .\run_with_log_terminal.ps1 [-BuildDir <path>]

param(
    [string]$BuildDir = (Join-Path $PSScriptRoot "..\build")
)

$exePath = Join-Path $BuildDir "LVGL_SDL3_DEMO.exe"
if (-not (Test-Path $exePath)) {
    Write-Error ".exe File not exist: $exePath"
    Write-Host "Please Excute CMake Build (cmake --build build)"
    exit 1
}

$buildDirAbs = (Resolve-Path $BuildDir).Path
Get-Process -Name "LVGL_SDL3_DEMO" -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
Start-Sleep -Milliseconds 200
Write-Host "New PowerShell window running app..."
Write-Host "WorkDir: $buildDirAbs"
Write-Host "ExePath: $exePath"
Start-Process powershell -ArgumentList "-NoExit", "-Command", "Set-Location '$buildDirAbs'; Write-Host '------ LOG ------' -ForegroundColor Cyan; .\LVGL_SDL3_DEMO.exe" -WindowStyle Minimized
