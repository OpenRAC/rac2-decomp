#include "common.h"
#include "pvars/todano_hero_tracking.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern SoundVoices g_sound_state;
extern float g_tracking_head_value __attribute__((sda));
extern float g_tracking_head_max_yaw __attribute__((sda));
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern float FastAddRotations(float, float);
extern float math_fabs(float);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern char *moby_l00_spawn_child(void *, int, int);
extern void snd_stop_voice(int);
extern void DeleteMoby(void *);
extern void func_002A0F48(void *);
extern void *moby_get_hit(void *, int, int);
extern int PlayMobySound(int, int, void *);
extern float math_approach_target_with_direction_mode(void *, float, void *, int, float, float, float);
extern void moby_update_eased_node(void *, void *, int, float, float);

/* Updates a moby of class 2154. It turns its head to follow the hero while the hero is close,
   plays a looping effect while it turns, and removes itself when hit. */
void hero_tracking_head_update(Moby *moby) {
    TodanoHeroTrackingVars *vars = moby->pvars;
    float yaw = 0, pitch = 0;
    float acceleration, damping;
    float half_pitch, half_yaw;

    moby->flags |= MOBY_NO_BOUNDS;
    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        yaw = 0;
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 16.0f) {
            moby->state = 2;
            if (moby->next_seq != 1)
                anim_start_blended(moby, 1, 0, 30);
        }
        if (moby_get_hit(moby, 0x4010000, 0) && !vars->unbreakable)
            moby_set_state(moby, 3, -1);
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2: {
        float *target;

        yaw = FastAddRotations(fast_subtract_rotations(fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]), moby->rot[2]), 1.5707964897155762f);
        target = &g_hero.motion;
        pitch = fast_arc_tan(vec_distance_xy(target, moby->position), moby->position[2] - g_hero.motion.pos[2]);
        if (vec_distance_xy(moby->position, target) > 20.0f) {
            moby->state = 1;
            if (moby->next_seq != 0)
                anim_start_blended(moby, 0, 0, 30);
        }
        if (moby_get_hit(moby, 0x4010000, 0) && !vars->unbreakable)
            moby_set_state(moby, 3, -1);
        moby->hit_slot = MOBY_NO_HIT;
        break;
    }
    case 3:
        moby_l00_spawn_child(moby, 0x1132, moby->update_dist);
        PlayMobySound(0, 0, moby);
        {
            int effect_id = vars->effect_id;
            VoicePoolRow *effect;

            if (effect_id != -1) {
                effect = VOICE_ROW(effect_id);
                if ((u8 *)effect->voice.moby == moby && effect->voice.state)
                    snd_stop_voice(effect_id);
            }
        }
        vars->effect_id = -1;
        DeleteMoby(moby);
        return;
    }
    if (math_fabs(fast_subtract_rotations(yaw, vars->yaw)) > g_tracking_head_max_yaw * 0.017453294f) {
        VoicePoolRow *effect = VOICE_ROW(vars->effect_id);

        if ((u8 *)effect->voice.moby != moby || !effect->voice.state)
            vars->effect_id = PlayMobySound(1, 4, moby);
    } else {
        int effect_id = vars->effect_id;
        VoicePoolRow *effect;

        if (effect_id != -1) {
            effect = VOICE_ROW(effect_id);
            if ((u8 *)effect->voice.moby == moby && effect->voice.state)
                snd_stop_voice(effect_id);
        }
        vars->effect_id = -1;
    }
    acceleration = 0.03f;
    math_approach_target_with_direction_mode(&vars->yaw, yaw, &vars->yaw_velocity, 0, 0.0017453295f, 0.0017453295f, 0.10471977f);
    damping = 0.3f;
    math_approach_target_with_direction_mode(&vars->pitch, pitch, &vars->pitch_velocity, 0, 0.0017453295f, 0.0017453295f, 0.10471977f);
    half_pitch = vars->pitch * 0.5f;
    half_yaw = vars->yaw * 0.5f;
    vars->unk_068 = half_yaw;
    vars->unk_060 = half_pitch;
    vars->head_turn.goal[0] = half_pitch;
    vars->head_turn.goal[2] = half_yaw;
    moby_update_eased_node(moby, vars, 0, acceleration, damping);
    moby_update_eased_node(moby, &vars->head_turn, 1, acceleration, damping);
    func_002A0F48(moby);
    moby->bsphere[3] = g_tracking_head_value;
}
