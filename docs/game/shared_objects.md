# Objects of many levels

Crates, bolts, teleporters, doors, switches and other objects (mobys) that more than one level has. Enemies are in
[shared-enemies.md](shared-enemies.md), and how a moby works is in [mobys.md](mobys.md).

Where facts come from: **(code)** read from the C, which is what a line without a tag is; **(assumed)** a guess that fits.
Nothing was tested in a running game. Lengths are in game units, and
frames are those of the USA versions (60 a second). Levels and counts come from
[moby-classes.md](moby-classes.md). A number in brackets is the class. A cuboid is an unseen box in the level.

The code is in [src/game/gameplay/](../../src/game/gameplay) and
[src/levels/shared/gameplay/](../../src/levels/shared/gameplay). PAL and USA v2.00 have the same objects in `src/pal/`
and `src/us2/`.

## Where to find what

| Class | Object | Update | Levels |
|---|---|---|---|
| 11 | Megacorp Vendor | `megacorp_vendor_update` | 17 |
| 500, 501, 505, 511, 512 | crates | `CrateUpdate` | up to 19 |
| 758, 803 | Swingshot nodes | `swingshot_node_update` | 7 and 10 |
| 805 | spawn point | `checkpoint_trigger_update` | 19 |
| 1134 | Platinum Bolt | `platinum_bolt_update` | 18 |
| 3168 | teleporter | `teleporter_update_l02` | 7 |
| 2458 | Raritanium | `raritanium_pickup_update` | Tabora, Grelbin |
| 3546 | switch without a body | `switch_update_l06` | 10 |
| 4548 | Nanotech Upgrade | `nanotech_upgrade_update` | 9 |
| 2756 | gate | `gate_update_l00` | Aranos (both visits) |
| 2467, 2468, 2470 | factory doors | `factory_door_update` | Endako |

## Crates

All crates run `CrateUpdate`, with [`CrateDropLootVars`](../../include/pvars/crate_drop_loot.h).

- A crate stands (`CRATE_STANDS`) until something with damage hits it. A metal crate breaks only for a hit with the flag
  `0x20000`.
- The hero also breaks a crate by touching it from below.
- Crates in a stack know the one above and the one below. When one breaks, those above it fall
  (`UpdateCrateStackMotion`).
- An explosive crate burns first (`CRATE_BURNS`): 179 frames when the hero touches it, 5 to 15 frames when it is hit, and
  one frame for a hit with the flag `0x20000`. It blinks red. It also starts to burn after a hard fall. Then it blows
  up, and the blast grows for 20 frames.
- A crate that can come back waits, hidden, as `CRATE_IS_GONE`. It comes back only while it is out of view. If it belongs
  to a group, it goes on top of a crate of that group that stands in the same place, or else on the ground.
- `crate_drop_loot` makes the ammo and sets what else falls out (`SetDeathBits`).

A nanotech crate carries a nanotech ball (`nanotech_ball_update`). The ball rides on the crate, floats free when the crate
is gone, and flies to the hero when they are nearer than 10, need health and nothing is in between.

## Things to collect

- **Platinum Bolt.** Turns and bobs in its place. The hero takes it nearer than 3 to the side and 2 in height. The game
  then sets its byte in `g_platinum_bolts` and saves. A bolt that was taken before deletes itself at the start.
- **Raritanium.** Only the mining vehicle takes it, while the player holds Square.
- **Nanotech Upgrade.** Taken nearer than 1.5. `g_collection_progress_flags` remembers it.

## Swingshot nodes

A node can wait for a mission (`needed_mission`) or for another moby to be gone (`linked_moby`). Until then it is hidden.
Class 803 also turns to the hero and gives off particles.

## Teleporters

Class 3168 runs `teleporter_update_l02`, with [`TeleporterVars`](../../include/pvars/teleporter.h). A teleporter with a `key` has no
collision until that mission is done. The hero stands on it and presses Triangle. It then opens, and moves the hero to its
partner, or loads another chunk of the level. Class 1135 has an update of its own, `teleporter_update_l01`.

## Doors and gates

- **Factory doors** open and close with an animation, and have no collision while they are open.
- **Gate (2756).** Opens when the hero is nearer than 6 and not inside one of its two cuboids. A gate can also blow up
  when one of its linked mobys is gone.

## Switches and triggers

- **Switch (3546).** Has up to four cuboids. While the hero is in one of them it is on. When it changes, it passes its
  settings to up to 13 lists of mobys and 14 single ones. With the byte at `0x7E` set it looks at the camera, not the
  hero.
- **Spawn point (805).** Can wait for a mission, and can be limited to Clank or to Ratchet. If `saves_checkpoint` is set,
  it shows a message when it becomes the new checkpoint.

## Megacorp Vendor

Its logo fades in when the hero comes nearer than 16, and out again past 18. Within 4 the hero can press Triangle, and the
shop opens (`GAME_MODE_VENDOR`). It works only for Ratchet on foot.
