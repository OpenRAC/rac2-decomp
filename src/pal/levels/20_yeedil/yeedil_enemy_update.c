#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pvars/yeedil_enemy.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"

extern void object_life_timer_update_pal(char *);
extern void trooper_aim_at_target_pal(char *);
extern void anim_start_blended_pal(char *, s32, s32, s32);
extern char *projectile_spawn_l09_pal(char *, char *, char *, s32, s32, float, float, float, float);
extern char *part_spawn_blast_effect_moby_pal(char *, char *, char *, float);
extern void SetDeathBits_pal(char *, s32, s32);
extern int g_current_game_mode_l20;
extern int g_level_progress_stage_l20 __attribute__((nosda));
extern int g_level_frame_count_l20;
extern CameraSystem g_camera_l20;
extern float g_yeedil_enemy_speed __attribute__((sda));
extern float g_yeedil_enemy_scale __attribute__((sda));

/* Runs the per-frame states of this enemy: it picks its animation by state, spreads a trail effect while it walks, and removes itself when it dies. */
void yeedil_enemy_update_pal(Moby *moby)
{
    char bufA[0x10];
    char bufB[0x40];
    char bufC[0x10];
    YeedilEnemyVars *state;

    state = moby->pvars;
    object_life_timer_update_pal(moby);
    if (g_current_game_mode_l20 == 2 && g_level_progress_stage_l20 >= 5) {
        DeleteMoby(moby);
        return;
    }
    switch (moby->state) {
    case 2:
        if (flag_set_first_pending(moby) != 0 && moby->next_seq != 0)
            anim_start_blended_pal(moby, 0, 0, 0x8);
        if (moby->in_view != 0 && moby->state_time >= 0x97)
            moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (flag_set_first_pending(moby) != 0 && moby->next_seq != 1)
            anim_start_blended_pal(moby, 1, 0, 0xC);
        if ((g_level_frame_count_l20 & 0xF) == (((int)moby >> 8) & 0xF)) {
            moby_transform_joint_to_world(moby, 2, bufA);
            moby_transform_joint_point(moby, 2, bufB);
            vec_scale_to_length(bufC, bufB, g_yeedil_enemy_speed * PAL_SPEED(PER_SEC(1)));
            projectile_spawn_l09_pal(bufA, moby, bufC, 1, 1, (float)state->info.damage,
                              g_yeedil_enemy_scale, 1.0f, 1.0f);
        }
        if (moby->in_view == 0 || moby->state_time >= 0x97)
            moby_set_state(moby, 2, -1);
        break;
    case 4:
        if (flag_set_first_pending(moby) != 0 && moby->next_seq != 2)
            anim_start_blended_pal(moby, 2, 0, 0x8);
        if (moby->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(moby, 2, -1);
        break;
    case 5:
        FastVecSub(bufA, (void * *)g_camera_l20.pos, moby->position);
        vec_scale_to_length(bufA, bufA, 1.0f);
        part_spawn_blast_effect_moby_pal(moby, moby->position, bufA, 0.0f);
        SetDeathBits_pal(moby, 0, 3);
        DeleteMoby(moby);
        return;
    default:
        break;
    case 1:
        return;
    }
    trooper_aim_at_target_pal(moby);
}
