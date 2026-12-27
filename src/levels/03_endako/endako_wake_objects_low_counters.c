#include "common.h"
#include "pvars/endako_boss.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "structs/weapon_row.h"

/* The -G8 sibling of endako_boss_start_area_objects.c: with -G8 the level globals are re-materialised at each use, as in retail. */

extern s32 g_level_frame_count_l03;
extern Moby *g_moby_pool_start_l03;
extern u8 g_item_owned_flags[] __attribute__((sda));
extern u8 g_item_slot_to_record[];
extern s32 g_item_ammo_counts[];
extern WeaponRow g_weapon_table_l03[];
extern s16 *g_moby_group_lists_alt[];

/* Every 64th tick: when one of the 56 tracked entries is below a tenth of its limit, wakes the
   objects listed for the state that are in range. */
void endako_wake_objects_low_counters(Moby *self)
{
    EndakoBossVars *state = self->pvars;
    s32 low = 0;
    Moby *obj;
    u8 *pos;
    s16 *list;
    s32 i;

    if ((g_level_frame_count_l03 & 0x3F) == 0) {
        for (i = 0; i < 0x38; i++) {
            if (g_item_owned_flags[i] != 0) {
                WeaponRow *e = &g_weapon_table_l03[g_item_slot_to_record[i]];
                s16 limit = *(s16 *)((u8 *)e + 0x40);
                if (limit != 0 && (f32)g_item_ammo_counts[i] < (f32)limit * 0.1f) {
                    low = 1;
                }
            }
        }
    }
    if (low != 0) {
        list = g_moby_group_lists_alt[state->wake_list];
        if (list != 0) {
            do {
                obj = &g_moby_pool_start_l03[(u16)*list & 0x7FFF];
                if (moby_is_state_six(obj) != 0 && *(s32 *)(obj->pvars + 0x100) >= 0x3D) {
                    pos = obj->position;
                    if (fast_vec_dist(g_hero.motion.pos, pos) > 3.0f) {
                        nanotech_crate_init(obj);
                        moby_fuse_linked_objects(obj, pos, obj->rot, 0, 0);
                    }
                }
            } while (*list++ >= 0);
        }
    }
}
