#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/render.h"

#include "moby_classes.h"
#include "pvars/tether.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern Moby *g_moby_pool_start_l02;
extern unsigned short g_tether_link_id NOT_SDA;
extern float g_tether_capture_distance __attribute__((sda));
extern float g_tether_distance_offset __attribute__((sda));
extern float g_tether_turn_step __attribute__((sda));
extern float g_tether_turn_limit __attribute__((sda));
extern float g_tether_speed_base __attribute__((sda));
extern float g_tether_speed_scale __attribute__((sda));
extern float g_tether_break_separation __attribute__((sda));
extern float g_tether_strand_params[4] __attribute__((sda, aligned(16)));
extern float effectOffset003E87D8[4] SDATA(D_L02_001B0BF0);
extern float math_approach_target_with_direction_mode(void *, void *, int, float, float, float, float);
extern void tether_pull_entity_pal(void *);
extern int tether_swing_entity_pal(void *);
extern void path_enemy_start_fall(void *, void *);
extern void platform_start_fall(void *, void *);
extern void DrawMirroredRibbons_pal(char *);

/* Updates a tether actor's capture, release, turning and attached effect. */
void tether_update_pal(Moby *moby) {
    TetherVars *state = moby->pvars;
    Moby *target = &g_moby_pool_start_l02[state->linked_moby];
    float local[4] __attribute__((aligned(16)));
    switch (moby->state) {
    case 0:
        state->yaw_goal = moby->rot[2];
        if (state->linked_moby != -1) {
            moby_set_state(moby, 1, -1);
            if (g_moby_pool_start_l02[state->linked_moby].oclass == 0x9BC) {
                Moby *effect = CreateMoby(MOBY_CLASS_PROGRESS_PICKUP);
                state->effect_moby = effect;
                if (effect) {
                    moby_init_child_from_parent(effect, moby);
                    *(unsigned short *)((state->effect_moby) + 0x34) |= 2;
                }
            }
        } else {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 1:
        if ((target->flags & MOBY_IS_TARGET) && g_hero.lock_moby == target &&
            vec_distance_xy(target->position, moby->position) < g_tether_capture_distance) {
            moby_set_flag_bit(target, 1);
            vec_clear_128(state->velocity);
            moby_set_state(moby, 2, -1);
            break;
        }
        break;
    case 2:
        {
            float separation;
            float turn_step, turn_limit;
            float angle = FastAddRotations(fast_arc_tan(
                target->position[0] - moby->position[0],
                target->position[1] - moby->position[1]), PI);
            if (FastDiffRots(angle, moby->rot[2]) > (PI / 2))
                angle = FastAddRotations(angle, PI);
            turn_step = g_tether_turn_step * PAL_ACCEL(DEG_PER_SEC_SQ(1));
            turn_limit = g_tether_turn_limit * PAL_SPEED(DEG_PER_SEC(1));
            math_approach_target_with_direction_mode(&moby->rot[2], &state->turn_speed, 0, angle, turn_step, turn_step * 3.0f, turn_limit);
            tether_pull_entity_pal(moby);
            separation = vec_distance_xy(moby->position, g_hero.motion.pos);
            if (g_hero.lock_moby != target || separation > g_tether_break_separation) {
                float distance, scaled_distance;
                g_hero.lock_moby = 0;
                distance = fast_vec_dist(moby->position, g_hero.motion.pos) - g_tether_distance_offset;
                if (distance < 0.0f)
                    distance = 0.0f;
                scaled_distance = distance * PAL_SPEED(PER_SEC(1));
                ((Moby *)target)->flags &= 0xEFFF;
                state->radius = g_tether_speed_base * PAL_SPEED(PER_SEC(1)) + g_tether_speed_scale * scaled_distance;
                PlayMobySound(0, 0, moby);
                moby_set_state(moby, 3, -1);
            } else {
                g_hero.locked_on = 2;
                follow_camera_turn_to_point_at(moby->position, DEG(45), 0.0f);
                follow_camera_start_slide();
                follow_camera_set_lateral_spring(0.03f, 0.2f);
                if (target->flags & MOBY_IS_TARGET)
                    break;
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 3:
        if (flag_set_first_pending(moby)) {
            qzero_nc(state->velocity);
            PlayMobySound(0, 0, moby);
        }
        if (tether_swing_entity_pal(moby)) {
            moby_set_flag_bit(target, 0);
            if (target->oclass == MOBY_CLASS_PATH_FOLLOWER_AI) {
                path_enemy_start_fall(target, state->velocity);
                g_tether_link_id = 0xFFFF;
            } else {
                platform_start_fall(target, state->velocity);
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if (math_fabs(state->turn_speed) > 0.0052359886f) {
        VoicePoolRow *slot = VOICE_ROW(state->sound);
        if ((char *)slot->voice.moby != moby || slot->voice.state == VOICE_FREE)
            state->sound = PlayMobySound(1, 4, moby);
        if (moby->state != 2)
            state->turn_speed = 0;
    } else {
        int voice_index = state->sound;
        if (voice_index != -1) {
            VoicePoolRow *slot = VOICE_ROW(voice_index);
            if ((char *)slot->voice.moby == moby && slot->voice.state)
                snd_stop_voice(voice_index);
        }
        state->sound = -1;
    }
    if (state->effect_moby) {
        matrix_mul_vec3(local, effectOffset003E87D8, moby->rot_rows);
        FastVecAdd((state->effect_moby) + 0x10, local, moby->position);
        *(float *)((state->effect_moby) + 0xF8) = moby->rot[2];
        *(float *)((state->effect_moby) + 0x2C) = *(float *)(*(char **)((state->effect_moby) + 0x24) + 0x24) * g_tether_strand_params[3];
    }
    if (flag_is_third_pending_set(target))
        gfx_add_draw_callback_first(DrawMirroredRibbons_pal, moby);
}
