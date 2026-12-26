#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateTodanoLiftVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ s32 cuboid_index;
    /* 0x64 */ u8 pad_64[0x4];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 pad_6C[0x4];
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ s32 sound;
} UpdateTodanoLiftVars;

extern u8 *g_path_waypoint_table MACRO_ADDR;
extern int g_pad_held_flags NOT_SDA;
typedef struct { u8 pad[0x74]; u8 active; u8 pad75[0x13]; u8 *owner; } LiftSound;
extern SoundVoices g_sound_state;
extern void moby_set_state(u8 *object, int animation, int frame);
extern int flag_is_third_pending_set(u8 *object);
extern float math_fabs(float x);
extern int TryClaimNotice(int channel, int message, int mode);
extern float vec_distance_xy(void *a, void *b);
extern int IsPointInCuboid(void *point, int index);
extern float math_step_value_toward_target(float *value, float *velocity, float target, float minimum, float acceleration, float maximum);
extern void snd_stop_voice(int index);
extern int PlayMobySound(int index, int kind, char *object);
extern void FastVecSub(void *out, void *a, void *b);
extern void mat_combine_and_store(void *matrix, void *offset, void *a, void *b);
extern float math_fabs(float x);
extern float math_step_value_toward_target(float *value, float *velocity, float target, float minimum, float acceleration, float maximum);
extern void snd_stop_voice(int index);
extern int PlayMobySound(int index, int kind, char *object);
extern void FastVecSub(void *out, void *a, void *b);
extern void mat_combine_and_store(void *matrix, void *offset, void *a, void *b);
extern u8 g_lift_sound_table[];
extern u8 g_lift_sound_table_alt[];

/* Moves a lift between two heights and plays a sound while it moves. It carries the hero standing on it (PAL: 50 Hz timings). */
void UpdateTodanoLift_pal(Moby *object)
{
    VecQuad old_position;
    VecQuad displacement;
    UpdateTodanoLiftVars *vars = object->pvars;

    float target;
    float rate;
    float reference;
    int index;
    qcopy(&old_position, object->position);
    switch (object->state) {
    case 0:
        qcopy(vars->unk_70, object->position);
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (!flag_is_third_pending_set(object)) break;
        if (vars->unk_68)
            target = *(float *)(g_path_waypoint_table + vars->cuboid_index * 128 + 0x38);
        else
            target = vars->unk_70[2];
        if (math_fabs(target - object->position[2]) < 2.0f) {
            reference = *(float *)(g_path_waypoint_table + vars->cuboid_index * 128 + 0x38);
            if (g_hero.ground_moby == object && g_hero.grounded_frames) {
                TryClaimNotice(8, 0x12EC, 1);
                if (g_pad_held_flags & 0x10)
                    vars->unk_68 = (vars->unk_68 + 1) & 1;
            } else if (vars->unk_68) {
                if (math_fabs(g_hero.motion.pos[2] - vars->unk_70[2]) < 4.0f &&
                    vec_distance_xy((&g_hero.motion), object->position) < 24.0f)
                    vars->unk_68 = 0;
            } else {
                if (math_fabs(g_hero.motion.pos[2] - reference) < 4.0f &&
                    vec_distance_xy((&g_hero.motion), object->position) < 24.0f)
                    vars->unk_68 = 1;
            }
        }
        rate = 0.0056000003f;
        if (vars->unk_68) {
            if (g_hero.motion.pos[2] < object->position[2] - 1.0f &&
                IsPointInCuboid((&g_hero.motion), vars->cuboid_index)) {
                target += 3.0f;
                rate = 0.0112000005f;
            } else {
                target += 0.5f;
            }
        }
        math_step_value_toward_target(&object->position[2], (float *)((u8 *)vars + 0x6C), target, 0.0028000001f, rate, 0.6f);
        if (math_fabs(target - object->position[2]) < 0.8f) {
            index = vars->sound;
            if (index != -1) {
                LiftSound *sound = (LiftSound *)(index * 112 + (s32)g_lift_sound_table);
                if (sound->owner == object && sound->active)
                    snd_stop_voice(index);
            }
            vars->sound = -1;
        } else {
            LiftSound *sound = (LiftSound *)(vars->sound * 112 + (s32)g_lift_sound_table_alt);
            if (sound->owner != object || sound->active == 0)
                vars->sound = PlayMobySound(0, 4, (char *)object);
        }
    }
    FastVecSub(&displacement, object->position, &old_position);
    mat_combine_and_store((u8 *)vars + 0x20, &displacement, object->rot, object->rot);
}
