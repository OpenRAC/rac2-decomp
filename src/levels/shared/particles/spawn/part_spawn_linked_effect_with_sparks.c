#include "structs/weapon_row.h"
#include "names.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/particles.h"

/* Moby.pvars of the owner, as far as it is used here. */
typedef struct {
    u8 unk_00[0x10];
    /* 0x10 */ Moby *spawned[1]; /* one for each slot */
} OwnerVars;

extern u8 g_hoverbomb_weapon_index[]; /* which row */
extern WeaponRow g_weapon_table_l00[];
extern float g_linked_effect_scale __attribute__((sda));

/* The linker's names for four functions that have another address in each level. */
/* Makes the moby (assumed). */
extern Moby *SpawnProjectile(void *position, void *direction, void *owner, float length, float scale, int count,
                                 float param);

/* Throws sparks from a position in a direction, spawns a moby there and stores it in a slot of its owner. */
void part_spawn_linked_effect_with_sparks(Moby *owner, void *position, void *direction, int slot)
{
    OwnerVars *vars = owner->pvars;
    float direction_copy[4] __attribute__((aligned(16)));
    float scale;
    WeaponRow *row;
    float length;
    Moby *spawned;

    qcopy(direction_copy, direction);
    row = g_weapon_table_l00 + g_hoverbomb_weapon_index[0];
    scale = row->damage;
    part_spawn_sparks_along_segment(owner, position, direction);
    length = FastVecLength(direction_copy);
    spawned = SpawnProjectile(position, direction_copy, owner, length, scale, math_random_int_range(1, 30),
                                  g_linked_effect_scale);
    vars->spawned[slot] = spawned;
    if (spawned != 0) {
        spawned->parent = owner;
    }
}
