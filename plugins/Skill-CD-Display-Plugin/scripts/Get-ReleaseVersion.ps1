param([string]$ProjectRoot=(Split-Path -Parent $PSScriptRoot))
$ErrorActionPreference='Stop'
$config=[IO.File]::ReadAllText((Join-Path $ProjectRoot 'config.ini'))
$general=[regex]::Matches($config,'(?ms)^\[General\][ \t]*\r?\n(?<body>.*?)(?=^\[|\z)')
if ($general.Count -ne 1) { throw 'Expected exactly one [General] section in config.ini.' }
$body=$general[0].Groups['body'].Value
$files=[regex]::Matches($body,'(?m)^File[ \t]*=([^\r\n]*)')
if ($files.Count -ne 1 -or $files[0].Groups[1].Value.Trim() -cne 'DisplayCD.dll') { throw 'Expected File = DisplayCD.dll.' }
$values=[regex]::Matches($body,'(?m)^Version[ \t]*=([^\r\n]*)')
if ($values.Count -ne 1) { throw 'Expected exactly one General.Version in config.ini.' }
$version=$values[0].Groups[1].Value.Trim()
if ($version -cnotmatch '^(0|[1-9][0-9]{0,4})(\.(0|[1-9][0-9]{0,4})){2}$' -or
    ($version.Split('.') | Where-Object { [int]$_ -gt 65535 })) {
    throw 'General.Version must be major.minor.patch with components in 0..65535.'
}
[pscustomobject]@{ Version=$version; Tag="v$version" }
