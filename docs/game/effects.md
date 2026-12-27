# Effects

Particles, explosions, trails and lights. How they get into the picture: [render.md](render.md). The code is in
`src/game/particles/` and `src/game/effects/`, and for the levels in `src/levels/shared/particles/`, `effects/` and
`render/`.

Colours are words with red in the lowest byte: `0xAABBGGRR`. Alpha 128 is full.

## Particles

A [`Particle`](../../include/structs/particle.h) has 64 bytes, and it is RAC1's record: 32 that all types share (texture,
colour, size, place, spin, timer) and 32 that its type uses as it wants
([`structs/particles/`](../../include/structs/particles/)).

- `part_alloc(type)` gives a particle, or 0 when there is none left. `part_kill` frees it.
- [`part_init_update_table`](../../src/game/particles/part_init_update_table.c) puts an update function for each type in a
  table. It is called once a frame for each particle, and most types free themselves when their timer is over.
- RAC1 has 81 types, RAC2 has 111 (`enum ParticleType`).
- `blend` is `PARTICLE_BLENDS` (over what is behind it) or `PARTICLE_ADDS` (makes that brighter).

The `part_spawn_*` functions make the usual ones: smoke, sparks, drops, debris.

There is a second, simpler kind: 512 [`EffectRecord`](../../include/structs/effect_record.h) sprites that drift, turn and
fade. They have no type.

## Explosions

`SpawnExplosion` makes the moby of an explosion and writes in its variables
([`ExplosionVars`](../../include/structs/explosion.h)) how many moon rocks, silvers, molten rocks, clouds and
lines it has, and if it has a shell and a distortion. These are the developers' own names: the "Make your own effect"
menu of the Insomniac Museum shows them. About 300 files call it. `moby_explode_into_parts` lets the pieces of a model
fly apart.

A larger blast is a [`BlastRecord`](../../include/structs/blast_effect.h) with up to 320 pieces.

## Trails, beams and lightning

- A trail keeps the last places of something and draws a ribbon through them:
  [`moby_trail.h`](../../include/structs/moby_trail.h), [`trail_node.h`](../../include/structs/trail_node.h).
- Lightning is a [`LightningBolt`](../../include/structs/lightning_bolt.h) between two places.
- The ends of a tether have small jagged bolts of five points ([`tether.h`](../../include/structs/tether.h)).
- Most of them are drawn with [`WorldQuad`](../../include/structs/world_quad.h).

## Round worlds

On a round moon "up" is not the same everywhere. Something that flies takes one of 128
[`EffectSlot`](../../include/structs/effect_slot.h) records with `part_alloc_effect_slot`. It keeps which way is up, and
`part_steer_effect_direction` bends the way of the shot with the ground (assumed).

## Lights

A [`PointLight`](../../include/structs/point_light.h) has a colour, a place and how far it shines. It is RAC1's record.
