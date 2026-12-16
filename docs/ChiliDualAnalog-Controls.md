# Chili Con Carnage controller layouts

Chili Con Carnage - Remastered Controls v1.4.0 for Adrenaline and PPSSPP. USA and Europe.

The two Modern B options are independent. Both require in-game Layout B.

## On foot

| Action | Original A | Original B | Modern B |
| --- | --- | --- | --- |
| Move / turn | Analog stick | Analog stick | Left stick to move |
| Strafe | L + analog stick | L + analog stick | Left stick sideways |
| Look around | Circle + stick | L + stick | Right stick |
| Aim for a headshot | R | Square | L |
| Shoot | Square | R | R |
| Target an object | L | Circle | Circle |
| Manual reload | No dedicated key | No dedicated key | Square |
| Use Loco | Triangle | Triangle | Triangle |
| Jump / dive / interact | Cross | Cross | Cross |
| Quick select | Hold Circle | Hold Circle | Hold Circle |
| Cycle weapons | D-pad left / right | D-pad left / right | D-pad left / right |
| Rewind | D-pad down | D-pad down | D-pad down |

Hold Circle and press Square to select explosives. This combination keeps its original function.
Square sends a reload request on foot. A refill with limited ammunition is still unverified.

## Vehicle controls and exit stunts

The default is `Layout = Original`. The last column requires `Layout = ModernB` under `[Vehicle]`. Stick directions refer to the left stick.

| Action | Original A | Original B | Modern B |
| --- | --- | --- | --- |
| Enter vehicle | Cross | Cross | Triangle |
| Accelerate | Stick up | Stick up | Cross |
| Slow down / brake | Stick down | Stick down | Square |
| Steer | Stick left / right | Stick left / right | Stick left / right |
| Slide | R | R | Circle |
| Wheelie | Stick down | Stick down | Stick down |
| Operate equipment | D-pad up / down | D-pad up / down | D-pad up / down |
| Shoot from vehicle | Square | R | R |
| Reload | Triangle | Triangle | D-pad left |
| Leave normally | Circle | Circle | Triangle |
| Prepare exit stunt | Hold L | Hold L | Hold L |
| Perform exit stunt | Cross while holding L | Cross while holding L | Hold L + Triangle |
| Cycle weapons | D-pad left / right | D-pad left / right | D-pad right |

The vehicle determines which actions are available. Original B shares R between slide and shoot. Modern Vehicle B gives each its own button. Triangle still activates Loco away from vehicles.

## Camera and prompts

The right stick controls the driving camera with either layout. Under `[Vehicle]`, set `RightStickCamera = 0` for the stock camera. The default `AutoCenterDelayMs = 750` waits three quarters of a second after release. Set `AutoCenter = 0` to hold the view. Driving uses its own inversion settings.

`DynamicPrompts = 1` updates the entry marker and supported headshot, enter/exit, driving and stunt tutorials when the matching layout is active.

## Enable Modern B

Select Profile Options > Settings > Button Layout > B. Set `ModernControls = 1` under `[Controls]` for on-foot changes and `Layout = ModernB` under `[Vehicle]` for driving. Restart after editing the INI.

Sources: in-game Layout A and B bindings for ULUS-10216 and ULES-00629 and [Chili Con Carnage - Remastered Controls v1.4.0](https://github.com/Ardetis/RemasteredControls_Chili-Con-Carnage_psp/releases/tag/v1.4.0).
