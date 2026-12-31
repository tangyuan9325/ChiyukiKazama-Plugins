param([string]$MSBuildPath)
$ErrorActionPreference = 'Stop'
if (!$MSBuildPath) {
    $tool = Get-Command MSBuild.exe -ErrorAction SilentlyContinue
    if ($tool) { $MSBuildPath = $tool.Source }
    else {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
        if (Test-Path -LiteralPath $vswhere) {
            $MSBuildPath = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -find 'MSBuild\Current\Bin\MSBuild.exe' | Select-Object -First 1
        }
    }
}
if (!$MSBuildPath) { throw 'Install MSVC v145 and the Windows SDK or pass -MSBuildPath.' }

& $MSBuildPath (Join-Path $PSScriptRoot 'Autopickup.sln') /nologo /m /v:minimal /p:Platform=x64 /p:Configuration=Release
if ($LASTEXITCODE -ne 0) { throw "Autopickup build failed ($LASTEXITCODE)." }

& (Join-Path $PSScriptRoot 'publish.ps1')
