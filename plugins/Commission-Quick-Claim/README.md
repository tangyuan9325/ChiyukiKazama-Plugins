# CommissionQuickClaim

A Genshin Impact daily commission reward quick-claim plugin. After injection and loading, press the hotkey while the game is in the foreground to start a two-stage claim. At least 600 ms must elapse between stages.

The plugin constructs and sends requests on the game's update thread using an independent C++ implementation.

This implementation is shared in the belief that even small conveniences benefit from open, inspectable foundations. We hope that future improvements will keep that openness intact, allowing the knowledge behind the feature to remain accessible to everyone who uses, studies, or builds upon it.

## Features

- Configurable claim hotkey, defaulting to F9. Holding the key does not trigger repeated claims.
- Key selection through a dropdown list, with direct virtual-key code input also supported.
- Additional key presses during the two-stage operation are ignored and logged as busy. If the client object becomes invalid, the pending second stage is canceled.
- Checks the game build and function signatures before initialization. If they do not match, the claim backend is not enabled.
- Writes operation status and failure reasons to `CommissionQuickClaim.log` next to the DLL.

## Build

Requires Windows x64, Visual Studio C++ Build Tools, and the Windows SDK. The project uses C++20 and defaults to the **v143** platform toolset. MinHook source is included in the repository.

Open `CommissionQuickClaim.sln` in Visual Studio and build the `Release | x64` configuration. Alternatively, run the following from a Visual Studio Developer Command Prompt:

```powershell
msbuild CommissionQuickClaim.sln /m /p:Configuration=Release /p:Platform=x64
```

If your Visual Studio 2026 environment only has the v145 toolset, add `/p:PlatformToolset=v145` to the command.

The output is written to `bin/x64/Release/`:

- `CommissionQuickClaim.dll`
- `config.ini` (copied when missing; rebuilding preserves an existing configuration)

## Installation and Use

Example directory layout:

```text
Plugins/
└── CommissionQuickClaim/
    ├── config.ini
    └── CommissionQuickClaim.dll
```

Copy the DLL and the supplied `config.ini` into the same plugin folder before loading the plugin through an injector.

Default `config.ini`:

```ini
[General]
Name = CommissionQuickClaim
Description = F9 quick claim with two-stage dispatch and status logging
File = CommissionQuickClaim.dll
Version = 0.2.0
License = AGPLv3

[ClaimAllKey]
Name = Claim All Hotkey
Type = key
Description = Select a key or enter a decimal Windows virtual-key code (1-254). Default: F9 (120). Restart the game after changes.
Value = 120
```

Restart the game for configuration changes to take effect. The plugin creates the same default configuration if one is missing.

The plugin initializes automatically after it is loaded into `YuanShen.exe`. The DLL does not need to be run with administrator privileges; loading permissions are handled by the injector.

## Project Structure

```text
CommissionQuickClaim.sln       Visual Studio solution
CommissionQuickClaim.vcxproj   x64 DLL project
CommissionQuickClaim.cpp       Configuration, claim scheduling, game backend, update hook, and status logging
config.ini                     Default plugin configuration with a selectable keyboard hotkey
vendor/minhook/                MinHook source, project, and license
```

See [vendor/minhook/LICENSE.txt](vendor/minhook/LICENSE.txt) for the MinHook license.
