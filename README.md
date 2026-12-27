# Third-Person Shooter Prototype (Unreal Engine 5)

A third-person action/shooter prototype built entirely with **Blueprints** in Unreal Engine 5, as a gameplay programming portfolio project.

**Gameplay video:** https://youtu.be/6T8w8XvlwbM
**Download (Windows build):** https://github.com/lorenzopeco94/unreal-Third-person-shooter/releases/tag/v1.0

## Controls
| Action | Input |
|---|---|
| Move | WASD |
| Look | Mouse |
| Shoot | Left mouse button |
| Reload | R |

## Features
- **Health system**: reusable health component shared by player and enemies, with a death event dispatcher
- **Shooting**: line trace weapon with muzzle debug tracer, sound, damage and weapon recoil
- **Ammo and reload**: 30-round magazine, reload with R, input locked while reloading
- **Enemy AI**: chase the player with AI MoveTo on a Nav Mesh, animated melee attack and damage
- **Wave pressure**: spawner creates enemies at an interval that shrinks over time, down to a minimum
- **UI (UMG)**: health bar, crosshair, ammo counter, kill counter, Game Over screen with final score and restart
- **Animation**: retargeted rifle animations, 2D blend space for 8-direction movement, upper-body reload using a Layered Blend per Bone so the legs keep moving

## Technical highlights
- **Component-based design**: `BP_healthcomponent` is reused by player and enemy instead of duplicating logic
- **Event dispatchers**: death notifies the player (kill count) and triggers cleanup, without hard references between systems
- **Animation Blueprint**: Locomotion state machine, cached pose and layered blending for upper/lower body split
- **Enhanced Input** for fire and reload
- **Bug fixes worth mentioning**: recoil drift caused by Delay ignoring re-triggers, and input staying in UI-only mode after a restart in packaged builds

## Blueprint screenshots
## Blueprint screenshots

### Shooting and weapon
![Shoot function](01-shoot-function.png)

### Fire and reload logic
![Fire and reload](02-fire-and-reload.png)

### Enemy AI
![Enemy AI](03-enemy-ai.png)

### Enemy spawner with increasing difficulty
![Spawner](04-spawner.png)

### Animation Blueprint (upper-body reload)
![AnimGraph](05-animgraph.png)
## Built with
Unreal Engine 5, Blueprints, UMG, Enhanced Input, AI Navigation, Animation Blueprints
