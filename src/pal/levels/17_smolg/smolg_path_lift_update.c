#include "common.h"
#include "globals/cam_override_slots.h"
#include "structs/path.h"
#include "structs/pad.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/math.h"

#include "structs/voice.h"
#include "structs/vector.h"
typedef struct {
    int count;                   
    u8 pad04[0x10 - 0x04];
    Vec4 points[1];               
} LiftPath;
typedef struct {
    u8 pad00[0x50];
    u8 motion[0x40];             
    u8 pad90[0x98 - 0x90];
    float vertical_speed;         
    u8 pad9C[0xA4 - 0x9C];
    int path;                    
    u8 padA8[0xAC - 0xA8];
    s16 at_last;                  
    u8 padAE[0xB4 - 0xAE];
    int sound;                   
    u8 padB8[0xC8 - 0xB8];
    int point;                   
    int needs_trigger;            
    int f0D0;                    
    int has_record;               
    float *record;               
    u8 padDC[0xE0 - 0xDC];
    Vec4 velocity;                
} LiftVars;
extern LevelPath *g_paths_l17[];
extern float g_lift_speed __attribute__((sda));
extern float g_lift_record_value_a __attribute__((sda));
extern float g_lift_record_value_b __attribute__((sda));
extern float g_lift_record_value_c __attribute__((sda));
extern int hero_is_on_moby(void *);
extern void platform_attach_path_to_lift(void *);
extern float *cam_alloc_override_slot_pal(int);

/* Moves a lift between the first and the last point of its path: triangle
   starts it while the hero stands on it, it eases to the other end with its
   travel sound, and while idle it jumps to the hero's end when the hero is more
   than 10 units above or below it. Riders follow its movement. */
void smolg_path_lift_update_pal(Moby *moby)
{
    VecQuad old;
    VecQuad delta;
    LiftVars *vars = moby->pvars;
    LevelPath *path;
    int sound;
    int point;
    Vec4 *velocity;

    qcopy(&old, moby->position);
    path = g_paths_l17[vars->path];
    switch (moby->state) {
    case 0:
        /* Waiting at one end. */
        vars->sound = -1;
        if (g_hero.ground_moby == moby && g_hero.grounded_frames) {
            if (vars->needs_trigger && !flag_is_third_pending_set(moby))
                break;
            TryClaimNotice(8, 0x12EC, 1);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                if (!vars->at_last) {
                    moby_set_state(moby, 4, -1);
                    velocity = &vars->velocity;
                    vars->point = 1;
                    FastVecSub(velocity, &path->points[1], path->points);
                    vec_scale_to_length(velocity, velocity, g_lift_speed * 0.020000001f);
                } else {
                    moby_set_state(moby, 5, -1);
                    velocity = &vars->velocity;
                    point = path->count - 2;
                    vars->point = point;
                    FastVecSub(velocity, &path->points[point], (Vec4 *)&path->points[point + 1]);
                    vec_scale_to_length(velocity, velocity, g_lift_speed * 0.020000001f);
                }
                break;
            }
        }
        if (moby->position[2] + 10.0f < g_hero.moby->position[2] && vars->at_last) {
            qcopy(moby->position, path->points);
            vars->at_last = 0;
        } else if (g_hero.moby->position[2] < moby->position[2] - 10.0f && !vars->at_last) {
            qcopy(moby->position, (Vec4 *)&path->points[path->count - 1]);
            vars->at_last = 1;
            moby->position[2] += 0.2f;
        }
        break;

    case 4:
        /* Leaving the first point. */
        if (flag_set_first_pending(moby))
            hero_start_target_state(moby->position, 0, moby->rot[2]);
        if (hero_get_target_state_kind() == 1)
            break;
        moby_set_state(moby, 1, -1);
        break;

    case 5:
        /* Leaving the last point. */
        if (flag_set_first_pending(moby))
            hero_start_target_state(moby->position, 0, moby->rot[2]);
        if (hero_get_target_state_kind() == 1)
            break;
        moby_set_state(moby, 3, -1);
        break;

    case 1:
        /* Travelling to the last point. */
        if (flag_set_first_pending(moby))
            vars->vertical_speed = 0.0f;
        {
            VoicePoolRow *voice = VOICE_ROW(vars->sound);

            if (voice->voice.moby != moby || !voice->voice.state)
                vars->sound = PlayMobySound(0, 4, moby);
        }
        if (hero_is_on_moby(moby)) {
            g_hero.jump_lock_timer = 4;
            g_hero.carried_timer = 4;
            platform_attach_path_to_lift(moby);
            if (!vars->has_record) {
                CamOverrideSlots *record = cam_alloc_override_slot_pal(5);
                float value;

                vars->record = record;
                if (record) {
                    vars->has_record = 1;
                    record->unk_000 = g_lift_record_value_a;
                    value = g_lift_record_value_b;
                    vars->record[1] = value;
                    vars->record[3] = g_lift_record_value_c;
                }
            }
        }
        math_step_value_toward_target(&moby->position[2], &vars->vertical_speed,
                      path->points[path->count - 1].z, 0.0028000001f, 0.0056000003f, 0.6f);
        if (math_fabs(moby->position[2] - path->points[path->count - 1].z) < 0.2f) {
            moby_set_state(moby, 0, -1);
            sound = vars->sound;
            if (sound != -1) {
                VoicePoolRow *voice = VOICE_ROW(sound);

                if (voice->voice.moby == moby && voice->voice.state)
                    snd_stop_voice(sound);
            }
            vars->sound = -1;
            if (vars->has_record) {
                cam_end_override(vars->record);
                vars->has_record = 0;
            }
            vars->at_last = !vars->at_last;
        }
        break;

    case 2:
        /* Stopped: when the count runs out, head back to the first point. */
        sound = vars->sound;
        if (sound != -1) {
            VoicePoolRow *voice = VOICE_ROW(sound);

            if (voice->voice.moby == moby && voice->voice.state)
                snd_stop_voice(sound);
        }
        vars->sound = -1;
        if (FastDecTimer(&vars->at_last)) {
            moby_set_state(moby, 5, -1);
            velocity = &vars->velocity;
            point = vars->point - 1;
            vars->point = point;
            FastVecSub(velocity, &path->points[point], (Vec4 *)&path->points[point + 1]);
            vec_scale_to_length(velocity, velocity, g_lift_speed * 0.020000001f);
        }
        break;

    case 3:
        /* Travelling to the first point. */
        if (flag_set_first_pending(moby))
            vars->vertical_speed = 0.0f;
        {
            VoicePoolRow *voice = VOICE_ROW(vars->sound);

            if (voice->voice.moby != moby || !voice->voice.state)
                vars->sound = PlayMobySound(0, 4, moby);
        }
        if (hero_is_on_moby(moby)) {
            g_hero.jump_lock_timer = 4;
            g_hero.carried_timer = 4;
            platform_attach_path_to_lift(moby);
            if (!vars->has_record) {
                CamOverrideSlots *record = cam_alloc_override_slot_pal(5);
                float value;

                vars->record = (float *)record;
                if (record) {
                    vars->has_record = 1;
                    record->unk_000 = g_lift_record_value_a;
                    value = g_lift_record_value_b;
                    vars->record[1] = value;
                    vars->record[3] = g_lift_record_value_c;
                }
            }
        }
        math_step_value_toward_target(&moby->position[2], &vars->vertical_speed,
                      path->points[0].z, 0.0028000001f, 0.0056000003f, 0.6f);
        if (math_fabs(moby->position[2] - path->points[0].z) < 0.2f) {
            vars->at_last = 0;
            moby_set_state(moby, 0, -1);
            if (vars->has_record) {
                cam_end_override(vars->record);
                vars->has_record = 0;
            }
            sound = vars->sound;
            if (sound != -1) {
                VoicePoolRow *voice = VOICE_ROW(sound);

                if (voice->voice.moby == moby && voice->voice.state)
                    snd_stop_voice(sound);
            }
            vars->sound = -1;
        }
        break;
    }

    if (!hero_is_on_moby(moby) && vars->has_record) {
        cam_end_override(vars->record);
        vars->has_record = 0;
    }
    FastVecSub(&delta, moby->position, &old);
    moby_ride_from_poses(vars->motion, &delta, moby->rot, moby->rot);
}
