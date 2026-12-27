#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/ui.h"
#include "game/animation.h"
#include "game/moby.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/yeedil_boss.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void yeedil_boss_update_camera_pal(char *);
extern void yeedil_boss_spawn_minions_edge_pal(char *);
extern void *yeedil_boss_spawn_minion_at_point_pal(char *);
extern void value_set_and_smooth_pal(void *, float *, float, int, int);
extern float g_local_to_world_vec[] SDATA(D_L20_001B20B0);
extern float g_yeedil_smoothed_value __attribute__((sda));

/* Does the upkeep shared by every state of the big enemy. It updates the health display, camera and spawning, applies its tilt, ages it and moves it. (PAL) */
void yeedil_boss_frame_upkeep_pal(Moby *moby) {
    Moby *self = moby;
    YeedilBossVars *vars = moby->pvars;
    Moby *linked_moby;
    char *saved_pos;
    char *moby_pos;
    VecQuad basis_before, basis_after, basis_delta;
    float tilt;
    unsigned short frame_count;

    if (moby->behavior != 6) {
        hud_start_overlay(0xA, 0,
                         vars->info.health
                         / IntToFloat(vars->info.max_health));
        yeedil_boss_update_camera_pal(moby);
        yeedil_boss_spawn_minions_edge_pal(moby);
    }
    joint_turn_update(moby, &vars->joint0_turn, 0, PAL_ACCEL(0.015f), PAL_ACCEL(0.3f));
    if (vars->timer_1810 > 0) {
        if (fast_dec_word_timer(&vars->timer_1810) != 0) {
            yeedil_boss_spawn_minion_at_point_pal(moby);
            vars->timer_1810 = -1;
        }
    }
    linked_moby = (char *)(s32)vars->linked_moby;
    if (linked_moby != 0) {
        if (linked_moby->oclass != MOBY_CLASS_ELECTRIC_ORB) {
            vars->linked_moby = 0;
        } else {
            if (linked_moby->state != MOBY_FREE) {
                if (linked_moby->state != MOBY_DELETED) {
                    goto copy;
                }
            }
            vars->linked_moby = 0;
        }
    }
copy:
    saved_pos = ((char *)vars->home);
    moby_pos = moby->position;
    qcopy(saved_pos, moby_pos);
    tilt = vars->tilt;
    if (tilt != 0.0f || vars->grab_turn != 0.0f) {
        moby->rot[0] = tilt;
        moby->rot[1] = vars->grab_turn;
        matrix_mul_vec3(&basis_before, g_local_to_world_vec, moby->rot_rows);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        matrix_mul_vec3(&basis_after, g_local_to_world_vec, moby->rot_rows);
        FastVecSub(&basis_delta, &basis_after, &basis_before);
        FastVecSub(moby_pos, moby_pos, &basis_delta);
    }
    moby_update_ground_check(moby);
    frame_count = moby->state_time;
    moby->shadow_light = 2;
    if (frame_count <= 0xFFFE) {
        moby->state_time = frame_count + 1;
    }
    value_set_and_smooth_pal(moby, (float *)(&vars->joint0_turn), g_yeedil_smoothed_value, 0, 1);
}
