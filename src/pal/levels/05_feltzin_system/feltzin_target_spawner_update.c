#include "common.h"
#include "structs/cuboid.h"
#include "pvars/feltzin_target_spawner.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

extern void *state_get_stored_pointer_value(u8 *a0);
extern void level_append_object(u8 *a0, s32 a1, s32 a2, s32 a3);
extern s32 list_count_ready_objects(u8 *a0);
extern void feltzin_target_spawner_init_pal(u8 *a0);
extern void feltzin_target_spawn_random_pal(u8 *a0);
extern u32 g_moby_group_lists_l05[];
extern Moby *g_moby_pool_start_l05[] __attribute__((sda));

/* State 0 waits for state_get_stored_pointer_value, then enters state 1. State 1 calls moby_process_collision_hit and, when the
   +0x26C timer of its state expires, picks an entry of the object's id list and passes that object
   (this one when the list has fewer than two entries) to feltzin_target_spawn_random_pal. */
void feltzin_target_spawner_update_pal(Moby *moby)
{
    FeltzinTargetSpawnerVars *vars = moby->pvars;
    Moby *target;
    s32 i;
    s32 list_count;

    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        if (state_get_stored_pointer_value(moby) == 0)
            return;
        feltzin_target_spawner_init_pal(moby);
        if (vars->is_done == 0)
            return;
        level_append_object(moby, 0, 0, 0);
        return;
    }

    moby_process_collision_hit(moby, 0, 1, 1);
    if (vars->is_done == 0)
        return;
    if (fast_dec_word_timer(&vars->delay) == 0)
        return;
    target = 0;
    list_count = list_count_ready_objects(moby);

    if (list_count >= 2) {
        s32 count = math_random_int_range(0, list_count - 1);
        u16 *entry_ptr = (u16 *)g_moby_group_lists_l05[moby->group];
        u16 entry;
        i = 0;
        do {
            entry = *entry_ptr;
            list_count = entry & 0x7FFF;
            if (i == count)
                goto found;
            i++;
            entry_ptr++;
        } while ((s16)entry >= 0);
        goto done;
found:
        target = &g_moby_pool_start_l05[0][list_count];
    } else {
        target = moby;
    }
done:
    if (target != 0)
        feltzin_target_spawn_random_pal(target);
    vars->delay = 0x64;
}
