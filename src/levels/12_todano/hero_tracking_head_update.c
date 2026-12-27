#include "common.h"
#include "units.h"
#include "pvars/todano_hero_tracking.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/math.h"

extern float g_tracking_head_value __attribute__((sda));
extern float g_tracking_head_max_yaw __attribute__((sda));
extern float math_approach_target_with_direction_mode(void *, float, void *, float, float, float, int);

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
        HeroMotion *target;

        yaw = FastAddRotations(fast_subtract_rotations(fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]), moby->rot[2]), DEG(90));
        target = &g_hero.motion;
        pitch = fast_arc_tan(vec_distance_xy((float *)target, moby->position), moby->position[2] - g_hero.motion.pos[2]);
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
        moby_spawn_child_l00(moby, 0x1132, moby->update_dist);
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
    if (math_fabs(fast_subtract_rotations(yaw, vars->yaw)) > g_tracking_head_max_yaw * DEG(1)) {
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
    math_approach_target_with_direction_mode(&vars->yaw, yaw, &vars->yaw_velocity, DEG_PER_SEC(6), DEG_PER_SEC(6), PER_SEC(DEG(360)), 0);
    damping = 0.3f;
    math_approach_target_with_direction_mode(&vars->pitch, pitch, &vars->pitch_velocity, DEG_PER_SEC(6), DEG_PER_SEC(6), PER_SEC(DEG(360)), 0);
    half_pitch = vars->pitch * 0.5f;
    half_yaw = vars->yaw * 0.5f;
    vars->unk_068 = half_yaw;
    vars->unk_060 = half_pitch;
    vars->head_turn.goal[0] = half_pitch;
    vars->head_turn.goal[2] = half_yaw;
    joint_turn_update(moby, vars, 0, acceleration, damping);
    joint_turn_update(moby, &vars->head_turn, 1, acceleration, damping);
    refresh_moby_spatial_bounds(moby);
    moby->bsphere[3] = g_tracking_head_value;
}
