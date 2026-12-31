param([string]$ProjectRoot = (Split-Path -Parent $PSScriptRoot))
. (Join-Path $PSScriptRoot 'Release.Common.ps1')
$release = Get-ReleaseContext $ProjectRoot
[pscustomobject]@{ Version = $release.Version; Tag = $release.Tag }
