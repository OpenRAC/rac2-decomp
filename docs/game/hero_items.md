# The hero's items

What the hero holds and wears, how an item is chosen, and what the button does with it. The numbers of the items are in
[`enum ItemId`](../../include/enums/item_id.h), and [weapons.md](weapons.md) has the table of the weapons.
[hero.md](hero.md) says how a state of the hero works.

Everything here is read from the C. **(assumed)** marks a guess that fits, **(rac1)** a meaning that comes from
rac1-decomp. Only slot 4 was watched in a running game. The functions are in
[`src/levels/shared/hero/`](../../src/levels/shared/hero/), and each level has a copy.

## The slots

`g_hero.items` holds seven `HeroItemSlot` records ([hero.h](../../include/structs/hero.h)):

| Slot | What | When nothing is chosen |
|---|---|---|
| 0 | in the hand: the Wrench, a weapon or a gadget | the Wrench, or the chosen weapon |
| 1 | on the feet | |
| 2 | on the head | `ITEM_MEGACORP_HELMET` |
| 3 | on the back | the Thruster-Pack when the hero owns it, else the Heli-Pack |
| 4 | on the body: the Mapper (`moby`), the Box Breaker (`moby2`) and the Armor Magnetizer (`moby3`), all at once | |

`hero_update_items_frame` makes each of the three as soon as the hero owns it, and `hero_glow_body_items` lets them
glow: the Box Breaker is green and blinks red. This was watched in the running game (USA v1.01, Aranos): with the three
items owned, slot 4 got the mobys 4661, 4664 and 4399. No row of the item table uses the slots 5 and 6, and they stay
empty.

A slot has the item's number (`item_id`), its mobys (`moby`, and `moby2` for the other foot), the button that uses it
(`button_mask`: Square for the Wrench, Circle for everything else) and its state. `ready_frames` counts the frames in
`HERO_ITEM_READY`, so most items cannot be used right after they come out.

## Choosing an item

`ApplyHeroEquipmentRequest` runs for one slot. These arrays have one entry for each slot:

| Field | What |
|---|---|
| `g_hero.pending_item` | a request: the player or a state wants this item |
| `g_hero.selected_item` | the item that the slot changes to |
| `g_hero.saved_item` | the item to go back to; 0x77 means nothing |
| `g_hero.restore_item` | 1: go back to `saved_item` now |
| `g_chosen_items` | what the player chose last |

**The hand.** Square brings the Wrench, and Circle, L1 or L2 brings back the chosen weapon. A press counts for three
frames for the Wrench. `force_wrench` does the same without a button. While `item_use_locked` is set the hand keeps what
it has, and while `item_select_blocked` is set it goes to the Wrench.

Three items never come into the hand. They act at once, and the request is cleared:

- the Synthenoid makes its helpers 1.5 above the hero's place;
- the Clank Zapper uses one shot and sets `beam_hit`;
- the Shield Charger makes the shield.

**The feet.** On a grind rail the Grindboots come by themselves, on magnetic ground the Gravity Boots, if the hero owns
them. What was there before goes to `saved_item`.

**The back.** Water brings the Hydro-Pack and a levitator state the Levitator. When it is over, the old pack comes back.

## The mobys

`SpawnHeroItemMobies` makes the mobys that are missing. The model of a weapon is read from the disc first, by
`SwitchCachedDiscAsset`. A new item in the hand must wait until `respawn_frame`. A weapon with no shots sets
`out_of_ammo` to 255 as it comes out.

The helmet and the boots are not made when the hero has the fourth armor or when one of the four
[skin cheats](cheats.md) is on.

## Using the item in the hand

`ProcessHeroEquippedItemInput` looks at the button and picks the next state of the hero. It does nothing when the hero is
in a vehicle, when the Wrench is in the air, or when the slot is not ready.

| Item | What starts it | State |
|---|---|---|
| Wrench | see below | `WRENCH_COMBO`, `WRENCH_THROW`, `WRENCH_SLAM` |
| Swingshot | see below | `GRAPPLE_SWING`, `GRAPPLE_SHOOT`, `PULL_SHOOT` |
| Bomb Glove, Decoy Glove, Glove of Doom (item 15) | Circle after 23 ready frames, with a shot left | `GLOVE_THROW` when standing, crouching or walking slowly; else only the arm moves |
| Chopper and its better kind (65) | Circle is held, after 23 ready frames | `AIMED_ATTACK` |
| Tractor Beam | Circle | none: it locks on to a moby, or lets go of it |

The Tractor Beam looks 20 far, and drops what a wall hides.

### The Wrench

- **On the ground** Square starts the combo. With R1 held the Wrench is thrown. A press counts for 10 frames.
- **In the air** Square starts the slam, from frame 11 of the jump. A press counts for 14 frames, and for 18 in a high
  or a double jump. When the ground is near (0.1 on the way up, 0.57 on the way down) it is a normal hit.
- **In a combo** the next hit starts at `HeroAttack.next_frame` of the hit that runs. A press before that counts for up to
  15 frames, back to `HeroAttack.buffer_frame`. With R1 held the next one is a throw.

### The Swingshot

It has three kinds of targets. Each has a function that finds the best one in every frame:

| Target | Function | Reach | Turn | What happens |
|---|---|---|---|---|
| `MOBY_CLASS_SWINGSHOT_NODE_2` | `hero_find_swingshot_node_in_front` | 16 | 45°, 70° when falling from a swing | the hero swings from it |
| `MOBY_CLASS_SWINGSHOT_NODE` | `hero_find_active_swingshot_node` | 30 | 30° | the hero is pulled to it |
| `MOBY_CLASS_BLUE_SWINGSHOT_TARGET` | `hero_find_blue_swingshot_target` | 30 | 30° | the target is pulled |

- While the player looks around in first person the turn is 5° for all three.
- `hero_score_target_by_heading` gives each target a score, and the lowest wins. A target off the screen gets 10 more.
- The last two must be 4 or more away. The first must not be more than 3 below the hero.
- A node can have its own reach (`max_range`) and a cuboid in which the hero cannot use it (`clip_volume`).
- A wall between the hero and the target makes it unusable.

If a swing node and a pull node are both in sight, the one with the lower score is used. The blue target comes last.

The hook is a moby of its own (`MOBY_CLASS_SWINGSHOT_HOOK`). `swingshot_update` moves it, with six states for each kind
of target (`enum SwingshotState` in `include/pvars/swingshot.h`):

| State | What happens |
|---|---|
| `FLY` | The hook flies to the target. |
| `HIT` | It is at the target. |
| `TIGHTEN` | The rope waves less and less. When it is nearly straight the hero, or the target, starts to move. |
| `HOLD` | The hook stays on the target until the hero is done. |
| `LET_GO` | The hook gets its speed for the way back. |
| `RETURN` | It flies back to the Swingshot. |

- To pull, the hook flies 48 units in a second. To swing, it takes 7 frames for any distance, or 5 frames when the
  Swingshot came out less than half a second ago (6 and 4 on PAL). It comes back with 80 units in a second.
- The wave of the rope starts at 0.28 and the rope is tight under 0.168.
- The hero is pulled only if the button is still held and the target is more than 3.5 away. If not, the hook comes back.

## Left over from RAC1

Two items have a row in the table but no name, icon or ammo, and no level has code for their mobys. The moby class says
what they are: RAC1 has the same class in every level. The other cut weapons are in
[cut_content.md](cut_content.md#weapons).

| Item | What | Class | What the row still has |
|---|---|---|---|
| 11 | Suck Cannon | 849 | held in both hands, price 2000 |
| 15 | Glove of Doom | 229 | thrown like the Bomb Glove, damage 3 |
