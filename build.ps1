# ============================================================
# build.ps1 —— 一键构建脚本（Windows + Qt6 + MinGW + Ninja）
# 用法：
#   .\build.ps1                      # 自动探测 Qt 安装位置
#   .\build.ps1 -QtPath "D:\Qt\6.12.0\mingw_64"
# ============================================================
param(
    [string]$QtPath = "",
    [string]$BuildDir = "build",
    [switch]$Clean
)

$ErrorActionPreference = "Stop"

# ---- 1. 定位 Qt ----
if ([string]::IsNullOrWhiteSpace($QtPath)) {
    $candidates = @()
    if ($env:QTDIR) { $candidates += $env:QTDIR }
    foreach ($drive in @("D:", "C:", "E:")) {
        if (Test-Path "$drive\Qt") {
            $candidates += Get-ChildItem "$drive\Qt" -Directory -ErrorAction SilentlyContinue |
                           Where-Object { $_.Name -match '^6\.' } |
                           ForEach-Object { Join-Path $_.FullName "mingw_64" }
        }
    }
    foreach ($path in $candidates) {
        if (Test-Path (Join-Path $path "bin\qmake.exe")) {
            $QtPath = $path
            break
        }
    }
}
if ([string]::IsNullOrWhiteSpace($QtPath) -or -not (Test-Path $QtPath)) {
    throw "未找到 Qt。请用 -QtPath 指定，例如：.\build.ps1 -QtPath 'D:\Qt\6.12.0\mingw_64'"
}
Write-Host "使用 Qt：$QtPath" -ForegroundColor Cyan

# ---- 2. 把 Qt 自带的工具加进 PATH ----
$qtRoot = Split-Path (Split-Path $QtPath -Parent) -Parent   # D:\Qt
$toolDirs = @(
    (Join-Path $QtPath "bin"),
    (Join-Path $qtRoot "Tools\mingw1310_64\bin"),
    (Join-Path $qtRoot "Tools\CMake_64\bin"),
    (Join-Path $qtRoot "Tools\Ninja")
)
foreach ($dir in $toolDirs) {
    if (Test-Path $dir) { $env:PATH = "$dir;$env:PATH" }
}

# ---- 3. 配置并构建 ----
if ($Clean -and (Test-Path $BuildDir)) {
    Remove-Item $BuildDir -Recurse -Force
}

$gxx = Join-Path $qtRoot "Tools\mingw1310_64\bin\g++.exe"

cmake -S . -B $BuildDir -G Ninja -DCMAKE_BUILD_TYPE=Release `
      -DCMAKE_PREFIX_PATH="$QtPath" `
      -DCMAKE_CXX_COMPILER="$gxx"
if ($LASTEXITCODE -ne 0) { throw "CMake 配置失败" }

cmake --build $BuildDir
if ($LASTEXITCODE -ne 0) { throw "编译失败" }

Write-Host ""
Write-Host "构建完成：" -ForegroundColor Green
Get-ChildItem "$BuildDir\*.exe" | ForEach-Object { Write-Host ("  " + $_.FullName) }
Write-Host ""
Write-Host ('运行前请先执行: $env:PATH="' + $QtPath + '\bin;$env:PATH"') -ForegroundColor Yellow