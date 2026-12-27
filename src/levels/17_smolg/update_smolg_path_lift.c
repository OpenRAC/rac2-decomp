#include "common.h"
#include "globals/cam_override_slots.h"
#include "structs/path.h"
#include "units.h"
#include "structs/pad.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/math.h"


/* A lift path of g_paths_l17. */
typedef struct {
    int count;                  /* 0x00 */
    u8 pad04[0x10 - 0x04];
    Vec4 points[1];              /* 0x10: count points */
} LiftPath;

/* The instance data of the lift. */
typedef struct {
    u8 pad00[0x50];
    u8 motion[0x40];            /* 0x50: this frame's movement, for what rides on it */
    u8 pad90[0x98 - 0x90];
    float verticalSpeed;        /* 0x98 */
    u8 pad9C[0xA4 - 0x9C];
    int path;                   /* 0xA4: index in g_paths_l17 */
    u8 padA8[0xAC - 0xA8];
    s16 atLast;                 /* 0xAC: nonzero at the last point; state 2 counts it down */
    u8 padAE[0xB4 - 0xAE];
    int sound;                  /* 0xB4 */
    u8 padB8[0xC8 - 0xB8];
    int point;                  /* 0xC8: the point it travels towards */
    int needsTrigger;           /* 0xCC: wait for trigger flag 4 before taking the hero */
    int f0D0;                   /* 0xD0: path index of platform_attach_path_to_lift */
    int hasRecord;              /* 0xD4 */
    float *record;              /* 0xD8: from cam_alloc_override_slot(5) while the hero rides */
    u8 padDC[0xE0 - 0xDC];
    Vec4 velocity;               /* 0xE0: movement per frame along the current segment */
} LiftVars;


extern LevelPath *g_paths_l17[];
extern float g_lift_speed __attribute__((sda));
extern float g_lift_record_value_a __attribute__((sda));
extern float g_lift_record_value_b __attribute__((sda));
extern float g_lift_record_value_c __attribute__((sda));

extern int hero_is_on_moby(void *);
extern void platform_attach_path_to_lift(void *);

/* Moves a lift between the first and the last point of its path: triangle
   starts it while the hero stands on it, it eases to the other end with its
   travel sound, and while idle it jumps to the hero's end when the hero is more
   than 10 units above or below it. Riders follow its movement. */
void UpdateSmolgPathLift(Moby *moby)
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
            if (vars->needsTrigger && !flag_is_third_pending_set(moby))
                break;
            TryClaimNotice(8, 0x279A, 1);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                if (!vars->atLast) {
                    moby_set_state(moby, 4, -1);
                    velocity = &vars->velocity;
                    vars->point = 1;
                    FastVecSub(velocity, &path->points[1], path->points);
                    vec_scale_to_length(velocity, velocity, g_lift_speed * PER_SEC(1));
                } else {
                    moby_set_state(moby, 5, -1);
                    velocity = &vars->velocity;
                    point = path->count - 2;
                    vars->point = point;
                    FastVecSub(velocity, &path->points[point], (Vec4 *)&path->points[point + 1]);
                    vec_scale_to_length(velocity, velocity, g_lift_speed * PER_SEC(1));
                }
                break;
            }
        }
        if (moby->position[2] + 10.0f < g_hero.moby->position[2] && vars->atLast) {
            qcopy(moby->position, path->points);
            vars->atLast = 0;
        } else if (g_hero.moby->position[2] < moby->position[2] - 10.0f && !vars->atLast) {
            qcopy(moby->position, (Vec4 *)&path->points[path->count - 1]);
            vars->atLast = 1;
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
            vars->verticalSpeed = 0.0f;
        {
            VoicePoolRow *voice = VOICE_ROW(vars->sound);

            if (voice->voice.moby != moby || !voice->voice.state)
                vars->sound = PlayMobySound(0, 4, moby);
        }
        if (hero_is_on_moby(moby)) {
            g_hero.jump_lock_timer = 4;
            g_hero.carried_timer = 4;
            platform_attach_path_to_lift(moby);
            if (!vars->hasRecord) {
                CamOverrideSlots *record = cam_alloc_override_slot(5);
                float value;

                vars->record = record;
                if (record) {
                    vars->hasRecord = 1;
                    record->unk_000 = g_lift_record_value_a;
                    value = g_lift_record_value_b;
                    vars->record[1] = value;
                    vars->record[3] = g_lift_record_value_c;
                }
            }
        }
        math_step_value_toward_target(&moby->position[2], &vars->verticalSpeed,
                      path->points[path->count - 1].z, PER_SEC_SQ(7), PER_SEC_SQ(14), 0.5f);
        if (math_fabs(moby->position[2] - path->points[path->count - 1].z) < 0.2f) {
            moby_set_state(moby, 0, -1);
            sound = vars->sound;
            if (sound != -1) {
                VoicePoolRow *voice = VOICE_ROW(sound);

                if (voice->voice.moby == moby && voice->voice.state)
                    snd_stop_voice(sound);
            }
            vars->sound = -1;
            if (vars->hasRecord) {
                cam_end_override(vars->record);
                vars->hasRecord = 0;
            }
            vars->atLast = !vars->atLast;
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
        if (FastDecTimer(&vars->atLast)) {
            moby_set_state(moby, 5, -1);
            velocity = &vars->velocity;
            point = vars->point - 1;
            vars->point = point;
            FastVecSub(velocity, &path->points[point], (Vec4 *)&path->points[point + 1]);
            vec_scale_to_length(velocity, velocity, g_lift_speed * PER_SEC(1));
        }
        break;

    case 3:
        /* Travelling to the first point. */
        if (flag_set_first_pending(moby))
            vars->verticalSpeed = 0.0f;
        {
            VoicePoolRow *voice = VOICE_ROW(vars->sound);

            if (voice->voice.moby != moby || !voice->voice.state)
                vars->sound = PlayMobySound(0, 4, moby);
        }
        if (hero_is_on_moby(moby)) {
            g_hero.jump_lock_timer = 4;
            g_hero.carried_timer = 4;
            platform_attach_path_to_lift(moby);
            if (!vars->hasRecord) {
                CamOverrideSlots *record = cam_alloc_override_slot(5);
                float value;

                vars->record = (float *)record;
                if (record) {
                    vars->hasRecord = 1;
                    record->unk_000 = g_lift_record_value_a;
                    value = g_lift_record_value_b;
                    vars->record[1] = value;
                    vars->record[3] = g_lift_record_value_c;
                }
            }
        }
        math_step_value_toward_target(&moby->position[2], &vars->verticalSpeed,
                      path->points[0].z, PER_SEC_SQ(7), PER_SEC_SQ(14), 0.5f);
        if (math_fabs(moby->position[2] - path->points[0].z) < 0.2f) {
            vars->atLast = 0;
            moby_set_state(moby, 0, -1);
            if (vars->hasRecord) {
                cam_end_override(vars->record);
                vars->hasRecord = 0;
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

    if (!hero_is_on_moby(moby) && vars->hasRecord) {
        cam_end_override(vars->record);
        vars->hasRecord = 0;
    }
    FastVecSub(&delta, moby->position, &old);
    moby_ride_from_poses(vars->motion, &delta, moby->rot, moby->rot);
}
