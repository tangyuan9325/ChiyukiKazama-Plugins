#requires -Version 7.0
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
. (Join-Path $root 'scripts/Release.Common.ps1')
$sourceConfig = [IO.File]::ReadAllText((Join-Path $root 'config.ini'))
$fixture = Join-Path $root ('obj/release-context-test-' + [guid]::NewGuid().ToString('N'))
$fixtureConfig = Join-Path $fixture 'config.ini'
[IO.Directory]::CreateDirectory($fixture) | Out-Null

function Assert-Rejected([string]$Text, [string]$MessagePattern) {
    [IO.File]::WriteAllText($fixtureConfig, $Text)
    try { Get-ReleaseContext $fixture | Out-Null }
    catch {
        if ($_.Exception.Message -notmatch $MessagePattern) { throw }
        return
    }
    throw "Invalid fixture was accepted (expected: $MessagePattern)."
}

try {
    [IO.File]::WriteAllText($fixtureConfig, $sourceConfig)
    $base = (Read-Ini $sourceConfig).General.Version
    $release = Get-ReleaseContext $fixture
    if ($release.Version -cne $base -or $release.Config -cne $sourceConfig) { throw 'Repository defaults changed.' }

    $featureConfig = @"
[General]
File = GamepadCustomPlugin.dll
Version = 2.3.4
GameVersion = 7.3

[MapBinding]
Type = bool
Value = 0

[ReleaseTestSetting]
Version = 8.8.8
Type = bool
Value = 1
"@
    [IO.File]::WriteAllText($fixtureConfig, $featureConfig)
    $release = Get-ReleaseContext $fixture
    $resolved = & (Join-Path $root 'scripts/Get-ReleaseVersion.ps1') -ProjectRoot $fixture
    if ($resolved.Version -cne '2.3.4' -or $resolved.Tag -cne 'v2.3.4' -or
        $release.ArchiveName -cne 'GamepadCustomPlugin-2.3.4.zip' -or
        $release.Config -cne $featureConfig -or [IO.File]::ReadAllText($fixtureConfig) -cne $featureConfig) {
        throw 'Only General.Version should set the release version. Other settings must be preserved.'
    }
    Assert-Rejected ($featureConfig.Replace('GamepadCustomPlugin.dll', 'Other.dll')) 'DLL filename'
    Assert-Rejected ($featureConfig.Replace('2.3.4', '1.2.3.4')) 'major.minor.patch'
    Assert-Rejected ($featureConfig.Replace('2.3.4', '1.2.65536')) '0..65535'
    Assert-Rejected ($featureConfig.Replace('GameVersion = 7.3', 'Version = 1.0.0')) 'Duplicate INI key'
    Write-Output 'Release context checks passed: configuration, versions, identity and unchanged sources.'
} finally {
    if (Test-Path -LiteralPath $fixtureConfig) { Remove-Item -LiteralPath $fixtureConfig }
    Remove-Item -LiteralPath $fixture
    if (Test-Path -LiteralPath $fixture) { throw 'Release context test fixture was not removed.' }
}
