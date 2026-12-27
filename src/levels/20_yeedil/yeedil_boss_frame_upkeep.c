#include "common.h"
#include "moby_classes.h"
#include "pvars/yeedil_boss.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/ui.h"

extern void joint_turn_update(void *, void *, int, float, float);


extern void yeedil_boss_update_camera(char *);

extern void yeedil_boss_spawn_minions_edge(char *);


extern void *yeedil_boss_spawn_minion_at_point(char *);


extern void joint_turn_set_cheat_scale(void *, float *, int, int, float);

extern float g_local_to_world_vec[] SDATA(D_L20_001B20B0);

extern float g_yeedil_smoothed_value __attribute__((sda));

/* Does the upkeep shared by every state of the big enemy. It updates the health display, camera and spawning, applies its tilt, ages it and moves it. */
void yeedil_boss_frame_upkeep(Moby *moby) {
    Moby *self = moby;
    YeedilBossVars *vars = moby->pvars;
    Moby *linked_moby;
    char *dst;
    char *src;
    VecQuad before, after, delta;
    float tilt;
    unsigned short frames;

    if (moby->behavior != 6) {
        hud_start_overlay(0xA, 0,
                         vars->info.health
                         / IntToFloat(vars->info.max_health));
        yeedil_boss_update_camera(moby);
        yeedil_boss_spawn_minions_edge(moby);
    }
    joint_turn_update(moby, &vars->joint0_turn, 0, 0.015f, 0.3f);
    if (vars->timer_1810 > 0) {
        if (fast_dec_word_timer(&vars->timer_1810) != 0) {
            yeedil_boss_spawn_minion_at_point(moby);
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
    dst = ((char *)vars->home);
    src = moby->position;
    qcopy(dst, src);
    tilt = vars->tilt;
    if (tilt != 0.0f || vars->grab_turn != 0.0f) {
        moby->rot[0] = tilt;
        moby->rot[1] = vars->grab_turn;
        matrix_mul_vec3(&before, g_local_to_world_vec, moby->rot_rows);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        matrix_mul_vec3(&after, g_local_to_world_vec, moby->rot_rows);
        FastVecSub(&delta, &after, &before);
        FastVecSub(src, src, &delta);
    }
    moby_update_ground_check(moby);
    frames = moby->state_time;
    moby->shadow_light = 2;
    if (frames <= 0xFFFE) {
        moby->state_time = frames + 1;
    }
    joint_turn_set_cheat_scale(moby, (float *)(&vars->joint0_turn), 0, 1, g_yeedil_smoothed_value);
}
