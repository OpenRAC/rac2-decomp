# Weapons and items

The table that has all numbers of the weapons, what each weapon costs and how much it hurts, and where its code is. How
the hero chooses and holds an item is in [hero.md](hero.md).

Where facts come from: **(code)** read from the C, which is what a line without a tag is; **(data)** read from the
tables of the USA version v1.01; **(assumed)** a guess that fits. Nothing was tested in a running game. The format
follows rac1-decomp's page of the same name.

## The table

`g_weapon_table` in the executable has a [`WeaponRow`](../../include/structs/weapon_row.h) of 0xE0 bytes for each item
and each level of a weapon. The levels have copies of their own (`g_weapon_table_l00` and others).

- The first 56 rows are the items ([`enum ItemId`](../../include/enums/item_id.h)). The rows after them are the better
  kinds of weapons and armor.
- `next_row` is the row after an upgrade and `prev_row` the one before; 0 ends the chain.
- `g_item_slot_to_record[ITEM_...]` is the row that the hero's weapon has now. At the start it is the item's own number
  (data). So the code of a weapon reads
  `g_weapon_table[g_item_slot_to_record[ITEM_LANCER]].damage`, and an upgrade only changes one byte.
- `level` is 0 for the first kind. Many weapons test it to choose the look or the way of the upgraded one.
- `g_item_owned_flags[ITEM_...]` says what the hero has.
- The names in the enum are the English texts of `name_text` (data).

## Prices and ammo

(data) The second price of ammo is `round_price_kind4`. A dash means that the weapon has none.

| Weapon | Item | Price | One ammo | In a pickup | Start | Most |
|---|---|---|---|---|---|---|
| OmniWrench | 10 | - | - | - | - | - |
| Bomb Glove | 12 | 1000 | 5 / 25 | 3 | 10 | 40 |
| Visibomb Gun | 14 | 15000 | 100 / 200 | 1 | 10 | 20 |
| Sheepinator | 16 | - | - | - | - | - |
| Decoy Glove | 17 | 5000 | 10 / 50 | 2 | 10 | 20 |
| Tesla Claw | 18 | 8000 | 1 / 10 | 10 | 300 | 300 |
| Chopper | 22 | 5000 | 4 | 5 | 35 | 35 |
| Pulse Rifle | 23 | 20000 | 50 | 1 | 8 | 8 |
| Seeker Gun | 24 | 5000 | 20 | 2 | 25 | 25 |
| Hoverbomb Gun | 25 | 120000 | 50 | 2 | 10 | 10 |
| Blitz Gun | 26 | 15000 | 5 | 4 | 40 | 40 |
| Minirocket Tube | 27 | 50000 | 50 | 5 | 25 | 25 |
| Plasma Coil | 28 | 150000 | 50 | 2 | 15 | 15 |
| Lava Gun | 29 | 25000 | 1 | 20 | 200 | 200 |
| Lancer | 30 | 1000 | 1 | 25 | 200 | 200 |
| Synthenoid | 31 | 65000 | 100 | 1 | 12 | 12 |
| Spiderbot Glove | 32 | 15000 | 50 | 3 | 8 | 8 |
| Bouncer | 37 | 100000 | 50 | 4 | 25 | 25 |
| Miniturret Glove | 41 | 25000 | 15 | 2 | 20 | 20 |
| Gravity Bomb | 42 | 1000 | 50 | 1 | 8 | 8 |
| Zodiac | 43 | 1500000 | 10000 | 1 | 4 | 4 |
| RYNO II | 44 | 1000000 | 50 | 10 | 100 | 100 |
| Shield Charger | 45 | 100000 | 100 | 5 | 5 | 5 |
| Walloper | 53 | 8000 | - | - | - | - |
| Clank Zapper | 9 | 1000000 | 100 / 500 | 1 | 10 | 30 |

The Lancer and the Gravity Bomb have the price 1000 although the hero gets them for nothing; so have many gadgets
(assumed: a value nobody changed).

## Levels and damage

(data) `damage` is the main number. `damage_more` has up to three others, which each weapon uses in its own way.
`xp_next` is the experience at which the weapon goes to the next row; the step from the second to the third row has
none, because the Mega kinds are bought.

| Weapon | Row | Damage | Other damages | Experience | Most ammo |
|---|---|---|---|---|---|
| OmniWrench | 10 | 1 | 2, -, - | - | - |
| OmniWrench | 74 | 4 | 8, -, - | - | - |
| OmniWrench | 75 | 8 | 16, -, - | - | - |
| OmniWrench | 111 | 8 | 16, -, - | - | - |
| OmniWrench | 112 | 12 | 20, -, - | - | - |
| OmniWrench | 113 | 18 | 24, -, - | - | - |
| Bomb Glove | 12 | 2 | - | - | 40 |
| Mega Bomb Glove | 115 | 20 | - | - | 60 |
| Visibomb Gun | 14 | 6 | - | - | 20 |
| Mega Visibomb | 117 | 60 | - | - | 30 |
| Sheepinator | 16 | - | - | 900 | - |
| Black Sheepinator | 72 | - | - | - | - |
| Sheepinator | 109 | - | - | 5000 | - |
| Black Sheepinator | 110 | - | - | - | - |
| Decoy Glove | 17 | - | - | - | 20 |
| Mega Decoy | 118 | 60 | - | - | 30 |
| Tesla Claw | 18 | 2 | - | - | 300 |
| Mega Tesla Claw | 114 | 20 | - | - | 400 |
| Chopper | 22 | 1 | -, -, 0.1 | 400 | 35 |
| Multi-Star | 65 | 2 | -, -, 0.2 | - | 35 |
| Mega Multi-Star | 83 | 5 | -, -, 0.5 | 5000 | 50 |
| Ultra Multi-Star | 84 | 8 | -, -, 0.8 | - | 70 |
| Pulse Rifle | 23 | 10 | -, 5, - | 150 | 8 |
| Vaporizer | 66 | 20 | 20, 10, - | - | 8 |
| Mega Vaporizer | 87 | 40 | -, 20, - | 4400 | 12 |
| Ultra Vaporizer | 88 | 80 | -, 40, - | - | 20 |
| Seeker Gun | 24 | 6 | 1, 3, - | 1050 | 25 |
| HK22 Gun | 67 | 6 | 3, 3, - | - | 20 |
| Mega HK22 Gun | 85 | 16 | -, 8, - | 10600 | 40 |
| Ultra HK22 Gun | 86 | 24 | -, 12, - | - | 50 |
| Hoverbomb Gun | 25 | 30 | -, -, 3 | 3500 | 10 |
| Tetrabomb Gun | 70 | 30 | -, -, 3 | - | 10 |
| Mega Tetrabomb Gun | 103 | 30 | -, -, 3 | 10000 | 15 |
| Ultra Tetrabomb Gun | 104 | 100 | -, -, 10 | - | 25 |
| Blitz Gun | 26 | 3 | -, -, 0.3 | 750 | 40 |
| Blitz Cannon | 68 | 6 | -, -, 0.6 | - | 40 |
| Mega Blitz Cannon | 91 | 20 | -, -, 2 | 7000 | 50 |
| Ultra Blitz Cannon | 92 | 40 | -, -, 4 | - | 60 |
| Minirocket Tube | 27 | 12 | 6, -, 1.2 | 4000 | 25 |
| Megarocket Cannon | 69 | 18 | 7, -, 1.8 | - | 25 |
| Mega Mega Rocket | 99 | 30 | -, -, 2.2 | 8000 | 40 |
| Ultra Mega Rocket | 100 | 60 | -, -, 6 | - | 60 |
| Plasma Coil | 28 | 18 | 12, -, 1.8 | 2100 | 15 |
| Plasma Storm | 62 | 24 | 16, -, 2.4 | - | 15 |
| Mega Plasma Storm | 101 | 30 | 25, -, 2 | 8000 | 25 |
| Ultra Plasma Storm | 102 | 50 | 40, -, 4 | - | 50 |
| Lava Gun | 29 | 6 | 4, -, 0.6 | 1400 | 200 |
| Meteor Gun | 63 | 8 | 2, -, 0.8 | - | 200 |
| Mega Meteor Gun | 95 | 12 | -, -, 0.8 | 4000 | 300 |
| Ultra Meteor Gun | 96 | 24 | -, -, 1.6 | - | 400 |
| Lancer | 30 | 0.5 | -, 0.25, - | 280 | 200 |
| Heavy Lancer | 60 | 0.67 | -, 0.34, - | - | 300 |
| Mega Heavy Lancer | 79 | 4 | -, 2.5, - | 8000 | 400 |
| Ultra Heavy Lancer | 80 | 8 | -, 5, - | - | 500 |
| Synthenoid | 31 | 0.75 | -, 0.38, - | 1200 | 12 |
| Kilonoid | 61 | 0.5 | 5, 0.25, - | - | 12 |
| Mega Kilonoid | 93 | 4 | 25, 3.25, - | 4000 | 20 |
| Ultra Kilonoid | 94 | 8 | 50, 6, - | - | 40 |
| Spiderbot Glove | 32 | 12 | -, -, 1.2 | 1000 | 8 |
| Tankbot Glove | 78 | 18 | -, -, 1.8 | - | 8 |
| Mega Tankbot Glove | 105 | 30 | - | 8000 | 16 |
| Ultra Tankbot Glove | 106 | 100 | - | - | 24 |
| Bouncer | 37 | 6 | 3, -, - | 1700 | 25 |
| Heavy Bouncer | 76 | 12 | 6, -, - | - | 25 |
| Mega Heavy Bouncer | 97 | 24 | 8, -, - | 5000 | 40 |
| Ultra Heavy Bouncer | 98 | 50 | 15, -, - | - | 60 |
| Miniturret Glove | 41 | 0.7 | -, 0.35, - | 750 | 20 |
| Megaturret Glove | 64 | 4.1 | -, 2.05, - | - | 20 |
| Mega Megaturret | 89 | 8.2 | -, 4.1, - | 6000 | 30 |
| Ultra Megaturret | 90 | 18 | -, 9, - | - | 50 |
| Gravity Bomb | 42 | - | 4, -, 0.4 | 200 | 8 |
| Mini-Nuke | 71 | - | 12, -, 1.2 | - | 8 |
| Mega Mini-Nuke | 81 | - | 150, -, 15 | 12000 | 20 |
| Ultra Mini-Nuke | 82 | - | 250, -, 25 | - | 30 |
| Zodiac | 43 | 100 | - | - | 4 |
| RYNO II | 44 | 100 | 10, -, - | - | 100 |
| Shield Charger | 45 | 1 | - | 450 | 5 |
| Tesla Barrier | 77 | 5 | - | - | 8 |
| Mega Tesla Barrier | 107 | 24 | 100, -, - | 6000 | 10 |
| Ultra Tesla Barrier | 108 | 64 | 200, -, - | - | 15 |
| Walloper | 53 | 3 | - | - | - |
| Mega Walloper | 116 | 30 | - | - | - |
| Clank Zapper | 9 | 16 | - | 2500 | 30 |
| Clank Shocker | 73 | 20 | - | - | 30 |

## Where the code is

Most are in `src/levels/shared/`. Found by the class of the moby, or by the `ITEM_...` that the file asks the table for.

| Weapon | Files |
|---|---|
| Bomb Glove | [bomb_glove_shot_update_l15.c](../../src/levels/shared/weapons/shots/bomb_glove_shot_update_l15.c), [bomb_glove_shot_update_l04.c](../../src/levels/shared/weapons/shots/bomb_glove_shot_update_l04.c): the bomb in flight |
| Visibomb Gun | [visibomb_gun_update.c](../../src/levels/shared/weapons/visibomb_gun_update.c), [visibomb_create_missile.c](../../src/levels/shared/weapons/visibomb_create_missile.c), [visibomb_missile_update.c](../../src/levels/shared/weapons/visibomb_missile_update.c) |
| Tesla Claw | [tesla_claw_update.c](../../src/levels/shared/gameplay/objects/tesla_claw_update.c): the claw. `lock_on_tether_update.c` of each level: a chain of 20 points from the hand to one target, two with the Mega one |
| Decoy Glove | [decoy_update.c](../../src/levels/shared/gameplay/objects/decoy_update.c), [decoy_create_projectile.c](../../src/levels/shared/weapons/shots/decoy_create_projectile.c) |
| Sheepinator | [sheepinator_update.c](../../src/levels/shared/gameplay/objects/sheepinator_update.c), [sheepinator_find_target.c](../../src/levels/shared/gameplay/movement/sheepinator_find_target.c), [sheepinator_update_beam_shape.c](../../src/levels/shared/effects/sheepinator_update_beam_shape.c); the sheep: [sheep_update.c](../../src/levels/shared/gameplay/objects/sheep_update.c), [dark_sheep_update.c](../../src/levels/shared/gameplay/objects/dark_sheep_update.c) |
| OmniWrench | [wrench_update.c](../../src/levels/shared/gameplay/objects/wrench_update.c) |
| Chopper, Multi-Star | [chopper_update.c](../../src/levels/shared/gameplay/objects/chopper_update.c), [guided_rocket_create.c](../../src/levels/shared/weapons/guided_rocket_create.c), [guided_rocket_update.c](../../src/levels/shared/weapons/guided_rocket_update.c): the star that flies |
| Pulse Rifle, Vaporizer | [vaporizer_update.c](../../src/levels/shared/weapons/vaporizer_update.c), [vaporizer_bolt_update.c](../../src/levels/shared/weapons/vaporizer_bolt_update.c), [beam_fire_with_muzzle_flash.c](../../src/levels/shared/effects/light/beam_fire_with_muzzle_flash.c) |
| Seeker Gun, HK22 | [seeker_gun_update.c](../../src/levels/shared/weapons/seeker_gun_update.c), [hk22_update.c](../../src/levels/shared/gameplay/objects/hk22_update.c), [seeker_apply_projectile_hit.c](../../src/levels/shared/weapons/shots/seeker_apply_projectile_hit.c) |
| Hoverbomb Gun, Tetrabomb Gun | [hoverbomb_gun_update.c](../../src/levels/shared/weapons/hoverbomb_gun_update.c), [tetrabomb_gun_update.c](../../src/levels/shared/weapons/tetrabomb_gun_update.c), [hoverbomb_projectile_update.c](../../src/levels/shared/weapons/shots/hoverbomb_projectile_update.c), [projectile_damage_nearby_on_hit.c](../../src/levels/shared/weapons/shots/projectile_damage_nearby_on_hit.c) |
| Blitz Gun, Blitz Cannon | [blitz_gun_update.c](../../src/levels/shared/weapons/blitz_gun_update.c), [update_spread_weapon.c](../../src/levels/shared/weapons/update_spread_weapon.c) |
| Minirocket Tube, Megarocket Cannon | [minirocket_tube_update.c](../../src/levels/shared/gameplay/objects/minirocket_tube_update.c), [megarocket_cannon_update.c](../../src/levels/shared/gameplay/objects/megarocket_cannon_update.c), [homing_shot_update.c](../../src/levels/shared/weapons/shots/homing_shot_update.c) |
| Plasma Coil, Plasma Storm | [thrown_shot_update.c](../../src/levels/shared/weapons/shots/thrown_shot_update.c), [plasma_coil_draw_beams.c](../../src/levels/shared/render/plasma_coil_draw_beams.c), [lightning_build_and_draw_ribbon.c](../../src/levels/shared/effects/light/lightning_build_and_draw_ribbon.c) |
| Lava Gun, Meteor Gun | [lava_gun_update.c](../../src/levels/shared/weapons/lava_gun_update.c), [lava_gun_update_blobs.c](../../src/levels/shared/weapons/lava_gun_update_blobs.c), [meteor_gun_update.c](../../src/levels/shared/weapons/meteor_gun_update.c) |
| Lancer | [lancer_update.c](../../src/levels/shared/gameplay/objects/lancer_update.c) |
| Synthenoid, Kilonoid | [synthenoid_update.c](../../src/levels/shared/weapons/synthenoid_update.c), [kilonoid_update.c](../../src/levels/shared/weapons/kilonoid_update.c), [kilonoid_spawn.c](../../src/levels/shared/weapons/kilonoid_spawn.c), [homing_shot_update_2.c](../../src/levels/shared/weapons/shots/homing_shot_update_2.c), [update_auto_target_fire.c](../../src/levels/shared/effects/update_auto_target_fire.c) |
| Spiderbot Glove, Tankbot Glove | [update_exploding_trail_projectile.c](../../src/levels/shared/effects/update_exploding_trail_projectile.c), [update_steered_moby.c](../../src/levels/01_oozla/update_steered_moby.c): the bot that the player steers |
| Bouncer | [bouncer_update.c](../../src/levels/shared/weapons/bouncer_update.c), [update_bouncing_blast_projectile.c](../../src/levels/shared/effects/update_bouncing_blast_projectile.c) |
| Megaturret Glove | [megaturret_glove_update.c](../../src/levels/shared/weapons/megaturret_glove_update.c) |
| Gravity Bomb, Mini-Nuke | [gravity_bomb_launcher_update.c](../../src/levels/shared/weapons/gravity_bomb_launcher_update.c), [mini_nuke_update.c](../../src/levels/shared/gameplay/objects/mini_nuke_update.c), [blast_update.c](../../src/levels/shared/effects/blast_update.c), [mini_nuke_blast_create.c](../../src/levels/shared/effects/mini_nuke_blast_create.c) |
| RYNO II | [update_lock_on_weapon.c](../../src/levels/shared/weapons/update_lock_on_weapon.c), [homing_shot_update_3.c](../../src/levels/shared/weapons/shots/homing_shot_update_3.c), [shot_draw_impact_beam.c](../../src/levels/shared/weapons/shots/shot_draw_impact_beam.c) |
| Shield Charger, Tesla Barrier | [tesla_barrier_update.c](../../src/levels/shared/gameplay/objects/tesla_barrier_update.c) |
| Clank Zapper | [hero_update_lock_on_weapon_fire.c](../../src/levels/shared/hero/hero_update_lock_on_weapon_fire.c), [update_beam_damage_and_particles.c](../../src/levels/shared/effects/update_beam_damage_and_particles.c) |

## How a hit is sent

A shot fills a [`HitInfo`](../../include/structs/hit_info.h): who sends it, the kind and strength, the class of the
weapon, the damage and which way it pushes. It goes to `CollLine` or `coll_process_hit`, which send it to what they
meet, or straight to `QueueMobyImpact`. There it waits as an [`Impact`](../../include/structs/impact.h) until the moby
asks for it in its own update. `push.w` is `HIT_PUSH_MARK` when the sender chose the push.
