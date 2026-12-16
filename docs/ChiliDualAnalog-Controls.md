# Chili Con Carnage controller layouts

[Remastered Controls v1.5.1](https://github.com/Ardetis/RemasteredControls_Chili-Con-Carnage_psp/releases/tag/v1.5.1) supports the USA (ULUS-10216) and European (ULES-00629) versions on Adrenaline and PPSSPP.

## Choose a layout

Select **Profile Options > Settings > Button Layout > B** in the game for Modern B, TO or Custom. Layout A keeps its original buttons.

In `ccc_remastered.ini`, set `Layout` independently under `[Controls]` and `[Vehicle]`. Each accepts `Original`, `ModernB`, `TO` or `Custom`. The defaults are **Modern B on foot** and **Original in vehicles**. To use the Total Overdose-inspired preset for both, edit the existing sections as shown below and restart the game without loading a save state.

```ini
[Controls]
Layout = TO

[Vehicle]
Layout = TO
```

## On foot

| Action | Original A | Original B | Modern B | TO |
| --- | --- | --- | --- | --- |
| Move / turn | Analog stick | Analog stick | Left stick to move | Left stick to move |
| Strafe | L + analog stick | L + analog stick | Left stick sideways | Left stick sideways |
| Look around | Circle + stick | L + stick | Right stick | Right stick |
| Aim for a headshot | R | Square | L | Square |
| Shoot | Square | R | R | R |
| Target an object | L | Circle | Circle | Circle |
| Manual reload | No dedicated key | No dedicated key | Square | Triangle |
| Use Loco | Triangle | Triangle | Triangle | D-pad up |
| Jump / interact | Cross | Cross | Cross | Cross |
| Shootdodge | Stick + Cross | Stick + Cross | Stick + Cross | Stick + L |
| Reverse shootdodge | Double-tap Cross | Double-tap Cross | Double-tap Cross | Double-tap L |
| Quick select | Hold Circle | Hold Circle | Hold Circle | Hold Circle |
| Cycle weapons | D-pad left / right | D-pad left / right | D-pad left / right | D-pad left / right |
| Rewind | D-pad down | D-pad down | D-pad down | D-pad down |

**TO separates jumping from shootdodging.** Hold the left stick back and tap L to dive backward while facing forward. Double-tap L with the stick centred to turn around on the spot.

Hold Circle and press Square to quick-select explosives. This shortcut stays the same in Modern B and TO. Manual reload sends a request to the game. A refill with limited ammunition is still unverified.

## Vehicle controls and exit stunts

The **vehicle layout** decides how you enter, even while on foot. Original uses Cross. Modern B and TO use Triangle near an available vehicle, taking priority over reload or Loco. Stick directions below refer to the left stick.

| Action | Original A | Original B | Modern B | TO |
| --- | --- | --- | --- | --- |
| Enter vehicle | Cross | Cross | Triangle | Triangle |
| Accelerate | Stick up | Stick up | Cross | Cross |
| Slow down / brake | Stick down | Stick down | Square | Square |
| Steer | Stick left / right | Stick left / right | Stick left / right | Stick left / right |
| Slide | R | R | Circle | Circle |
| Wheelie | Stick down | Stick down | Stick down | Stick down |
| Operate equipment | D-pad up / down | D-pad up / down | D-pad up / down | D-pad up / down |
| Shoot from vehicle | Square | R | R | R |
| Reload | Triangle | Triangle | D-pad left | D-pad left |
| Leave normally | Circle | Circle | Triangle | Triangle |
| Prepare exit stunt | Hold L | Hold L | Hold L | Hold L |
| Perform exit stunt | Cross while holding L | Cross while holding L | Hold L + Triangle | Hold L + R |
| Cycle weapons | D-pad left / right | D-pad left / right | D-pad right | D-pad right |

**The stunt exit is the difference between Modern B and TO driving.** In TO, hold L and tap R to leap out. Release L before pressing R to shoot. Both layouts use D-pad left for reload, leaving D-pad right to cycle weapons forward. Available actions depend on the vehicle.

## Custom bindings

Set either layout to `Custom` and edit [ccc_remastered_custom.ini](../src/ccc_remastered_custom.ini) beside the PRX. The supplied `[OnFoot]` and `[Vehicle]` sections start with the TO bindings above. Swap button values in pairs to avoid duplicates. For example, to keep TO driving but use the Modern B stunt exit, change only `StuntExit = L+R` to `StuntExit = L+Triangle` in the supplied vehicle section.

See the [custom binding rules](../README.md#custom-bindings) for fixed actions and supported combinations. Restart the game after editing either file.

## Camera and prompts

The right stick controls the driving camera with every layout. Under `[Vehicle]`, set `RightStickCamera = 0` for the stock camera. The default `AutoCenterDelayMs = 750` waits three quarters of a second after release. Set `AutoCenter = 0` to hold the view. Driving uses its own inversion settings.

`DynamicPrompts = 1` under `[Controls]` updates the vehicle entry marker and supported tutorials to match your bindings, including shootdodge, Loco and stunt exits. Menu legends and quick-select shortcuts stay unchanged.
