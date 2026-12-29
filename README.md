# Third-Person Shooter Prototype (Unreal Engine 5)

A third-person action/shooter prototype built with **Blueprints and C++** in Unreal Engine 5, as a gameplay programming portfolio project.

**Gameplay video:** https://youtu.be/6T8w8XvlwbM

**Download (Windows build):** https://github.com/lorenzopeco94/unreal-Third-person-shooter/releases/tag/v1.2

## Controls
| Action | Input |
|---|---|
| Move | WASD |
| Look | Mouse |
| Shoot | Left mouse button |
| Reload | R |
| Switch weapon | Q (after picking up the bow) |
## Features
- **Health system**: reusable health component shared by player and enemies, with a death event
- **Shooting**: line trace weapon with muzzle debug tracer, sound, damage and weapon recoil
- **Ammo and reload**: 30-round magazine, reload with R, input locked while reloading
- **Enemy AI**: chase the player with AI MoveTo on a Nav Mesh, animated melee attack and damage
- **Wave pressure**: the spawner creates enemies at an interval that shrinks over time, down to a minimum
- **UI (UMG)**: health bar, crosshair, ammo counter, kill counter, Game Over screen with final score and restart
- **Animation**: retargeted rifle animations, 2D blend space for 8-direction movement, upper-body reload using a Layered Blend per Bone so the legs keep moving

## Design decisions
- **Escalating pressure**: the enemy spawn interval starts at 5 seconds and drops by 0.2 seconds per spawn, down to a minimum of 1 second, so the player is pushed to stay mobile instead of camping.
- **Limited ammo and reload commitment**: a 30-round magazine and a reload during which the player cannot fire create short moments of risk, and the upper-body reload keeps the legs moving so the player can still reposition.
- **Readable feedback**: crosshair, ammo counter, kill counter and health bar keep the key information on screen, and the Game Over screen shows the final kill count for a clear score-chasing loop.
- **Tunable values**: health and damage are exposed as variables (for example `VitaMax` on the C++ component), so balancing does not require changing code.

## Technical highlights
- **C++ and Blueprint together**: the health logic lives in a C++ `UVitaComponent` (health, damage, death event) exposed to Blueprints with `UPROPERTY` and `UFUNCTION`, and used by both player and enemies.
- **Component-based design**: one reusable health component instead of duplicated logic in player and enemy.
- **Event delegates**: death is broadcast with a `BlueprintAssignable` delegate that the player (Game Over) and the enemy (death and cleanup) bind to, without hard references between systems.
- **Animation Blueprint**: Locomotion state machine, cached pose and layered blending for the upper/lower body split.
- **Enhanced Input** for fire and reload.
- **Bugs worth mentioning**: weapon recoil drift caused by Delay ignoring re-triggers, and input staying in UI-only mode after a restart in packaged builds.

## C++ code
`UVitaComponent` is an `ActorComponent` that holds health and damage logic:
- `PrendiDanno(Danno)`: reduces health (clamped between 0 and max) and fires the death event once
- `AllaMorte`: a `BlueprintAssignable` multicast delegate, bound in Blueprints to trigger death and Game Over
- `GetPercentualeVita()`: returns 0-1 for the health bar widget

### MunizioniComponent (ammo and reload)

A second C++ `UActorComponent` that owns the ammo logic, so the Blueprint only calls it:

- `ConsumaColpo()` checks `PuoSparare()` and removes one round in a single call
- `PuoRicaricare()` is a pure function used as the reload Branch condition
- `IniziaRicarica(Durata)` starts a reload using an `FTimerHandle` and `SetTimer`; the Blueprint passes the animation length as the duration
- `RicaricaFinita` is a `BlueprintAssignable` multicast delegate, broadcast when the timer ends

The HUD reads `Munizioni` and `MunizioniMax` directly from the component.

Source: [`Source/MunizioniComponent.h`](Source/MunizioniComponent.h) and [`Source/MunizioniComponent.cpp`](Source/MunizioniComponent.cpp)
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
Unreal Engine 5, Blueprints, C++, UMG, Enhanced Input, AI Navigation, Animation Blueprints
## Weapon system (v1.3)

The player can carry two weapons and switch between them with **Q**:

- **Rifle**: hitscan (line trace), with ammo and reload (`UMunizioniComponent`).
- **Bow**: found on the ground in the level, picking it up unlocks it. It fires physical **arrow projectiles** that deal damage on hit, with a short cooldown between shots.

The bow has its own animations: a draw/release montage for shooting, a bow-hold idle pose and the bow mesh attached to the left hand through a skeleton socket.

### C++ classes

| Class | Role |
|---|---|
| `UArmaComponent` | Tracks the current weapon (`EArma`), unlocks the bow and broadcasts `AllaCambioArma` when the weapon changes |
| `APickupArco` | Pickup actor: on overlap it unlocks the bow for the player and destroys itself |
| `AFreccia` | Arrow projectile (`UProjectileMovementComponent`): applies damage through `UVitaComponent` on hit |
| `UMunizioniComponent` | Ammo and reload logic (now with `PuoRicaricare`) |
| `UVitaComponent` | Health and damage |

The Blueprints (character, animation blueprint, HUD) use these components through Blueprint-exposed functions, events and properties.

### Controls

| Key | Action |
|---|---|
| WASD / mouse | Move / look |
| Left click | Fire |
| R | Reload (rifle) |
| Q | Switch weapon (after picking up the bow) |

## Credits

- Bow model by **Atila** (Fab), licensed under CC-BY.
- Bow shooting animation from **Mixamo**, retargeted to the UE5 mannequin.
