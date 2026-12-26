#include "names.h"
/* func_PAL_L06_003E8240, the PAL copy of func_L06_003E4BE0: the same C, where 1.0f / 60.0f becomes
   0.020000001f; 0.00027777778450399637f becomes 0.00040000002f; 0.000004848137291264255f becomes
   6.981318e - 06f; 0.20943954586982727f becomes 0.25132746f; 0.0002908882452175021f becomes
   0.0003490659f. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyMoveAlongPathVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 done;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 pad_6C[0x7C];
    /* 0xE8 */ f32 unk_E8;
    /* 0xEC */ f32 unk_EC;
    /* 0xF0 */ u8 pad_F0[0x18];
    /* 0x108 */ f32 unk_108;
} MobyMoveAlongPathVars;

typedef int L06Qword __attribute__((mode(TI)));
typedef union { L06Qword bits; float f[4]; } L06Vector;
extern char *g_path_list[];
extern u8 g_sound_flag_bytes[];
extern char g_sound_state[];
extern float g_path_wait_seconds __attribute__((sda));
extern float g_path_speed_scale __attribute__((sda));
extern float g_path_pitch_rate __attribute__((sda));
extern float g_path_yaw_rate __attribute__((sda));
extern float g_path_turn_rate __attribute__((sda));
extern float g_path_roll_rate __attribute__((sda));
extern float g_path_speed_factor __attribute__((sda));
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern float FastVecLength(void *);
extern float vec_length_xy(void *);
extern float fast_vec_dist(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float fast_arc_tan(float, float);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern float math_approach_target_with_direction_mode(void *, void *, int, float, float, float, float);
extern int snd_is_voice_playing_for_owner(void *, int);
extern int snd_play_from_class_bank(int, int, void *, int);
extern void snd_stop_voice(int);

/* Moves a moby along a numbered path one point at a time, turning and tilting it, and plays a hum while it moves. Returns 1 when it reaches the end. */
int moby_move_along_path_pal(Moby *moby, int path, int *sound)
{
    L06Vector target, delta;
    float height;
    char **route = &g_path_list[path];
    MobyMoveAlongPathVars *vars = moby->pvars;
    int done = 0;
    float limit, angle;
    int handle;
    u8 *slot;
    float *yaw;
    int point = vars->done;
    char *node = *route;
    height = 0;
    qcopy(&target, node + point * 16 + 0x10);
    vars->unk_108 = target.f[2];
    vars->unk_EC = 0;
    vars->unk_E8 = 0;
    FastVecSub(&delta, &target, moby->position);
    if (FastVecLength(&delta) < g_path_wait_seconds * (0.020000001f) * 2.0f) {
        ++vars->done;
        done = vars->done == *(int *)*route;
    }
    limit = fast_vec_dist(moby->position, *route + *(int *)*route * 16);
    math_step_value_toward_target(&height, &vars->unk_60, limit,
        g_path_speed_scale * 0.00040000002f,
        g_path_speed_scale * 0.00040000002f,
        g_path_wait_seconds * (0.020000001f));
    vec_scale_to_length(&delta, &delta, vars->unk_60);
    FastVecAdd(moby->position, &delta, moby->position);
    angle = -fast_arc_tan(vec_length_xy(&delta), delta.f[2]);
    if (angle > 0.2617994248867035f) angle = 0.2617994248867035f;
    else if (angle < -0.2617994248867035f) angle = -0.2617994248867035f;
    yaw = &moby->rot[2];
    math_approach_target_with_direction_mode(&moby->rot[1], (char *)vars + 0x6C, 0, angle,
        g_path_turn_rate * 6.981318e-06f,
        g_path_turn_rate * 6.981318e-06f, 0.25132746f);
    angle = fast_arc_tan(target.f[0] - moby->position[0], target.f[1] - moby->position[1]);
    math_approach_target_with_direction_mode(yaw, &vars->unk_68, 0, angle,
        g_path_pitch_rate * 6.981318e-06f,
        g_path_pitch_rate * 6.981318e-06f,
        g_path_yaw_rate * 0.0003490659f);
    math_approach_target_with_direction_mode(moby->rot, (char *)vars + 0x70, 0,
        vars->unk_68 * vars->unk_60 * g_path_speed_factor,
        g_path_roll_rate * 6.981318e-06f,
        g_path_roll_rate * 6.981318e-06f, 0.25132746f);
    if (!done) {
        if (!snd_is_voice_playing_for_owner(moby, *sound) && g_sound_flag_bytes[0] != 0xFF)
            *sound = snd_play_from_class_bank(0, 4, moby, 0x330);
    } else {
        handle = *sound;
        if (handle != -1) {
            slot = (u8 *)g_sound_state + handle * 0x70;
            if (*(char **)(slot + 0x88) == moby && slot[0x74]) snd_stop_voice(handle);
        }
        *sound = -1;
    }
    return done;
}
