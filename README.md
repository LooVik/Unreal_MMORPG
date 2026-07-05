# Unreal MMORPG

A **C++-first** Unreal Engine 5.8 MMORPG starter project. All core gameplay systems are native C++ classes — no Blueprint logic required.

## Prerequisites

1. **Unreal Engine 5.8** — install from Epic Games Launcher (Library → Engine Versions)
2. **Visual Studio Code** — your code editor
3. **MSVC compiler** — required to build UE C++ even when using VS Code (VS Code is only the editor):
   - Install **Visual Studio Build Tools 2022** (free) — [download](https://visualstudio.microsoft.com/visual-cpp-build-tools/)
   - Or install **Visual Studio 2022** with *Desktop development with C++*
   - UE 5.8 requires **MSVC v14.50** (Visual Studio 17.8+) and the **Windows 10/11 SDK**

> VS Code edits and debugs your code; Unreal Build Tool still compiles with MSVC in the background. You do **not** need the full Visual Studio IDE — only the C++ build tools.

### Recommended VS Code extensions

- [C/C++](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cpptools) — build tasks and debugging
- Optional: [Unreal Engine VS Code Helper](https://marketplace.visualstudio.com/items?itemName=stickoking.ue-vscode-helper) — IntelliSense tuning after project generation

## Quick start

1. Install UE 5.8 from Epic Games Launcher.
2. Generate VS Code project files:

```bat
Scripts\GenerateProjectFiles.bat
```

3. Open `Unreal_MMORPG.code-workspace` in VS Code (not just the folder).
4. In VS Code: **Run and Debug** → select **Launch Unreal_MMORPGEditor (Development)** → press **F5** (first run compiles C++).

**Alternative:** double-click `Unreal_MMORPG.uproject` to open the Unreal Editor directly — it compiles C++ on first launch.

> If your engine is not at `D:\UE_5.8`, edit `UE_ROOT` in the `Scripts\` batch files.

## Project structure

```
Source/Unreal_MMORPG/
├── Public/
│   ├── Core/
│   │   ├── MMORPGGameInstance.h    # Sessions, host/join
│   │   ├── MMORPGGameMode.h        # Server rules, spawning
│   │   ├── MMORPGGameState.h       # Replicated world state
│   │   └── MMORPGPlayerState.h     # Level, health, player data
│   ├── Character/
│   │   └── MMORPGCharacter.h       # Third-person movement + camera
│   └── Player/
│       └── MMORPGPlayerController.h
└── Private/                        # Matching .cpp implementations
```

## C++-only defaults

| Setting | C++ class |
|---------|-----------|
| Game Instance | `UMMORPGGameInstance` |
| Game Mode | `AMMORPGGameMode` |
| Game State | `AMMORPGGameState` |
| Player State | `AMMORPGPlayerState` |
| Default Pawn | `AMMORPGCharacter` |
| Player Controller | `AMMORPGPlayerController` |

Input is bound in C++ via `DefaultInput.ini` (WASD, mouse look, Space to jump). No Blueprint input assets needed.

## VS Code workflow

| Task | How |
|------|-----|
| Generate IntelliSense / launch configs | `Scripts\GenerateProjectFiles.bat` |
| Build from terminal | `Scripts\BuildEditor.bat` |
| Build + launch editor | VS Code **F5** (after generating project files) |
| Regenerate after adding C++ files | Run `GenerateProjectFiles.bat` again, or in Unreal Editor: **Tools → Refresh Visual Studio Code Project** |

The project is configured to use VS Code as the default source editor (`Config/DefaultEditor.ini`).

Optional: copy `Scripts\BuildConfiguration.xml.example` to `%APPDATA%\Unreal Engine\UnrealBuildTool\BuildConfiguration.xml` so UE always generates VS Code files (not `.sln`).

## Testing multiplayer locally

**Host (listen server):**

```bat
UnrealEditor.exe "D:\UnrealMMORPG\Unreal_MMORPG\Unreal_MMORPG.uproject" /Game/Maps/YourMap -listen
```

**Client:**

```bat
UnrealEditor.exe "D:\UnrealMMORPG\Unreal_MMORPG\Unreal_MMORPG.uproject" 127.0.0.1
```

Or in-editor: **Play → Number of Players → 2**, with **Net Mode: Play As Listen Server**.

## Next steps

- Add a persistent map under `Content/Maps/` and set it in `Config/DefaultEngine.ini`
- Add a skeletal mesh to `AMMORPGCharacter` in C++ (`ConstructorHelpers` or runtime load)
- Build UI with `UUserWidget` subclasses in C++ (UMG works without Blueprint graphs)
- Extend `AMMORPGPlayerState` for inventory, stats, guild data (all replicated on server)

## Notes

- The character spawns as a capsule with a third-person camera until you assign a mesh.
- `OnlineSubsystem` is included for session hosting; LAN works out of the box. Dedicated server + Steam/EOS requires additional Online Subsystem plugin config.
- If IntelliSense shows red squiggles, run `GenerateProjectFiles.bat` and open the `.code-workspace` file (not the folder alone).
