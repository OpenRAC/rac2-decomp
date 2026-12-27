#include "names.h"
/* part_spawn_linked_effect_with_sparks_pal, the PAL copy of part_spawn_linked_effect_with_sparks: the same C with the 30-frame lifetime
   becomes 25; the callees are PAL's part_spawn_sparks_along_segment_pal and SpawnProjectile_pal. */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "vector_math.h"

typedef struct {
    u8 pad00[0x10];
    char *spawned[1];
} SpawnSlots;

extern u8 g_hoverbomb_weapon_index[];
extern float g_linked_effect_scale __attribute__((sda));

extern void part_spawn_sparks_along_segment_pal(void *unused, void *pos, void *direction);
extern char *SpawnProjectile_pal(void *pos, void *direction, void *owner, float length, float scale, int count, float param);

/* Sparks along direction from pos, then spawns an object there, stores it in the owner's
   slot and links it back to the owner. */
void part_spawn_linked_effect_with_sparks_pal(Moby *owner, char *position, void *direction, int slot)
{
    SpawnSlots *vars = owner->pvars;
    float direction_copy[4] __attribute__((aligned(16)));
    float scale;
    WeaponRow *row;
    float length;
    Moby *spawned;

    qcopy(direction_copy, direction);
    row = (WeaponRow *)&g_weapon_table_l00[g_hoverbomb_weapon_index[0]].is_weapon;
    scale = row->damage;
    part_spawn_sparks_along_segment_pal(owner, position, direction);
    length = FastVecLength(direction_copy);
    spawned = SpawnProjectile_pal(position, direction_copy, owner, length, scale, math_random_int_range(1, 25), g_linked_effect_scale);
    vars->spawned[slot] = spawned;
    if (spawned != 0) {
        spawned->parent = owner;
    }
}
