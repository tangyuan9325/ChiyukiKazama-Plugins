param([string]$OutputDirectory = (Join-Path $PSScriptRoot 'dist'))
$ErrorActionPreference = 'Stop'
if ($PSVersionTable.PSVersion.Major -lt 6) {
    Add-Type -AssemblyName System.IO.Compression, System.IO.Compression.FileSystem
}

$version = (& (Join-Path $PSScriptRoot 'scripts/Get-ReleaseVersion.ps1')).Version
$dll = Join-Path $PSScriptRoot 'bin/x64/Release/Autopickup.dll'
$config = Join-Path $PSScriptRoot 'config.ini'
$info = [Diagnostics.FileVersionInfo]::GetVersionInfo($dll)
if ($info.OriginalFilename -cne 'Autopickup.dll' -or $info.FileVersion -cne $version -or
    $info.ProductVersion -cne $version) {
    throw 'Rebuild Release x64 before packaging. DLL identity or version differs from config.ini.'
}

$directory = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($OutputDirectory)
[void][IO.Directory]::CreateDirectory($directory)
$archive = Join-Path $directory "Autopickup-$version.zip"
# Only package these two files. Never include a user's edited output INI or runtime state.
$stream = [IO.File]::Create($archive)
try {
    $zip = [IO.Compression.ZipArchive]::new($stream, [IO.Compression.ZipArchiveMode]::Create)
    try {
        [void][IO.Compression.ZipFileExtensions]::CreateEntryFromFile($zip, $dll, 'Autopickup.dll')
        [void][IO.Compression.ZipFileExtensions]::CreateEntryFromFile($zip, $config, 'config.ini')
    } finally { $zip.Dispose() }
} finally { $stream.Dispose() }

& (Join-Path $PSScriptRoot 'scripts/Verify-Release.ps1') -ArchivePath $archive
