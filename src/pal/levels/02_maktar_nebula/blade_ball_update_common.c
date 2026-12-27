#include "common.h"
#include "moby_classes.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "vector_math.h"

#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
#include "pvars/blade_ball.h"
#include "structs/impact.h"
extern void blade_ball_explode_pal(u8 *);
extern float moby_update_aim_target_strength_pal(u8 *, u8 *);
extern void gfx_start_color_fade_pal(Moby *, char *);
extern void blade_ball_update_targeting(u8 *);
extern CameraSystem g_camera_l02;
extern float g_blade_ball_push_speed __attribute__((sda));
extern float g_blade_ball_random_spread_min __attribute__((sda));
extern float g_blade_ball_random_spread_max __attribute__((sda));
extern float g_blade_ball_up_speed __attribute__((sda));
extern float g_blade_ball_angle_spread_min __attribute__((sda));
extern float g_blade_ball_angle_spread_max __attribute__((sda));

/* Maintain the held effect slot and react to contacts with another actor. */
void blade_ball_update_common_pal(Moby *object)
{
    float velocity[4];
    float random[4];
    BladeBallVars *state = object->pvars;
    Impact *contact;
    float amount;
    float scale;
    float push;

    if (object->state == 0) {
        state->blocks.move = &state->move.radius;
        object->scale *= 0.75f;
        state->slot = -1;
        state->info.look_range = FloatToInt(15.0f);
        state->info.look_height = FloatToInt(4.0f);
        state->swerve = math_random_float_range(-state->swerve, state->swerve) * DEG(1);
        object->update_dist = 0x80;
        state->closest = 1;
        state->speed *= PAL_SPEED(PER_SEC(1));
        moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(100)), PAL_SPEED(PER_SEC(100)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        get_moby_color(object, (s32 *)&state->color, (s32 *)&state->color_2, (s32 *)&state->unk_1A8);
        state->move.radius = 0.75f;
        state->move.max_step_up = 0.75f;
        state->move.clearance = 0;
        state->info.aim_height = 0;
        state->was_hit = 0;
        state->move.max_step_down = 0.5f;
        state->move.max_slope = DEG(65);
        state->move.walk_angle = DEG(30);
        state->move.gravity = PAL_ACCEL(PER_SEC_SQ(10));
        state->move.flags |= 0x14;
        state->info.weight = 3;
        blade_ball_explode_pal(object);
    }
    if (object->in_view && fast_vec_dist(object->position, g_camera_l02.pos) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 0x16;
    }
    if (object->behavior >= 2) {
        if (!snd_is_voice_playing_for_owner(object, state->slot))
            state->slot = PlayMobySound(1, 4, object);
    } else if (snd_is_voice_playing_for_owner(object, state->slot)) {
        s32 slot = state->slot;
        if (slot != -1) {
            VoicePoolRow *record = VOICE_ROW(slot);
            if ((u8 *)record->voice.moby == object && record->voice.state)
                snd_stop_voice(slot);
        }
        state->slot = -1;
    }
    contact = moby_get_hit(object, 0x10000, 0);
    if (contact && *(u8 **)(&contact->source)) {
        s16 kind = contact->source->oclass;
        if (kind == MOBY_CLASS_SND_EMITTER)
            *(s32 *)(&contact->damage) = 0;
        else if (object->in_view == 0 && kind == MOBY_CLASS_BEAM_HAZARD)
            *(s32 *)(&contact->damage) = 0;
    }
    amount = moby_update_aim_target_strength_pal(object, contact);
    object->hit_slot = MOBY_NO_HIT;
    if (amount != 0.0f) {
        scale = PAL_ACCEL(PER_SEC_SQ(1));
        push = g_blade_ball_push_speed * scale;
        state->info.health -= amount;
        vec_scale_to_length(velocity, (float *)contact->push, push);
        vec_random_direction(random, g_blade_ball_random_spread_min * scale, g_blade_ball_random_spread_max * scale);
        FastVecAdd(velocity, velocity, random);
        velocity[2] = math_random_float_range(g_blade_ball_up_speed, g_blade_ball_up_speed) * scale;
        velocity[3] = HIT_PUSH_MARK;
        FastVecAdd(state->move.velocity, state->move.velocity, velocity);
        vec_random_direction(random, g_blade_ball_angle_spread_min * PAL_ACCEL(DEG_PER_SEC_SQ(1)), g_blade_ball_angle_spread_max * PAL_ACCEL(DEG_PER_SEC_SQ(1)));
        state->angle_170 = FastAddRotations(state->angle_170, random[0]);
        state->angle_174 = FastAddRotations(state->angle_174, random[1]);
        state->angle_178 = FastAddRotations(state->angle_178, random[2]);
        gfx_start_color_fade_pal(object, &state->flash);
        moby_set_state(object, 13, 4);
    }
    if (object->state >= 2 && state->info.morph == 2)
        blade_ball_explode_pal(object);
    blade_ball_update_targeting(object);
}
