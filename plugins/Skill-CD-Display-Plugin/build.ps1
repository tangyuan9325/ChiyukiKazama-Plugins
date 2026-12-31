param([ValidateSet('Release','Debug')][string]$Configuration='Release', [string]$MSBuildPath='')
$ErrorActionPreference='Stop'
$version=(& (Join-Path $PSScriptRoot 'scripts/Get-ReleaseVersion.ps1')).Version
if (-not $MSBuildPath) {
    $command=Get-Command MSBuild.exe -ErrorAction SilentlyContinue
    if ($command) { $MSBuildPath=$command.Source }
    elseif (Test-Path -LiteralPath 'C:\VSTool\VSBuildTools2026\MSBuild\Current\Bin\MSBuild.exe') {
        $MSBuildPath='C:\VSTool\VSBuildTools2026\MSBuild\Current\Bin\MSBuild.exe'
    } else { throw 'Install the Visual Studio C++ tools and Windows SDK, or pass -MSBuildPath.' }
}
& $MSBuildPath (Join-Path $PSScriptRoot 'DisplayCD.sln') /m "/p:Configuration=$Configuration" /p:Platform=x64 /nologo /v:minimal
if ($LASTEXITCODE -ne 0) { throw "DisplayCD build failed ($LASTEXITCODE)." }
$dll=Join-Path $PSScriptRoot "bin/x64/$Configuration/DisplayCD.dll"
$info=[Diagnostics.FileVersionInfo]::GetVersionInfo($dll)
if ($info.ProductVersion -cne $version -or $info.FileVersion -cne $version) { throw 'Built DLL version differs from config.ini.' }
