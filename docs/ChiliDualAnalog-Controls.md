# Chili Con Carnage controller layouts

Chili Con Carnage - Remastered Controls v1.3.0 for Adrenaline and PPSSPP. USA and Europe.

Original A and B use the standard PSP controls. Modern B adds independent camera control.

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

Modern B keeps Layout B in vehicles. Use the left stick for all stick directions in the table.

| Action | Original A | Original B | Modern B |
| --- | --- | --- | --- |
| Enter vehicle | Cross | Cross | Cross |
| Accelerate | Stick up | Stick up | Stick up |
| Slow down / brake | Stick down | Stick down | Stick down |
| Steer | Stick left / right | Stick left / right | Stick left / right |
| Slide | R | R | R |
| Wheelie | Stick down | Stick down | Stick down |
| Operate equipment | D-pad up / down | D-pad up / down | D-pad up / down |
| Shoot from vehicle | Square | R | R |
| Reload | Triangle | Triangle | Triangle |
| Leave normally | Circle | Circle | Circle |
| Prepare exit stunt | Hold L | Hold L | Hold L |
| Perform exit stunt | Cross while holding L | Cross while holding L | Cross while holding L |

## Which action will I get?

The vehicle determines which actions are available. Stick down can brake or perform a wheelie.

Use the D-pad to raise or lower equipment on vehicles that support it.

In Layout B and Modern B, R is bound to both slide and shoot. Follow the in-game prompt.

## Stunt exit or normal exit?

For a stunt exit, hold L to prepare, then press Cross while holding L. Press Circle for a normal exit.

In Modern B, L switches back to headshot aiming when you return to on-foot play.

*Source: USA game bindings (ULUS-10216 v1.02). Vehicle actions were checked in the game data only.*

## Enable Modern B

1.  In ccc_remastered.ini, set Active = 1 under [Plugin] and ModernControls = 1 under [Controls].

2.  Launch the game fresh. At the main menu, press Square to open Profile Options.

3.  Choose Settings > Button Layout > B. The game still shows its original button prompts.

**Prefer the original buttons?** Set ModernControls = 0 to keep dual analog, or set Active = 0 for the original PSP controls.

Sources: in-game Layout A and B bindings for ULUS-10216 and ULES-00629 and [Chili Con Carnage - Remastered Controls v1.3.0](https://github.com/Ardetis/Chili-Con-Carnage-right-stick-camera-control/releases/tag/v1.3.0).
