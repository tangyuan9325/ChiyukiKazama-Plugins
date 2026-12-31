param(
    [string]$OutputDirectory=(Join-Path $PSScriptRoot 'dist'),
    [string]$DllPath=(Join-Path $PSScriptRoot 'bin/x64/Release/DisplayCD.dll')
)
$ErrorActionPreference='Stop'
$version=(& (Join-Path $PSScriptRoot 'scripts/Get-ReleaseVersion.ps1')).Version
$dll=(Resolve-Path -LiteralPath $DllPath).Path
$info=[Diagnostics.FileVersionInfo]::GetVersionInfo($dll)
if ($info.OriginalFilename -cne 'DisplayCD.dll' -or $info.ProductVersion -cne $version -or $info.FileVersion -cne $version) {
    throw 'DLL identity or version differs from config.ini. Rebuild Release x64 before packaging.'
}
$output=[IO.Path]::GetFullPath($OutputDirectory)
[IO.Directory]::CreateDirectory($output) | Out-Null
$archive=Join-Path $output "DisplayCD-$version.zip"
if (Test-Path -LiteralPath $archive) { throw "Release archive already exists: $archive" }
$zip=[IO.Compression.ZipFile]::Open($archive,[IO.Compression.ZipArchiveMode]::Create)
try {
    [IO.Compression.ZipFileExtensions]::CreateEntryFromFile($zip,$dll,'DisplayCD.dll') | Out-Null
    [IO.Compression.ZipFileExtensions]::CreateEntryFromFile($zip,(Join-Path $PSScriptRoot 'config.ini'),'config.ini') | Out-Null
} finally { $zip.Dispose() }
$compression=Join-Path (Split-Path -Parent $dll) 'compression.json'
if (Test-Path -LiteralPath $compression) { Copy-Item -LiteralPath $compression -Destination $output }
[ordered]@{
    version=$version
    archive_file_name=[IO.Path]::GetFileName($archive)
    archive_sha256=(Get-FileHash -LiteralPath $archive -Algorithm SHA256).Hash.ToLowerInvariant()
    dll_sha256=(Get-FileHash -LiteralPath $dll -Algorithm SHA256).Hash.ToLowerInvariant()
} | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $output 'package-hashes.json') -Encoding utf8
& (Join-Path $PSScriptRoot 'scripts/Verify-Release.ps1') -ExpectedVersion $version -Directory $output
Get-Item -LiteralPath $archive
