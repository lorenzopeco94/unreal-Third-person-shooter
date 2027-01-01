# Third-Person Shooter Prototype (Unreal Engine 5)

A third-person action/shooter prototype built with **Blueprints and C++** in Unreal Engine 5, as a gameplay programming portfolio project.

**Gameplay video:** https://youtu.be/6T8w8XvlwbM

**Download (Windows build):** https://github.com/lorenzopeco94/unreal-Third-person-shooter/releases/tag/v1.5

## Controls

| Action | Input |
|---|---|
| Move | WASD |
| Look / aim | Mouse |
| Shoot (hold for full auto) | Left mouse button |
| Reload | R |
| Switch weapon | Q (after picking up the bow) |
| Grab / release a wall | E (near a climbable wall) |
| Climb up / down | W / S while grabbing |
| Shimmy left / right | A / D while grabbing |

## Features

- **Health system**: reusable health component shared by player and enemies, with death and damage events
- **Shooting with real projectiles**: the rifle spawns a physical projectile from the muzzle that flies toward the point under the crosshair, so shots follow the weapon trajectory and can hit cover
- **Automatic fire**: hold the fire button for a looping timer-based burst; a single click fires immediately
- **Ammo and reload**: 30-round magazine, reload with R, input locked while reloading
- **Bow**: second weapon found in the level, with physical arrow projectiles and its own animations
- **Wall climbing**: grab a wall with E, move up and down, shimmy sideways and mantle over the top
- **Hit feedback**: a blood particle burst (Niagara) and a red screen flash when the player is hit
- **Enemy frenzy**: the lower the player's health, the faster enemies run (up to 2x) and the more often they attack
- **Muzzle flash and weapon audio**: Niagara muzzle flash attached to the barrel and a single-shot sound
- **Enemy AI**: chase the player with AI MoveTo on a Nav Mesh, animated melee attack and damage
- **Wave pressure**: the spawner creates enemies at an interval that shrinks over time, down to a minimum
- **UI (UMG)**: health bar, crosshair, ammo counter, kill counter, Game Over screen with final score and restart
- **Animation**: retargeted animations, 2D blend space for 8-direction movement, upper-body reload with a Layered Blend per Bone so the legs keep moving
- **MetaHuman player character**: driven by the mannequin animation Blueprint through leader pose, with the mannequin kept hidden for weapon sockets

## Design decisions

- **Escalating pressure**: the enemy spawn interval starts at 5 seconds and drops by 0.2 seconds per spawn, down to a minimum of 1 second, so the player is pushed to stay mobile instead of camping.
- **Limited ammo and reload commitment**: a 30-round magazine and a reload during which the player cannot fire create short moments of risk, and the upper-body reload keeps the legs moving so the player can still reposition.
- **Risk feeds back into the AI**: enemy speed and attack rate scale with the player's missing health (`Map Range Clamped` on the health percentage), so being hurt makes the game tenser instead of just ending sooner.
- **Aim from the camera, shoot from the muzzle**: a line trace from the camera finds the aim point, and the projectile is spawned at the muzzle and rotated toward that point. The trace starts ahead of the camera so it does not hit the player when the camera is squeezed against a wall.
- **Readable feedback**: crosshair, ammo counter, kill counter, health bar, blood effect and red flash keep the key information on screen.
- **Tunable values**: health and damage are exposed as variables (for example `VitaMax` on the C++ component), so balancing does not require changing code.

## Technical highlights

- **C++ and Blueprint together**: health, ammo, weapon state and climbing logic live in C++ components exposed to Blueprints with `UPROPERTY` and `UFUNCTION`.
- **Component-based design**: reusable components instead of duplicated logic in player and enemy.
- **Event delegates**: death and damage are broadcast with `BlueprintAssignable` delegates that the player, the HUD and the enemies bind to, without hard references between systems.
- **Timers**: automatic fire uses a looping timer started on `IA_Fire` Started and cleared on Completed/Canceled, with the first shot fired immediately.
- **Projectile**: `ProjectileMovementComponent` with a sphere collision that ignores its owner and applies damage through `UVitaComponent`.
- **Animation Blueprint**: Locomotion state machine, cached pose and layered blending for the upper/lower body split.
- **Enhanced Input** for fire, reload, weapon switch and climbing.
- **Bugs worth mentioning**: weapon recoil drift caused by Delay ignoring re-triggers; input staying in UI-only mode after a restart in packaged builds; static legs on the MetaHuman caused by a leftover Foot IK Control Rig node in the animation Blueprint; shots going backward when standing against a wall because the aim trace started inside the player.

## C++ classes

| Class | Role |
|---|---|
| `UVitaComponent` | Health and damage: `PrendiDanno`, `GetPercentualeVita`, `AlaMorte` (death) and `AlDanno` (damage) delegates |
| `UMunizioniComponent` | Ammo and reload: `ConsumaColpo`, `PuoRicaricare`, `IniziaRicarica` with an `FTimerHandle`, `RicaricaFinita` delegate |
| `UArmaComponent` | Tracks the current weapon (`EArma`), unlocks the bow and broadcasts `AllaCambioArma` |
| `UArrampicataComponent` | Wall climbing: grab, move, shimmy and mantle |
| `APickupArco` | Pickup actor: on overlap it unlocks the bow and destroys itself |
| `AFreccia` | Arrow projectile (`UProjectileMovementComponent`) that applies damage on hit |

`UVitaComponent` in short:
- `PrendiDanno(Danno)`: reduces health (clamped between 0 and max), broadcasts `AlDanno(Danno, PercentualeVita)` and fires `AlaMorte` once
- `GetPercentualeVita()`: returns 0-1 for the health bar and for the enemy frenzy

Source: see the [`Source`](Source) folder.

## Blueprint screenshots

## Stealth AI

Zombies react to the player through Unreal's AI Perception (sight + hearing):

- **Footsteps** make noise while the player moves. A zombie that hears them shows a white `?` and walks to the noise location to investigate.
- **Gunshots** are louder, but they only make zombies investigate (`?`) unless the zombie actually sees the player.
- **Sight**: when a zombie sees the player, a red `!` appears and it chases and attacks.
- **Losing sight**: the zombie goes to the last place it saw the player.
- **Patrol**: when idle, zombies wander to random reachable points on the NavMesh.

Implemented with a custom `AIController` (`BP_ControllerNemico`), `Report Noise Event` on the player, and a status icon widget above each zombie.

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

Unreal Engine 5, Blueprints, C++, UMG, Enhanced Input, AI Navigation, Animation Blueprints, Niagara, MetaHuman

## Credits

- Bow model by **Atila** (Fab), licensed under CC-BY.
- Bow shooting animation from **Mixamo**, retargeted to the UE5 mannequin.
- Rifle sound: "Single Gunshot 5.3" by freesound_community, from **Pixabay** (Pixabay Content License).
- Rifle model: "Soviet Assault Rifle" from **Fab**.
- Soldier outfit: "Tactical Soldier Outfit" from **Fab**.
- Player character created with **MetaHuman**
- - Zombie character: "Zombie Female: Nurse" by **RamsterZ** (Fab).
- Zombie animations: "Zombie Animation Pack" by **QuokkaVoid** (Fab).
