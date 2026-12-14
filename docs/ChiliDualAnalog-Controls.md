# Chili Con Carnage controller layouts

Chili Dual Analog v1.2.0 for Adrenaline and PPSSPP. USA and Europe.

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

## Vehicles and stunts in all three layouts

Push the movement stick up to accelerate, down to brake, and left or right to steer. Press R to slide.

Press Cross to enter a vehicle and Circle to leave. For a stunt exit, hold L and press Cross.

Triangle is the vehicle reload button. The plugin leaves the original vehicle controls unchanged.

## Enable Modern B

1.  In chili.ini, set Active = 1 under [Plugin] and ModernControls = 1 under [Controls].

2.  Launch the game fresh. At the main menu, press Square to open Profile Options.

3.  Choose Settings > Button Layout > B. The game still shows its original button prompts.

**Prefer the original buttons?** Set ModernControls = 0 to keep dual analog, or set Active = 0 for the original PSP controls.

Sources: in-game Layout A and B bindings for ULUS-10216 and ULES-00629 and [Chili Dual Analog v1.2.0](https://github.com/Ardetis/Chili-Con-Carnage-right-stick-camera-control/releases/tag/v1.2.0).
