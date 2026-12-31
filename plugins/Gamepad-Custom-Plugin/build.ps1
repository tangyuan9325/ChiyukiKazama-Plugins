#requires -Version 7.0
param(
    [string]$MSBuildPath = '',
    [string]$OutputDirectory = (Join-Path $PSScriptRoot 'bin/x64/Release'),
    [string]$IntermediateDirectory = (Join-Path $PSScriptRoot 'obj/x64/Release')
)
. (Join-Path $PSScriptRoot 'scripts/Release.Common.ps1')
$release = Get-ReleaseContext $PSScriptRoot
if (-not $MSBuildPath) {
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
    if (Test-Path -LiteralPath $vswhere) {
        $MSBuildPath = & $vswhere -latest -version '[18.0,19.0)' -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -find 'MSBuild\**\Bin\MSBuild.exe' | Select-Object -First 1
    }
}
if (-not $MSBuildPath -or -not (Test-Path -LiteralPath $MSBuildPath -PathType Leaf)) {
    throw 'MSBuild not found. Install Visual Studio 2026 C++ Build Tools, or specify -MSBuildPath.'
}
$output = [IO.Path]::GetFullPath($OutputDirectory)
$intermediate = [IO.Path]::GetFullPath($IntermediateDirectory)
[IO.Directory]::CreateDirectory($output) | Out-Null
[IO.Directory]::CreateDirectory($intermediate) | Out-Null
& $MSBuildPath (Join-Path $PSScriptRoot 'GamepadCustomPlugin.vcxproj') /m /t:Build /p:Configuration=Release /p:Platform=x64 "/p:OutDir=$output/" "/p:IntDir=$intermediate/" /v:minimal /nologo
if ($LASTEXITCODE -ne 0) { throw "Plugin build failed: $LASTEXITCODE" }
$dll = Join-Path $output 'GamepadCustomPlugin.dll'
Assert-DllVersion $dll $release.Version
Get-Item -LiteralPath $dll
