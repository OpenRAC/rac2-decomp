#include "common.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"

#include "pvars/snivelak_aiming_and_debris.h"
#include "structs/moby.h"

extern s32 func_313EA0(s32);
extern u8 *g_beam_definition_table[] __attribute__((sda));
extern u8 g_snivelak_boss_state;
extern u8 *g_path_l16_table[];
extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);
extern u8 *g_moby_instance_table[] __attribute__((sda));
extern s32 g_group_id_limit[] __attribute__((sda));

/* Steers the object toward the next point of its path (the state's table and cursor at
   0x294/0x2A4); advances the cursor once within half a unit, and returns 1 when the path is done. */
s32 path_follow_points_pal(Moby *moby)
{
    float point[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    SnivelakAimingAndDebrisVars *state = moby->pvars;
    u8 *path = g_path_l16_table[state->path];

    if (state->path_point >= *(s32 *)path)
        return 1;
    qcopy(point, path + 16 + state->path_point * 16);
    FastVecSub(step, point, moby->position);
    vec_scale_to_length(step, step, 0.24000001f);
    hero_set_control_motion_and_step(moby, step);
    if (state->third_part_lost != 0) {
        if (fast_vec_dist(moby->position, point) < 0.5f)
            (state->path_point)++;
    } else {
        if (vec_distance_xy(moby->position, point) < 0.5f)
            (state->path_point)++;
    }
    return 0;
}

