#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"

#include "pvars/joba_drone.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
#include "structs/impact.h"

extern s32 g_hero_l11_input_blocked __attribute__((sda));
extern char g_camera_l11_position[];
extern float moby_update_aim_target_strength_pal(void *, void *);
extern void gfx_start_color_fade_pal(void *, void *);
extern void drone_update_lock_on(char *);
extern void drone_reset_to_idle_pal(char *);
extern u8 *arena_get_center_point(u8 *);
extern int arena_is_point_in_inner_zone(u8 *, u8 *);

/* The launcher's state handler: re-arms the shot, aims the head at the level's
   target and hands the launch to the level's helpers. */
void drone_launcher_update_state_pal(Moby *moby)
{
    JobaDroneVars *vars = moby->pvars;
    float push[4];
    float jitter[4];
    float to_center[4];
    float aim_damage;
    float dot;
    float length;
    int voice_index;
    Impact *slot;
    VoicePoolRow *voice;
    u8 *effect_obj;

    if (moby->state == 0) {
        *(s32 *)&vars->blocks.move = (int)&vars->move.radius;
        moby->scale *= 0.75f;
        vars->slot = -1;
        vars->info.look_range = FloatToInt(15.0f);
        vars->info.look_height = FloatToInt(12.0f);
        vars->sway =
            math_random_float_range(-vars->sway, vars->sway) *
            DEG(1);
        moby->update_dist = 0x80;
        vars->unk_1D4 = 1;
        vars->speed *= PAL_SPEED(PER_SEC(1));
        moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(100)), PAL_SPEED(PER_SEC(100)),
                      PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        vars->move.flags |= 4;
        vars->move.radius = 0.75f;
        vars->move.max_step_up = 0.75f;
        vars->move.clearance = 0;
        vars->move.max_step_down = 0.5f;
        vars->move.max_slope = DEG(65);
        vars->move.walk_angle = DEG(30);
        vars->move.gravity = PAL_ACCEL(PER_SEC_SQ(10));
        get_moby_color(moby, &vars->color, &vars->color_2, &vars->color_3);
        vars->info.weight = 3;
        vars->info.aim_height = 0;
        vars->unk_1EC = 0;
        drone_reset_to_idle_pal(moby);
    }
    if (vars->mode == 0 && moby->state != 0xE &&
        g_hero_l11_input_blocked == 0) {
        moby->flags |= MOBY_HAS_SHADOW;
        if (moby->in_view != 0) {
            if (fast_vec_dist(moby->position, g_camera_l11_position) < 24.0f) {
                moby_update_ground_check(moby);
                moby->shadow_range = 0x16;
            }
        }
    } else {
        moby->flags &= ~MOBY_HAS_SHADOW;
    }
    if (moby->behavior >= 2) {
        if (snd_is_voice_playing_for_owner(moby, vars->slot) == 0)
            vars->slot = PlayMobySound(1, 4, moby);
    } else {
        if (snd_is_voice_playing_for_owner(moby, vars->slot)) {
            voice_index = vars->slot;
            if (voice_index != -1) {
                voice = VOICE_ROW(voice_index);
                if ((char *)voice->voice.moby == moby && voice->voice.state != VOICE_FREE)
                    snd_stop_voice(voice_index);
            }
            vars->slot = -1;
        }
    }
    if (vars->mode != 0)
        vars->move.flags &= ~0x10;
    else
        vars->move.flags |= 0x10;
    slot = moby_get_hit(moby, 0x10000, 0);
    if (slot != 0) {
        effect_obj = *(u8 **)(&slot->source);
        if (effect_obj != 0) {
            if (*(short *)(effect_obj + 0xAA) == 0xA03)
                *(int *)(&slot->damage) = 0;
            else if (moby->in_view == 0 && *(short *)(effect_obj + 0xAA) == 0xB89)
                *(int *)(&slot->damage) = 0;
        }
    }
    aim_damage = moby_update_aim_target_strength_pal(moby, slot);
    moby->hit_slot = MOBY_NO_HIT;
    vars->info.health -= aim_damage;
    if (aim_damage != 0.0f) {
        if (moby->state != 3 && moby->state != 0xE) {
            vec_scale_to_length((char *)push, slot->push, 1.2f);
            vec_random_direction(jitter, -0.2f, 0.2f);
            FastVecAdd(push, push, jitter);
            if (vars->mode == 0) {
                push[2] = math_random_float_range(0.0f, 0.0f) * PAL_ACCEL(PER_SEC_SQ(1));
                push[3] = HIT_PUSH_MARK;
            } else {
                FastVecSub(to_center, arena_get_center_point(moby->parent),
                              moby->position);
                to_center[2] = 0.0f;
                vec_scale_to_length((char *)to_center, to_center, 1.0f);
                dot = FastVecDot(push, to_center);
                if (dot < 0.0f) {
                    vec_scale_to_length((char *)to_center, to_center, dot);
                    length = FastVecLength(push);
                    FastVecSub(push, push, to_center);
                    vec_scale_to_length((char *)push, push, length);
                }
            }
            FastVecAdd(vars->move.velocity, vars->move.velocity, push);
            vec_random_direction(jitter, PAL_ACCEL(DEG_PER_SEC(6)), PAL_ACCEL(DEG(0.4f)));
            vars->spin[0] = FastAddRotations(vars->spin[0], jitter[0]);
            vars->spin[1] = FastAddRotations(vars->spin[1], jitter[1]);
            vars->spin[2] = FastAddRotations(vars->spin[2], jitter[2]);
            gfx_start_color_fade_pal(moby, &vars->flash);
            moby_set_state(moby, 0xD, 4);
        }
    }
    if (vars->mode != 0) {
        matrix_from_basis_rows(vars->inverse_rot, moby->rot_rows);
        gravity_get_up_direction(moby->position, vars->up, 0);
        if (arena_is_point_in_inner_zone(moby->parent, (u8 *)moby->position) == 0) {
            vars->info.health = 0;
            moby_set_state(moby, 0xE, 4);
        }
        if (moby->state != 0xE) {
            length = moby->position[2];
            effect_obj = arena_get_center_point(moby->parent);
            FastVecSub(push, moby->position, effect_obj);
            push[2] = 0.0f;
            if (vector_length_sq(push) > 225.0f) {
                vec_scale_to_length((char *)push, push, 15.0f);
                effect_obj = arena_get_center_point(moby->parent);
                FastVecAdd(moby->position, push, effect_obj);
                moby->position[2] = length;
            }
        }
    }
    if (moby->state >= 2 && vars->info.morph == 2)
        drone_reset_to_idle_pal(moby);
    drone_update_lock_on(moby);
}
