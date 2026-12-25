#include "structs/moby.h"

/* A row of the level's weapon table. */
typedef struct {
    u8 unk_00[0x70];
    /* 0x70 */ f32 scale;
    u8 unk_74[0x6C];
} WeaponRow;

/* Moby.pvars of the owner, as far as it is used here. */
typedef struct {
    u8 unk_00[0x10];
    /* 0x10 */ Moby *spawned[1]; /* one for each slot */
} OwnerVars;

extern u8 g_hoverbomb_weapon_index[]; /* which row */
extern WeaponRow g_weapon_l00_table[];
extern float g_linked_effect_scale __attribute__((sda));

/* The linker's names for four functions that have another address in each level. */
extern void ref_L00_003FEAC8_00(void *unused, void *position, void *direction); /* part_spawn_sparks_along_segment */
extern float ref_L00_003FEAC8_01(void *vector); /* FastVecLength (assumed) */
extern int ref_L00_003FEAC8_02(int min, int max); /* math_random_int_range (assumed) */
/* Makes the moby (assumed). */
extern Moby *ref_L00_003FEAC8_03(void *position, void *direction, void *owner, float length, float scale, int count,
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
    row = g_weapon_l00_table + g_hoverbomb_weapon_index[0];
    scale = row->scale;
    ref_L00_003FEAC8_00(owner, position, direction);
    length = ref_L00_003FEAC8_01(direction_copy);
    spawned = ref_L00_003FEAC8_03(position, direction_copy, owner, length, scale, ref_L00_003FEAC8_02(1, 30),
                                  g_linked_effect_scale);
    vars->spawned[slot] = spawned;
    if (spawned != 0) {
        spawned->parent = owner;
    }
}
