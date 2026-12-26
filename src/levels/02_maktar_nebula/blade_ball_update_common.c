#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
#include "pvars/blade_ball.h"

extern s32 FloatToInt(float);
extern float math_random_float_range(float, float);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern void get_moby_color(u8 *, s32 *, s32 *, s32 *);
extern void blade_ball_explode(u8 *);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(u8 *);
extern s32 snd_is_voice_playing_for_owner(s32, s32);
extern s32 PlayMobySound(s32, s32, char *);
extern void snd_stop_voice(s32);
extern void *moby_get_hit(void *, u32, s32);
extern float moby_update_aim_target_strength(u8 *, u8 *);
extern void vec_scale_to_length(float *, float *, float);
extern void vec_random_direction(float *, float, float);
extern void FastVecAdd(float *, float *, float *);
extern float FastAddRotations(float, float);
extern void gfx_start_color_fade(s32, char *);
extern void moby_set_state(u8 *, s32, s32);
extern void blade_ball_update_targeting(u8 *);
extern u8 g_camera_l02_position[];
extern SoundVoices g_sound_state;
extern float g_blade_ball_push_speed __attribute__((sda));
extern float g_blade_ball_random_spread_min __attribute__((sda));
extern float g_blade_ball_random_spread_max __attribute__((sda));
extern float g_blade_ball_up_speed __attribute__((sda));
extern float g_blade_ball_angle_spread_min __attribute__((sda));
extern float g_blade_ball_angle_spread_max __attribute__((sda));

/* Maintain the held effect slot and react to contacts with another actor. */
/* Common work for the PX6 BladeBall each frame: sets it up on the first frame, keeps its sound going and hurts it when the player hits it. */
void blade_ball_update_common(Moby *object)
{
    float velocity[4];
    float random[4];
    BladeBallVars *state = object->pvars;
    u8 *contact;
    float amount;
    float scale;
    float push;

    if (object->state == 0) {
        state->blocks.move = &state->move.radius;
        object->scale *= 0.75f;
        state->slot = -1;
        state->info.look_range = FloatToInt(15.0f);
        state->info.look_height = FloatToInt(4.0f);
        state->unk_190 = math_random_float_range(-state->unk_190, state->unk_190) * 0.017453294f;
        object->update_dist = 0x80;
        state->closest = 1;
        state->unk_198 *= 0.016666668f;
        moby_set_controller_speed_limits(object, 0.027777778f, 1.6666667f, 0.001163553f, 0.10471977f);
        get_moby_color(object, (s32 *)&state->unk_1A0, (s32 *)&state->unk_1A4, (s32 *)&state->unk_1A8);
        state->move.radius = 0.75f;
        state->move.max_step_up = 0.75f;
        *(s32 *)&state->move.clearance = 0;
        *(s32 *)&state->info.aim_height = 0;
        state->unk_1B8 = 0;
        state->move.max_step_down = 0.5f;
        state->move.max_slope = 1.1344641f;
        state->move.walk_angle = 0.52359885f;
        state->move.gravity = 0.0027777778f;
        *(u32 *)&state->move.flags |= 0x14;
        state->info.weight = 3;
        blade_ball_explode(object);
    }
    if (object->in_view && fast_vec_dist(object->position, g_camera_l02_position) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 0x16;
    }
    if (object->behavior >= 2) {
        if (!snd_is_voice_playing_for_owner((s32)object, state->slot))
            state->slot = PlayMobySound(1, 4, (char *)object);
    } else if (snd_is_voice_playing_for_owner((s32)object, state->slot)) {
        s32 slot = state->slot;
        if (slot != -1) {
            VoicePoolRow *record = VOICE_ROW(slot);
            if ((u8 *)record->voice.moby == object && record->voice.state)
                snd_stop_voice(slot);
        }
        state->slot = -1;
    }
    contact = moby_get_hit(object, 0x10000, 0);
    if (contact && *(u8 **)(contact + 0x20)) {
        s16 kind = *(s16 *)(*(u8 **)(contact + 0x20) + 0xAA);
        if (kind == 0xA03 /* moby class 2563 */)
            *(s32 *)(contact + 0x2C) = 0;
        else if (object->in_view == 0 && kind == 0xB89 /* moby class 2953 */)
            *(s32 *)(contact + 0x2C) = 0;
    }
    amount = moby_update_aim_target_strength(object, contact);
    object->hit_slot = MOBY_NO_HIT;
    if (amount != 0.0f) {
        scale = 0.00027777778f;
        push = g_blade_ball_push_speed * scale;
        state->info.health -= amount;
        vec_scale_to_length(velocity, (float *)(contact + 0x10), push);
        vec_random_direction(random, g_blade_ball_random_spread_min * scale, g_blade_ball_random_spread_max * scale);
        FastVecAdd(velocity, velocity, random);
        velocity[2] = math_random_float_range(g_blade_ball_up_speed, g_blade_ball_up_speed) * scale;
        velocity[3] = HIT_PUSH_MARK;
        FastVecAdd(state->move.velocity, state->move.velocity, velocity);
        vec_random_direction(random, g_blade_ball_angle_spread_min * 0.0000048481375f, g_blade_ball_angle_spread_max * 0.0000048481375f);
        state->angle_170 = FastAddRotations(state->angle_170, random[0]);
        state->angle_174 = FastAddRotations(state->angle_174, random[1]);
        state->angle_178 = FastAddRotations(state->angle_178, random[2]);
        gfx_start_color_fade((s32)object, &state->unk_050);
        moby_set_state(object, 13, 4);
    }
    if (object->state >= 2 && state->info.morph == 2)
        blade_ball_explode(object);
    blade_ball_update_targeting(object);
}
