#include "common.h"
#include "structs/path.h"
#include "game/hero.h"
#include "game/animation.h"
#include "game/moby.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pvars/swamp_monster_arm.h"
#include "pvars/swamp_monster.h"
extern int g_level_frame_count_l01[] __attribute__((sda));
extern LevelPath *g_paths_l01[];
extern Moby *g_moby_pool_start_l01 MACRO_ADDR;

/* Sets up the swamp monster arm when it appears, then starts its idle or attack animation (PAL). */
void swamp_monster_arm_init_pal(Moby *moby)
{
    SwampMonsterArmVars *vars = moby->pvars;

    vars->info.look_range = FloatToInt(5.0f);
    vars->info.look_height = FloatToInt(32.0f);
    vars->info.is_living = 1;
    moby->scale = moby->pclass->scale * 2.5f;
    qcopy(vars->home, moby->position);
    if (!g_level_frame_count_l01[0] && moby->group != MOBY_NO_GROUP)
        *vars->shared_delay = 0;
    vars->info.aim_height = 2.0f;
    vars->info.radius = 8;
    vars->info.weight = 3;
    vars->info.morph = 3;
    vars->attack_delay = 0;
    if (vars->path_index != -1)
        path_compute_segment_lengths_l01(g_paths_l01[vars->path_index]);
    vars->aim_target = vars->waiting_target;
    if (vars->is_turned_right)
        moby->flags |= MOBY_MIRRORED;
    if (vars->splash_index != -1) {
        vars->aim_target = vars->asleep_target;
        if (&g_moby_pool_start_l01[vars->splash_index] &&
            g_moby_pool_start_l01[vars->splash_index].state != 254 &&
            g_moby_pool_start_l01[vars->splash_index].state != 253) {
            moby->draw_dist = 0x3FF;
            moby->update_dist = 255;
            if (vars->asleep_height > 0.0f)
                moby->position[2] = vars->asleep_height;
            if (vars->is_second_kind)
                anim_start_immediate(moby, 8, 0);
            else
                anim_start_immediate(moby, 5, 0);
            moby_set_state(moby, 0, SWAMP_ARM_SLEEPS);
        } else {
            vars->splash_index = -1;
        }
    }
    if (vars->splash_index == -1) {
        if (vars->start_height > 0.0f)
            moby->position[2] = vars->start_height;
        vars->attack_delay = 100;
        anim_start_immediate(moby, 0, 0);
        moby->anim_speed = 0.0f;
        moby->flags &= ~MOBY_IS_TARGET;
        moby_set_state(moby, 0, SWAMP_ARM_IS_UNDER_WATER);
    }
}
