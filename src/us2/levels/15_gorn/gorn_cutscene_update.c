#include "common.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/text.h"
#include "game/collision.h"
/* gorn_cutscene_update_us2, the v2.00 copy of gorn_cutscene_update: the same C, where the first pass
   also stops the owner's sound and clears its slot id, then deletes g_gate_first_l15 and
   g_gate_second_l15 when their field 0x34 is set. The last stage drops the g_feltzin_challenge_data_l15 count,
   snd_clamp_copy_volumes and MemcardSave, and calls level_set_visited first instead of last. */

#include "moby_classes.h"
#include "pvars/gorn_controller.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/collision.h"

typedef float Vector[4] __attribute__((aligned(16)));

extern int g_mission_initialized_l15 __attribute__((sda));
extern int g_gorn_cutscene_started_flag __attribute__((sda));
extern int g_gorn_cutscene_active_flag __attribute__((sda));
extern int g_gorn_message_counter __attribute__((sda));
extern float g_cutscene_camera_rotation_l15[4] SDATA(D_L15_001B1540);
/* Retail takes the camera position's address $gp-relative and reaches its z absolutely. */
extern float g_cutscene_camera_pos[4] MACRO_ADDR;
extern float camera_pos[4] SDATA(D_L15_001B1550);
extern int g_player_view_mode_l15 NOT_SDA;
extern u8 *g_gate_first_l15 __attribute__((sda));
extern u8 *g_gate_second_l15 __attribute__((sda));
extern int g_level_frame_count_l15;
extern Moby *g_moby_pool_start_l15;
extern CollisionHit g_collision_hit_l15;

extern void gorn_finish_challenge_stage_us2(void *, int);

typedef struct {
    /* 0x000 */ u8 pad_000[0x14];
    /* 0x014 */ s32 unk_014;
    /* 0x018 */ u8 pad_018[0x258];
    /* 0x270 */ s32 voice_id;
} GornCutsceneVars;

/* Gorn challenge stage 1 setup and check (USA v2.00): on the first pass starts the scene, then
   once all ships are gone it runs the camera cutscene and finishes the stage. */
void gorn_cutscene_update_us2(Moby *moby)
{
    Vector step;
    Vector ahead;
    Vec4 up;
    Vector basis[3];
    GornControllerVars *vars = (GornControllerVars *)moby->pvars;

    if (g_mission_initialized_l15 == 0) {
        u8 **list;
        int i, count;
        Moby *owner_moby = &g_moby_pool_start_l15[vars->linked_moby];
        GornCutsceneVars *owner_data = owner_moby->pvars;
        int voice_id = owner_data->voice_id;

        if (voice_id != -1) {
            VoicePoolRow *entry = VOICE_ROW(voice_id);

            if ((u8 *)entry->voice.moby == owner_moby && entry->voice.state != VOICE_FREE)
                snd_stop_voice(voice_id);
        }
        owner_data->voice_id = -1;
        owner_data->unk_014 = 0;
        g_player_view_mode_l15 = 0;
        g_mission_initialized_l15 = 1;
        music_Unpause();
        space_reset_enemy_kinds();
        space_set_no_enemies(0);
        vars->timer_6C = 30;
        list = space_get_enemy_kinds();
        count = cam_is_look_skipped();
        for (i = 0; i < count; i++) {
            if (((Moby *)list[i])->oclass == MOBY_CLASS_GORN_SHIP)
                space_spawn_enemy_group(list[i], 1);
        }
        if (g_gate_first_l15 != 0 && *(unsigned short *)(g_gate_first_l15 + 0x34) != 0) {
            DeleteMoby(g_gate_first_l15);
            g_gate_first_l15 = 0;
        }
        if (g_gate_second_l15 != 0 && *(unsigned short *)(g_gate_second_l15 + 0x34) != 0) {
            DeleteMoby(g_gate_second_l15);
            g_gate_second_l15 = 0;
        }
    }
    if (group_count_alive(space_find_enemy_kind(MOBY_CLASS_GORN_SHIP)) != 0)
        return;
    if (g_level_frame_count_l15 < 6)
        return;
    if (g_gorn_cutscene_started_flag == 0) {
        Moby *target_moby;
        u8 *target_pos;
        float distance;

        if (fast_dec_word_timer(&vars->timer_6C) == 0)
            return;
        vars->timer_6C = 60;
        effect_remove_family_mobys();
        target_moby = &g_moby_pool_start_l15[vars->linked_moby];
        target_pos = target_moby->position;
        qcopy(camera_pos, target_pos);
        vec_scale_to_length(step, target_moby->rot_rows[0], 196.0f);
        distance = 25.0f;
        FastVecAdd(ahead, target_pos, step);
        if (CollLine(target_pos, ahead, 0, target_moby, 0) != 0) {

            if ((u8 *)g_collision_hit_l15.moby != 0 && ((Moby *)g_collision_hit_l15.moby)->oclass == MOBY_CLASS_GORN_SHIP)
                distance = fast_vec_dist(g_collision_hit_l15.point.f, target_pos);
        }
        if (distance < 16.0f)
            distance = -32.0f;
        else
            distance = distance * 0.5f;
        vec_scale_to_length(step, target_moby->rot_rows[0], distance);
        FastVecAdd(camera_pos, camera_pos, step);
        g_cutscene_camera_pos[2] -= 16.0f;
        up.q = 0;
        up.f[2] = 1.0f;
        qcopy(basis[0], target_moby->rot_rows[0]);
        qcopy(basis[2], up.f);
        FastVecCross(basis[1], basis[0], basis[2]);
        basis[0][3] = basis[1][3] = basis[2][3] = 0.0f;
        mat_get_euler_angles(basis, g_cutscene_camera_rotation_l15);
        ship_start_scene(camera_pos, g_cutscene_camera_rotation_l15, 300);
        moby->state = 3;
        g_gorn_cutscene_started_flag = 1;
    } else if (g_gorn_cutscene_active_flag != 0) {
        if (fast_dec_word_timer(&vars->timer_6C) == 0)
            return;
        vars->timer_6C = 10;
        level_set_visited(0x10);
        moby_switch(&g_moby_pool_start_l15[*(int *)&vars->next_moby], 1);
        g_gorn_message_counter = 0;
        g_gorn_cutscene_active_flag = 0;
        space_set_ship_stopped(1);
    } else if (fast_dec_word_timer(&vars->timer_6C) != 0) {
        space_reset_enemy_kinds();
        gorn_finish_challenge_stage_us2(moby, 0);
    }
}
