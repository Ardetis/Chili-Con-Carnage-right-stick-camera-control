# Chili Con Carnage - Remastered Controls v1.3.0

One PRX for **Chili Con Carnage** on PPSSPP and PS Vita with Adrenaline. Move and strafe with the left stick and control the camera with the right stick. Optional modern controls move headshot aiming to L while keeping the original vehicle and stunt controls.

Supports **Europe (ULES-00629 v1.00)** and **USA (ULUS-10216 v1.02)**. The same PRX selects the matching layout automatically. The plugin checks the disc metadata and game instructions before installing any patches. Other releases are unsupported. Tested in PPSSPP on Windows and with the Adrenaline host harness. The European release needs physical Vita testing.

> **AI disclosure** — AI was used to help develop this plugin.

## Installation

Download [ccc_remastered-v1.3.0.zip](https://github.com/Ardetis/Chili-Con-Carnage-right-stick-camera-control/releases/download/v1.3.0/ccc_remastered-v1.3.0.zip) and extract it. Both platforms use the same `ccc_remastered.prx` and `ccc_remastered.ini`. The plugin detects PPSSPP at startup. Use a fresh game launch after installing or updating, since save states can retain old plugin code.

**Upgrading from v1.2.0 or earlier?** Remove the old `chili.prx`. To keep your settings, rename `chili.ini` to `ccc_remastered.ini` and skip copying the bundled INI. The plugin only reads the new filename. On Adrenaline, replace the old entry in `game.txt` with the line below. On PPSSPP, replace `plugin.ini` too.

### PPSSPP

1. Close the game and open PPSSPP's memory stick folder. Back up any existing Chili plugin folder and remove the older preview from the plugins directory.
2. Create `PSP/PLUGINS/Chili/` and copy **ccc_remastered.prx**, **ccc_remastered.ini** and **plugin.ini** into it. Match the capitalization exactly. Install only one copy.
3. Enable plugins in PPSSPP. Map your left stick to the normal analog directions and your right stick to RightAn.Up, RightAn.Down, RightAn.Left and RightAn.Right. Clear any conflicting face-button bindings.
4. Launch the game. For modern controls, choose **Profile Options > Settings > Button Layout > B** from the main menu.

### Adrenaline on PS Vita

1. Close Adrenaline. Back up your save and any existing plugin files. Disable other camera plugins for this game.
2. Copy the release files `ccc_remastered.prx` and `ccc_remastered.ini` into the active PSP memory stick's `seplugins` folder, usually `ux0:pspemu/seplugins/`. If building from source, both files will be in `src/` after compilation.
3. Add the following line once to `seplugins/game.txt`. Preserve the other entries.

   ```text
   ms0:/seplugins/ccc_remastered.prx 1
   ```

4. Start the game without loading a save state. For modern controls, press Square at the main menu and choose **Profile Options > Settings > Button Layout > B**.

To disable the entire plugin, close Adrenaline and change the last digit of the entry in `game.txt` to `0`. Use the same step if the game fails to start. Keep a backup of your previous PRX and INI for rollback.

## Configuration

Edit `ccc_remastered.ini` in the installation folder for your platform and restart the game. **Upgrading from an earlier build?** Replace the old `[Plugin]` section with the one below. Preserve your camera and control settings. Only an explicit `Active = 1` enables the patch.

```ini
[Plugin]
Active = 1
Logging = 0

[Camera]
HorizontalSensitivity = 100
VerticalSensitivity = 100
Deadzone = 20
InvertX = 0
InvertY = 0

[Controls]
ModernControls = 1
```

| Setting | Effect |
| --- | --- |
| Active | 1 enables the patch. 0 skips game hooks and controller sampling. |
| Logging | 1 writes a startup log to `ms0:/PSP/ccc_remastered.log`. 0 leaves any existing log untouched. |
| HorizontalSensitivity, VerticalSensitivity | 0–400 percent per axis. 100 is normal speed. 0 disables the axis. |
| Deadzone | 0–95 percent per axis. Increase this if the camera drifts. |
| InvertX, InvertY | 1 reverses that camera axis. 0 keeps the usual direction. |
| ModernControls | 1 enables the on-foot changes for Layout B. 0 retains the original buttons and dual analog. |

When logging is enabled, each plugin startup replaces the previous log, including launches of other games under Adrenaline. Copy it before opening another game. Look for `Installed ULES00629` or `Installed ULUS10216` to confirm installation.

## Layout B with modern controls

[Compare original layouts A and B with modern B](docs/ChiliDualAnalog-Controls.md) or [open the printable PDF](docs/ChiliDualAnalog-Controls.pdf).

| Input | On foot |
| --- | --- |
| Left stick / right stick | Move and strafe / turn and tilt the camera |
| L / R | Aim for a headshot / shoot |
| Square | Request reload |
| Triangle | Loco |
| Cross | Jump, dive or interact |
| Circle | Target or quick select |
| Circle + Square | Select explosives |

Layout A keeps its original buttons. Button prompts remain unchanged. The plugin leaves the vehicle routine intact, including L to prepare an exit stunt and Cross to perform it. The shared on-foot hooks were tested in PPSSPP. Live vehicle stunts and a visible reload with limited ammunition remain unverified.

## Vehicle controls

Modern B keeps the original Layout B vehicle controls. Press Cross to enter and Circle to leave normally. For a stunt exit, hold L and press Cross. Triangle reloads in vehicles.

[Compare driving, vehicle actions and exit stunts across all three layouts](docs/ChiliDualAnalog-Controls.md#vehicle-controls-and-exit-stunts).

## How it works

The same binary checks for PPSSPP through `kemulator:`. PPSSPP uses a module lookup and calls the input functions directly. Adrenaline uses a SystemControl startup callback and user-memory stubs for controller queries. Both paths validate the disc and instruction signatures before applying the same patch table. They share the camera response curves, button mapping and INI parser.

## Build

[GitHub Actions](https://github.com/Ardetis/Chili-Con-Carnage-right-stick-camera-control/actions/workflows/build.yml) builds and checks the PRX on pushes to main and pull requests. The game-dependent tests below run locally.

Use [PSPDEV v20240701](https://github.com/pspdev/pspdev/releases/tag/v20240701) with `PSPDEV` set to the installation directory and its `bin` directory on `PATH`. From the repository root, fetch the pinned PRO SDK headers and libraries, build and inspect the PRX.

```sh
git clone https://github.com/Kethen/RemasteredControls_GTpsp refs/gtpsp
git -C refs/gtpsp checkout ef5cf6669b23df5bcee4c3d5d9600e9dd20ea656
python3 build_modern.py
make -C src
python3 src/check.py
```

The output is `src/ccc_remastered.prx`. Run `python3 package.py` to create the release and source ZIPs in `build/`. Use `src/ccc_remastered.ini` for both platforms and the repository root’s `plugin.ini` for PPSSPP. The assembly generator rebuilds `modern_code.h` from `modern.S`.

## Optional host tests

Use matching BOOT.BIN and PARAM.SFO files from your own USA or European disc. No game data is included. The tests check instruction signatures, configuration, logging, allocation failures, all 256 stick values and the unchanged vehicle routine.

```sh
python3 verify.py /path/to/BOOT.BIN
gcc -O2 -Wall -Wextra -Werror src/test.c -lm -o /tmp/chili-dual-analog-test
/tmp/chili-dual-analog-test /path/to/BOOT.BIN /path/to/PARAM.SFO
```

## Credits

- **Kethen (Katharine Chui)** — [RemasteredControls GT PSP](https://github.com/Kethen/RemasteredControls_GTpsp) provided the runtime platform detection, Adrenaline startup, game detection and PRO SDK build reference.
- **TheFloW** — [RemasteredControls](https://github.com/TheOfficialFloW/RemasteredControls) established the kernel plugin and controller syscall approach used here.
- **MikeTheSavage and the Chili Con Carnage PC contributors** — [Chili Con Carnage PC](https://github.com/MikeTheSavage/chili-con-carnage-pc/tree/3bf5452) provided the static recompilation reference for researching the game's input and camera routines.
- **The PSPRecomp contributors** — [PSPRecomp](https://github.com/jessicanataliagta/PSPRecomp) powers the PC recompilation project.

## License

[GPL-3.0-or-later](LICENSE). See the [Chili Con Carnage PC and PSPRecomp MIT notice](Chili-PC-LICENSE.txt) for third-party attribution.
