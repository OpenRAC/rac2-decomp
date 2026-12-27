#include "names.h"
/* part_spawn_linked_effect_with_sparks_pal, the PAL copy of part_spawn_linked_effect_with_sparks: the same C with the 30-frame lifetime
   becomes 25; the callees are PAL's part_spawn_sparks_along_segment_pal and SpawnProjectile_pal. */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"


typedef struct {
    u8 pad00[0x10];
    char *spawned[1];
} SpawnSlots;

extern u8 g_hoverbomb_weapon_index[];
extern float g_linked_effect_scale __attribute__((sda));

extern void ref_L00_003FEAC8_00(void *unused, void *pos, void *direction);
extern float ref_L00_003FEAC8_01(void *vec);
extern int ref_L00_003FEAC8_02(int min, int max);
extern char *ref_L00_003FEAC8_03(void *pos, void *direction, void *owner, float length, float scale, int count, float param);

/* Sparks along direction from pos, then spawns an object there, stores it in the owner's
   slot and links it back to the owner. */
void part_spawn_linked_effect_with_sparks_pal(Moby *obj, char *pos, void *direction, int slot)
{
    SpawnSlots *slots = obj->pvars;
    float dir[4] __attribute__((aligned(16)));
    float scale;
    WeaponRow *entry;
    float length;
    Moby *spawned;

    qcopy(dir, direction);
    entry = (WeaponRow *)&g_weapon_table_l00[g_hoverbomb_weapon_index[0]].is_weapon;
    scale = entry->damage;
    ref_L00_003FEAC8_00(obj, pos, direction);
    length = ref_L00_003FEAC8_01(dir);
    spawned = ref_L00_003FEAC8_03(pos, dir, obj, length, scale, ref_L00_003FEAC8_02(1, 25), g_linked_effect_scale);
    slots->spawned[slot] = spawned;
    if (spawned != 0) {
        spawned->parent = obj;
    }
}
