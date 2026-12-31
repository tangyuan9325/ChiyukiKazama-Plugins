$ErrorActionPreference = 'Stop'
$ini = [IO.File]::ReadAllText((Join-Path (Split-Path -Parent $PSScriptRoot) 'config.ini'))
$sections = [regex]::Matches($ini, '(?ms)^\[General\][ \t]*\r?\n(.*?)(?=^\[|\z)')
if ($sections.Count -ne 1) { throw 'Expected exactly one [General] section.' }
$general = $sections[0].Groups[1].Value
$files = [regex]::Matches($general, '(?m)^File[ \t]*=([^\r\n]*)')
if ($files.Count -ne 1 -or $files[0].Groups[1].Value.Trim() -cne 'Autopickup.dll') {
    throw 'Expected File = Autopickup.dll.'
}
$lines = [regex]::Matches($general, '(?m)^Version[ \t]*=([^\r\n]*)')
if ($lines.Count -ne 1) { throw 'Expected one General.Version in config.ini.' }
$version = $lines[0].Groups[1].Value.Trim()
if ($version -cnotmatch '^(0|[1-9][0-9]{0,4})(\.(0|[1-9][0-9]{0,4})){2}$' -or
    ($version.Split('.') | Where-Object { [int]$_ -gt 65535 })) {
    throw 'Version must be major.minor.patch with components in 0..65535.'
}
[pscustomobject]@{ Version = $version; Tag = "v$version" }
