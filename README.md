# Chili Con Carnage - Remastered Controls v1.5.2

One PRX for **Chili Con Carnage** on PPSSPP and PS Vita with Adrenaline. Move and strafe with the left stick and control the camera with the right stick. The right stick also aims during mounted sequences such as Nice Wheels. Driving uses the original buttons and a right-stick camera by default.

Supports **Europe (ULES-00629 v1.00)** and **USA (ULUS-10216 v1.02)**. The same PRX selects the matching layout automatically. Earlier versions were tested on Vita with Adrenaline. TO and Custom have passed host tests for both regions. Vita gameplay testing for these layouts is pending.

> **AI disclosure** — AI was used to help develop this plugin.

## Installation

Download [ccc_remastered-v1.5.2.zip](https://github.com/Ardetis/RemasteredControls_Chili-Con-Carnage_psp/releases/download/v1.5.2/ccc_remastered-v1.5.2.zip) and extract it. Both platforms (Adrenaline and PPSSPP) use the same `ccc_remastered.prx`, `ccc_remastered.ini` and `ccc_remastered_custom.ini`. The plugin detects PPSSPP at startup. Use a fresh game launch after installing or updating, since save states can retain old plugin code.

### PPSSPP

1. Close the game and open PPSSPP's memory stick folder. Back up any existing Chili plugin folder and remove the older preview from the plugins directory.
2. Create `PSP/PLUGINS/Chili/` and copy **ccc_remastered.prx**, **ccc_remastered.ini**, **ccc_remastered_custom.ini** and **plugin.ini** into it. Match the capitalization exactly. Install only one copy.
3. Enable plugins in PPSSPP. Map your left stick to the normal analog directions and your right stick to RightAn.Up, RightAn.Down, RightAn.Left and RightAn.Right. Clear any conflicting face-button bindings.
4. Launch the game. For modern controls, choose **Profile Options > Settings > Button Layout > B** from the main menu.

### Adrenaline on PS Vita

1. Close Adrenaline. Back up your save and any existing plugin files. Disable other camera plugins for this game.
2. Copy the release files `ccc_remastered.prx`, `ccc_remastered.ini` and `ccc_remastered_custom.ini` into the active PSP memory stick's `seplugins` folder, usually `ux0:pspemu/seplugins/`. If building from source, all three files will be in `src/` after compilation.
3. Add the following line once to `seplugins/game.txt`. Preserve the other entries.

   ```text
   ms0:/seplugins/ccc_remastered.prx 1
   ```

4. Start the game without loading a save state. For modern controls, press Square at the main menu and choose **Profile Options > Settings > Button Layout > B**.

To disable the entire plugin, close Adrenaline and change the last digit of the entry in `game.txt` to `0`. Use the same step if the game fails to start.

## Layouts

Select **Button Layout B** in the game to use remapped buttons. Layout A keeps its original buttons. In `ccc_remastered.ini`, set `Layout` independently under `[Controls]` and `[Vehicle]`. The vehicle setting also determines how you enter a vehicle. Camera settings work with every layout.

| Layout | On foot | Driving |
| --- | --- | --- |
| `Original` | Native PSP buttons | **Default**. Cross enters, Circle exits, stick up/down drives |
| `ModernB` | **Default**. L aims for headshots, Square reloads, Triangle uses Loco | Cross accelerates, Square brakes, Circle slides, Triangle enters and exits, L + Triangle performs a stunt exit |
| `TO` | Inspired by Total Overdose. L dodges, double L reverses the dodge, Cross jumps, Square aims for headshots, Triangle reloads, D-pad Up uses Loco | Same as ModernB with L + R for stunt exit. Holding L reserves R for the stunt |
| `Custom` | Edit `[OnFoot]` in the custom INI | Edit `[Vehicle]` in the custom INI |

### Custom bindings

Set either or both layouts to `Custom`. Edit [ccc_remastered_custom.ini](src/ccc_remastered_custom.ini) beside the PRX and restart the game. The sample starts with TO. To exchange acceleration and braking, change both lines in the existing vehicle section to `Accelerate = Square` and `Brake = Cross`.

- Keep every action in the selected section and use each listed button once. Names are case-sensitive. A missing file, duplicate button or invalid assignment restores Original for the affected section.
- On foot, assign Triangle to Reload or Loco. With remapped vehicle controls, Triangle enters a nearby vehicle instead. Circle targets and opens quick-select, Cross handles ordinary interactions and D-pad Down rewinds.
- In vehicles, L prepares a stunt. Set `StuntExit` to L plus the physical Shoot or Exit button, such as `L+R`. Update this combination when swapping those buttons. D-pad Up/Down operates equipment and stick down handles wheelies. One button cycles weapons forward.
- Dynamic prompts update supported help text and the entry marker. Menu legends and quick-select shortcuts stay native.

## Configuration

Edit `ccc_remastered.ini` in the installation folder for your platform and restart the game.

**Upgrading from v1.5.1?** Replace the PRX and keep both INI files. To keep the camera tilted up or down while walking, add `HoldPitch = 1` under `[Camera]` in `ccc_remastered.ini`. The bundled INI enables it by default. If the key is missing, the game still levels the camera as you move.

```ini
[Plugin]
Active = 1
Logging = 0

[Camera]
HorizontalSensitivity = 100
VerticalSensitivity = 100
Deadzone = 20
HoldPitch = 1
InvertX = 0
InvertY = 0

[Controls]
Layout = ModernB
DynamicPrompts = 1

[Vehicle]
Layout = Original
RightStickCamera = 1
AutoCenter = 1
AutoCenterDelayMs = 750
InvertX = 1
InvertY = 0
```

| Setting | Effect |
| --- | --- |
| Active | 1 enables the patch. 0 skips game hooks and controller sampling. |
| Logging | 1 writes a startup log to `ms0:/PSP/ccc_remastered.log`. 0 leaves any existing log untouched. |
| HorizontalSensitivity, VerticalSensitivity | 0–400 percent per axis. 100 is normal speed. 0 disables the axis. |
| HoldPitch | 1 keeps the vertical camera angle when you release the right stick and walk on foot. 0 restores automatic leveling. Driving uses its own AutoCenter setting. |
| Deadzone | 0–95 percent per axis. Increase this if the camera drifts. |
| InvertX, InvertY | 1 reverses that camera axis. 0 keeps the usual direction. |
| Controls Layout | Selects the on-foot layout. The legacy `ModernControls` key is read only when Layout is absent. |
| DynamicPrompts | 1 updates supported tutorial icons and the vehicle entry marker to match active remaps. 0 keeps stock prompts. |
| Vehicle Layout | Selects vehicle controls independently of the on-foot layout. |
| RightStickCamera | 1 enables the driving camera with any vehicle layout. 0 restores the stock camera. |
| AutoCenter | 1 returns the view behind the vehicle after release. 0 holds the angle. |
| AutoCenterDelayMs | Wait 0–10000 ms before recentring. Moving the stick restarts the delay. |
| Vehicle InvertX / InvertY | Reverse each driving axis independently. Driving shares sensitivity and deadzone with [Camera]. |

When logging is enabled, each plugin startup replaces the previous log, including launches of other games under Adrenaline. Copy it before opening another game. Look for `Installed ULES00629` or `Installed ULUS10216` to confirm installation.

## Layout B with modern controls

[Compare original layouts A and B with modern B](docs/ChiliDualAnalog-Controls.md)

| Input | On foot |
| --- | --- |
| Left stick / right stick | Move and strafe / turn and tilt the camera |
| L / R | Aim for a headshot / shoot |
| Square | Reload |
| Triangle | Loco Move |
| Cross | Jump, dive or interact |
| Circle | Target or quick select |
| Circle + Square | Select explosives |

Layout A keeps its original buttons. With dynamic prompts enabled, the headshot tutorial shows L when Modern B is active.

## Vehicle controls

**Original is the default.** Press Cross to enter and Circle to leave. Hold L and press Cross for a stunt exit. The driving camera recentres after 750 ms.

For **Modern Vehicle B**, select Layout B in the game and set `Layout = ModernB` under `[Vehicle]`. Use Triangle to enter or exit, Cross to accelerate, Square to brake or reverse, Circle to slide and R to shoot. Hold L and press Triangle for a stunt exit. D-pad left reloads and right cycles weapons. Steering stays independent of throttle. Away from vehicles, Triangle follows the selected on-foot layout.

[Compare driving, vehicle actions and exit stunts across all three layouts](docs/ChiliDualAnalog-Controls.md#vehicle-controls-and-exit-stunts).

## How it works

The same binary checks for PPSSPP through `kemulator:`. PPSSPP uses a module lookup and calls the input functions directly. Adrenaline uses a SystemControl startup callback and user-memory stubs for controller queries. Both paths validate the disc and instruction signatures before applying the same patch table. They share the camera response curves, button mapping and INI parser.

## Build

[GitHub Actions](https://github.com/Ardetis/RemasteredControls_Chili-Con-Carnage_psp/actions/workflows/build.yml) builds and checks the PRX on pushes to main and pull requests. The game-dependent tests below run locally.

Use [PSPDEV v20240701](https://github.com/pspdev/pspdev/releases/tag/v20240701) with `PSPDEV` set to the installation directory and its `bin` directory on `PATH`. From the repository root, fetch the pinned PRO SDK headers and libraries, build and inspect the PRX.

```sh
git clone https://github.com/Kethen/RemasteredControls_GTpsp refs/gtpsp
git -C refs/gtpsp checkout ef5cf6669b23df5bcee4c3d5d9600e9dd20ea656
python3 build_modern.py
make -C src
python3 src/check.py
```

The output is `src/ccc_remastered.prx`. Run `python3 package.py` to create the release and source ZIPs in `build/`. Use both INI files from `src/` for both platforms and the repository root’s `plugin.ini` for PPSSPP. The assembly generator rebuilds `modern_code.h` from `modern.S`.

## Optional host tests

Use matching BOOT.BIN and PARAM.SFO files from your own USA or European disc. No game data is included. The tests check instruction signatures, configuration, logging, allocation failures, all 256 stick values and vehicle hooks with the optional features enabled and disabled.

```sh
python3 verify.py /path/to/BOOT.BIN
gcc -O2 -Wall -Wextra -Werror src/test.c -lm -o /tmp/chili-dual-analog-test
/tmp/chili-dual-analog-test /path/to/BOOT.BIN /path/to/PARAM.SFO
```

## Credits

- **Kethen** — [RemasteredControls GT PSP](https://github.com/Kethen/RemasteredControls_GTpsp) provided the runtime platform detection, Adrenaline startup, game detection and PRO SDK build reference.
- **TheFloW** — [RemasteredControls](https://github.com/TheOfficialFloW/RemasteredControls) established the kernel plugin and controller syscall approach used here.
- **MikeTheSavage and the Chili Con Carnage PC contributors** — [Chili Con Carnage PC](https://github.com/MikeTheSavage/chili-con-carnage-pc/tree/3bf5452) provided the static recompilation reference for researching the game's input and camera routines.
- **The PSPRecomp contributors** — [PSPRecomp](https://github.com/jessicanataliagta/PSPRecomp) powers the PC recompilation project.

## License

[GPL-3.0-or-later](LICENSE). See the [Chili Con Carnage PC and PSPRecomp MIT notice](Chili-PC-LICENSE.txt) for third-party attribution.
