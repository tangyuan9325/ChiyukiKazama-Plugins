param([string]$ArchivePath)
$ErrorActionPreference = 'Stop'
if ($PSVersionTable.PSVersion.Major -lt 6) {
    Add-Type -AssemblyName System.IO.Compression, System.IO.Compression.FileSystem
}
$root = Split-Path -Parent $PSScriptRoot
$version = (& (Join-Path $PSScriptRoot 'Get-ReleaseVersion.ps1')).Version
if (!$ArchivePath) { $ArchivePath = Join-Path $root "dist/Autopickup-$version.zip" }
$archive = (Resolve-Path -LiteralPath $ArchivePath).Path
$dll = Join-Path $root 'bin/x64/Release/Autopickup.dll'
$expected = @{
    'Autopickup.dll' = $dll
    'config.ini' = Join-Path $root 'config.ini'
}
$zip = [IO.Compression.ZipFile]::OpenRead($archive)
try {
    if ($zip.Entries.Count -ne 2 -or (Compare-Object @($expected.Keys) @($zip.Entries.FullName) -CaseSensitive)) {
        throw 'ZIP must contain only Autopickup.dll and config.ini at its root.'
    }
    foreach ($name in $expected.Keys) {
        $stream = $zip.GetEntry($name).Open()
        try {
            if ((Get-FileHash -InputStream $stream).Hash -ne (Get-FileHash -LiteralPath $expected[$name]).Hash) {
                throw "Packaged file differs from build input: $name"
            }
        } finally { $stream.Dispose() }
    }
} finally { $zip.Dispose() }

$bytes = [IO.File]::ReadAllBytes($dll)
$pe = [BitConverter]::ToInt32($bytes, 60)
if ($pe -lt 64 -or $pe + 24 -gt $bytes.Length -or [BitConverter]::ToUInt32($bytes, $pe) -ne 0x4550 -or
    [BitConverter]::ToUInt16($bytes, $pe + 4) -ne 0x8664 -or
    !([BitConverter]::ToUInt16($bytes, $pe + 22) -band 0x2000)) { throw 'Expected a Windows x64 DLL.' }
$info = [Diagnostics.FileVersionInfo]::GetVersionInfo($dll)
if ($info.OriginalFilename -cne 'Autopickup.dll' -or $info.FileVersion -cne $version -or
    $info.ProductVersion -cne $version) { throw 'DLL identity or version mismatch.' }
$notice = [IO.File]::ReadAllText((Join-Path $root 'vendor/minhook/LICENSE.txt'))
if (!$notice -or ![Text.Encoding]::ASCII.GetString($bytes).Contains($notice)) {
    throw 'MinHook notices missing from DLL resources.'
}
Write-Host "Verified Autopickup $version  $archive"
