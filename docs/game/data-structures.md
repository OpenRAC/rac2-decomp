# Records

The large records of the game and where they are written down. Each header says what a field is and how sure we are.
What belongs to one kind of moby is in `include/pvars/`, see [pvars.md](pvars.md). Tables of a level that only a few files
use are in `include/globals/`.

| Record | Header | What it is |
|---|---|---|
| `Moby` | [moby.h](../../include/structs/moby.h) | everything that lives in a level, 256 bytes; [mobys.md](mobys.md) |
| `MobyClass` | [moby.h](../../include/structs/moby.h) | what all mobys of a class share: model, animations, collision |
| `TargetInfo`, `HitReaction`, `MoveController`, `AimTarget` | [moby_blocks.h](../../include/structs/moby_blocks.h) | the four blocks that most enemies have in their variables |
| `Hero` | [hero.h](../../include/structs/hero.h) | `g_hero`; [hero.md](hero.md) |
| `PadState` | [pad.h](../../include/structs/pad.h) | `g_pad_state`: buttons held, pressed now, sticks |
| `CameraSystem`, `Camera` | [camera.h](../../include/structs/camera.h) | the view, and one record for each camera of the level; [camera.md](camera.md) |
| `CheckpointState` | [checkpoint.h](../../include/structs/checkpoint.h) | how a level is now and at the last checkpoint; [gameplay.md](gameplay.md#checkpoints) |
| `Impact`, `HitInfo` | [impact.h](../../include/structs/impact.h), [hit_info.h](../../include/structs/hit_info.h) | a hit; [gameplay.md](gameplay.md#hits) |
| `Cuboid` | [cuboid.h](../../include/structs/cuboid.h) | a box or a marker of the level |
| `LevelChunks` | [level_chunks.h](../../include/structs/level_chunks.h) | the parts of the ground of a level |
| `WeaponRow` | [weapon_row.h](../../include/structs/weapon_row.h) | one weapon or item: damage, ammo, price, upgrades; [weapons.md](weapons.md) |
| `VendorState` | [vendor.h](../../include/structs/vendor.h) | the shop |
| `MenuSystem`, `MenuPage`, `MenuScreen` | [menu.h](../../include/structs/menu.h) | the menus; [ui.md](ui.md) |
| `MemoryCardState` | [memcard.h](../../include/structs/memcard.h) | the memory card; [memory_card.md](memory_card.md) |
| `DiscTable` | [disc_table.h](../../include/structs/disc_table.h) | where everything is on the disc; [disc.md](disc.md) |
| `MusicStreamState` | [music.h](../../include/structs/music.h) | the music; [audio.md](audio.md) |
| `RumbleWave` | [rumble.h](../../include/structs/rumble.h) | a part of a vibration of the pad |
| `WorldQuad` | [world_quad.h](../../include/structs/world_quad.h) | a textured quad; [render.md](render.md#quads) |

## Vectors

[vector.h](../../include/structs/vector.h) has them all. `Vec4` can be moved with one instruction and must stand at a
multiple of 16 bytes. `Vec4f` and `Vec3f` are plain floats. `VecQuad` is the 128-bit number itself. In the records a
position is `f32 position[4]`, because that is what the functions take.

Lengths are in metres, angles in radians from -pi to pi, and Z points up.
