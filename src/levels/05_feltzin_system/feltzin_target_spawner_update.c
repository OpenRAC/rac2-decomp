#include "common.h"
#include "structs/cuboid.h"
#include "pvars/feltzin_target_spawner.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

extern void *state_get_stored_pointer_value(u8 *a0);
extern void level_append_object(u8 *a0, s32 a1, s32 a2, s32 a3);
extern s32 list_count_ready_objects(u8 *a0);
extern void level_set_object_state_field(u8 *a0, s32 a1);
extern void feltzin_target_spawner_init(Moby *a0);
extern void feltzin_target_spawn_random(u8 *a0);

extern u32 g_moby_group_lists_l05[];
extern Moby *g_moby_pool_start_l05[] __attribute__((sda));

/* State 0 waits for state_get_stored_pointer_value, then enters state 1. State 1 calls moby_process_collision_hit and, when the
   +0x26C timer of its state expires, picks an entry of the object's id list and passes that object
   (this one when the list has fewer than two entries) to feltzin_target_spawn_random. */
void feltzin_target_spawner_update(Moby *moby)
{
    FeltzinTargetSpawnerVars *vars = moby->pvars;
    Moby *target;
    s32 i;
    s32 n;

    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        if (state_get_stored_pointer_value(moby) == 0)
            return;
        feltzin_target_spawner_init(moby);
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
    n = list_count_ready_objects(moby);

    if (n >= 2) {
        s32 count = math_random_int_range(0, n - 1);
        u16 *idPtr = (u16 *)g_moby_group_lists_l05[moby->group];
        u16 idWord;
        i = 0;
        do {
            idWord = *idPtr;
            n = idWord & 0x7FFF;
            if (i == count)
                goto found;
            i++;
            idPtr++;
        } while ((s16)idWord >= 0);
        goto done;
found:
        target = &g_moby_pool_start_l05[0][n];
    } else {
        target = moby;
    }
done:
    if (target != 0)
        feltzin_target_spawn_random(target);
    vars->delay = 0x78;
}

/* Puts the spawner object into its active state and clears its timers. */
void feltzin_target_spawner_init(Moby *moby) {
    FeltzinTargetSpawnerVars *vars = moby->pvars;

    moby->flags |= MOBY_OWN_MATRIX;
    moby->state = 1;
    *(s32 *)((u8 *)moby_get_motion_data(moby) + 0x148) = 0xA;
    moby_init_spawned_sub_object(moby, 1);
    vars->delay = 0;
    vars->count = 0;
    vars->info.health = 10.0f;
    level_set_object_state_field(moby, 0xFFFF);
}

/* shared native body of family 5a97ab89858c */
/* Fills a block with default values: corner coordinates of -1 and 1, zeroed fields. */
void corner_block_init_default(WorldQuad *p)
{
    p->clamp = GS_CLAMP_REPEAT;
    p->corners[0][2] = -1.0f;
    p->corners[1][2] = 1.0f;
    p->corners[2][2] = -1.0f;
    p->corners[3][2] = 1.0f;
    p->corners[0][1] = -1.0f;
    p->corners[2][1] = 1.0f;
    p->corners[3][1] = 1.0f;
    p->corners[0][0] = 0.0f;
    p->corners[1][0] = 0.0f;
    p->corners[2][0] = 0.0f;
    p->corners[3][0] = 0.0f;
    p->corners[0][3] = 1.0f;
    p->corners[1][3] = 1.0f;
    p->corners[2][3] = 1.0f;
    p->tex1 = GS_TEX1_SMOOTH;
    p->corners[1][1] = -1.0f;
    p->corners[3][3] = 1.0f;
}
