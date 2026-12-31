param(
    [Parameter(Mandatory)][string]$ExpectedVersion,
    [string]$Directory=(Join-Path (Split-Path -Parent $PSScriptRoot) 'dist'),
    [switch]$RequireCompression
)
$ErrorActionPreference='Stop'
$version=(& (Join-Path $PSScriptRoot 'Get-ReleaseVersion.ps1')).Version
$hashes=Get-Content -LiteralPath (Join-Path $Directory 'package-hashes.json') -Raw | ConvertFrom-Json
if ($version -cne $ExpectedVersion -or $hashes.version -cne $version) { throw 'Release versions differ.' }
if ($hashes.archive_file_name -cne "DisplayCD-$version.zip") { throw 'Release archive name differs.' }
$archive=Join-Path $Directory $hashes.archive_file_name
if ((Get-FileHash -LiteralPath $archive -Algorithm SHA256).Hash -ne $hashes.archive_sha256) { throw 'Archive checksum mismatch.' }
$zip=[IO.Compression.ZipFile]::OpenRead([IO.Path]::GetFullPath($archive))
try {
    $expected=@('DisplayCD.dll','config.ini')
    if ($zip.Entries.Count -ne 2 -or @(Compare-Object $expected @($zip.Entries.FullName) -CaseSensitive).Count) {
        throw 'ZIP must contain root-level DisplayCD.dll and config.ini only; do not wrap them in a version directory.'
    }
    $stream=$zip.GetEntry('DisplayCD.dll').Open()
    $memory=[IO.MemoryStream]::new()
    try { $stream.CopyTo($memory); $dll=$memory.ToArray() } finally { $stream.Dispose(); $memory.Dispose() }
    $dllHash=[Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($dll)).ToLowerInvariant()
    if ($dllHash -ne $hashes.dll_sha256) { throw 'Packaged DLL checksum mismatch.' }
    if ($dll.Length -lt 64 -or [Text.Encoding]::ASCII.GetString($dll,0,2) -ne 'MZ') { throw 'Invalid DLL DOS header.' }
    $pe=[BitConverter]::ToInt32($dll,60)
    if ($pe -lt 0 -or $pe+26 -ge $dll.Length -or [BitConverter]::ToUInt32($dll,$pe) -ne 0x4550 -or
        [BitConverter]::ToUInt16($dll,$pe+4) -ne 0x8664 -or -not ([BitConverter]::ToUInt16($dll,$pe+22) -band 0x2000)) { throw 'Release DLL is not an x64 PE DLL.' }
    $stream=$zip.GetEntry('config.ini').Open()
    try { $configHash=(Get-FileHash -InputStream $stream -Algorithm SHA256).Hash } finally { $stream.Dispose() }
    $source=Join-Path (Split-Path -Parent $PSScriptRoot) 'config.ini'
    if ($configHash -cne (Get-FileHash -LiteralPath $source -Algorithm SHA256).Hash) { throw 'Packaged config.ini differs from repository defaults.' }
} finally { $zip.Dispose() }
$compressionPath=Join-Path $Directory 'compression.json'
if ($RequireCompression -and -not (Test-Path -LiteralPath $compressionPath)) { throw 'Compression verification record is missing.' }
if (Test-Path -LiteralPath $compressionPath) {
    $compression=Get-Content -LiteralPath $compressionPath -Raw | ConvertFrom-Json
    if (-not $compression.integrity_test_passed -or -not $compression.decompression_test_passed -or
        -not $compression.load_test_passed -or $compression.compressed_sha256 -ne $hashes.dll_sha256 -or
        $compression.compressed_bytes -ge $compression.original_bytes) { throw 'Compressed DLL verification differs.' }
}
Write-Output "Verified release $ExpectedVersion, x64 DLL, package contents and SHA256."
