# JumpGame

A simple 5-level jumping game built in Unreal Engine 5 (C++).

## What it is

- 3rd-person platformer with double-jump
- 5 hand-crafted procedural levels of increasing difficulty
- Levels build themselves at runtime from C++ — no asset placement required in editor
- Reach the spinning pillar at the end of each level to advance

## Levels

| # | Theme |
|---|---|
| 1 | Tutorial — three simple gaps to clear |
| 2 | Hurdles — static walls of increasing height to jump over |
| 3 | Moving platforms over a chasm |
| 4 | Vertical zigzag climb |
| 5 | Combination of all of the above |

## Setup (~2 minutes after install)

You need **Unreal Engine 5.4+** installed via Epic Games Launcher (or built from source). On Mac you also need Xcode.

### Step 1 — Open the project
1. Right-click `JumpGame.uproject` → **Switch Unreal Engine version** → pick your installed UE 5.4 / 5.5 / 5.6
2. Double-click `JumpGame.uproject`
3. UE will prompt to build C++ — click **Yes**. First build takes a few minutes.

### Step 2 — Create the empty map (one-time, ~30 seconds)
The project expects a map at `/Game/MainLevel`. UE doesn't ship one, so create it:

1. Editor → **File → New Level → Empty Level** (the option with no skybox)
2. **File → Save Current Level As…** → name it `MainLevel` → save into the `Content/` root
3. **Project Settings → Maps & Modes** → confirm:
   - Editor Startup Map = `MainLevel`
   - Game Default Map = `MainLevel`
   - Default GameMode = `JumpGameMode`
   (these are pre-configured in `DefaultEngine.ini` but may need re-selecting)

### Step 3 — Play
Hit **Play** (Alt+P) in the editor. The game mode procedurally builds Level 1 around you and respawns the character at the start.

Controls:
- **WASD / arrow keys** — move
- **Space** — jump (press twice for double-jump)
- Walk into the spinning pillar to advance to the next level
- Falling into the void respawns you at the level start

## Project layout

```
JumpGame/
├── JumpGame.uproject              project descriptor
├── Config/
│   ├── DefaultEngine.ini          renderer + default map + GameMode
│   ├── DefaultGame.ini            project metadata
│   └── DefaultInput.ini           WASD + Space + gamepad bindings
├── Content/                       empty — you create MainLevel.umap here
└── Source/
    ├── JumpGame.Target.cs
    ├── JumpGameEditor.Target.cs
    └── JumpGame/
        ├── JumpGame.Build.cs
        ├── JumpGame.{h,cpp}        module
        ├── JumpCharacter.{h,cpp}   pawn — capsule + camera + double-jump
        ├── JumpGameMode.{h,cpp}    spawns lighting, owns level state
        ├── LevelBuilder.{h,cpp}    procedural geometry for each of 5 levels
        ├── Obstacle.{h,cpp}        static or moving wall/platform
        ├── KillZone.{h,cpp}        invisible volume that respawns the player
        ├── LevelGoal.{h,cpp}       spinning pillar — triggers next level
        └── JumpHUD.{h,cpp}         level number + control hints
```

## How it works

- `AJumpGameMode::BeginPlay` spawns a directional light + sky light, then calls `LoadLevel(1)`
- `ULevelBuilder::BuildLevel(N, ...)` spawns platforms, obstacles, kill zones, and a goal for level `N` and returns the player start position
- Walking into the goal triggers `AdvanceLevel`, which destroys the current level's actors and builds the next one in the same world — no map loading
- Falling off triggers `KillZone::OnOverlap` → `RespawnPlayer` (teleports back to the level start, zeroes velocity)

## Tuning

All gameplay tuning is in C++ — no asset bashing needed.

- **Jump feel** — `JumpCharacter.cpp` constructor: `JumpZVelocity` (700), `MaxWalkSpeed` (800), `GravityScale` (1.0), `JumpMaxCount` (2)
- **Level layout** — `LevelBuilder.cpp`: each `BuildLevelN` function lays out platforms by world coordinate. X is forward, Y is sideways, Z is up. Cube mesh is 100 units; scale (10, 5, 0.5) = 1000×500×50 unit platform.
- **Obstacle speed** — pass `Speed` arg to `SpawnObstacle`. Speed is units/sec along the move vector.

## Visual caveat (since this was written without a UE install to test in)

- All geometry uses `/Engine/BasicShapes/Cube` and `/Engine/BasicShapes/Cylinder` — these ship with every UE install, so no asset packaging is needed
- All meshes use the default gray engine material. To color them, swap in a colored material in `LevelBuilder.cpp::SpawnPlatform/SpawnObstacle`.
- The sky is empty/black. To add a sky, drag a `BP_Sky_Sphere` from `Engine Content → Engine/Maps/Templates` into the level (or place an `ASkyAtmosphere` actor in the map after creating it).

## Troubleshooting

**"Module 'JumpGame' could not be loaded" on first open**
The C++ failed to compile. Open the project from a terminal: `UnrealEditor.app/Contents/MacOS/UnrealEditor /path/to/JumpGame.uproject -log` and read the error in the log. Most likely a UE-version API drift (the code targets 5.4 — 5.5 / 5.6 should also work but if a UPROPERTY macro changed, fix it there).

**Character spawns and immediately falls forever**
The `MainLevel` map either doesn't exist, has no GameMode override, or wasn't loaded. Confirm Project Settings → Maps & Modes → Default GameMode = `JumpGameMode`.

**Everything is pitch black**
Light didn't spawn. Check the Output Log for "SpawnActor failed" warnings around `ADirectionalLight`. As a fallback, drop a Directional Light + Sky Light into `MainLevel.umap` manually.

**Player walks off the side of a platform and falls forever**
The kill zones are 5000×5000 units wide and centered on each level — you should land in one. If you somehow miss, hit Esc, then Play again — the GameMode rebuilds Level 1.

**"BindAxis/BindAction is deprecated" warnings**
UE 5.x prefers Enhanced Input. The legacy axis/action bindings still work — these are warnings, not errors. Migrating to Enhanced Input would require IA_*.uasset files which can't be authored by hand.

## What was deliberately skipped (and why)

- **Enhanced Input** — requires `.uasset` Input Action files that can only be created in the editor. Legacy `BindAxis`/`BindAction` works without assets.
- **Custom meshes / materials** — same reason. Engine BasicShapes are guaranteed to be present.
- **Animation** — would need a SkeletalMesh + AnimBlueprint asset. The character is a tinted cube glued to the capsule.
- **Sound** — no `.wav` assets included. Add `UAudioComponent` + `USoundCue` asset references where you want them.
- **Saved progress / level select** — single-session game. Add a `USaveGame` subclass if you want persistence.
