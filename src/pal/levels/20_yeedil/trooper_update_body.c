#include "include_asm.h"

#include "common.h"
#include "pvars/yeedil_trooper.h"
#include "structs/moby.h"
extern int g_frame_l20_counter __attribute__((sda));
extern int trooper_spawn_parts_pal(char *, int);
extern void SpawnHealthThresholdEffects_pal(char *);
extern void trooper_count_closer_mates(char *);
extern float fast_subtract_rotations(float, float);
extern float math_approach_target_with_direction_mode(char *, char *, float, float, float, float, int);
extern f32 func_00303270(f32, f32);
extern f32 math_random_float_range(f32, f32);
extern f32 FastAddRotations(f32, f32);
extern f32 FastCos(f32);
extern f32 FastSin(f32);
extern f32 FastVecLength(void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 path_check_entry_for_moby(char *, s32);
extern f32 vec_distance_xy(void *, void *);

/* Updates the trooper every frame: its body parts, its aim at the player, and its age counter. */
void trooper_update_body_pal(char *moby_arg) {
    Moby *moby = moby_arg;
    YeedilTrooperVars *state;
    f32 turn_step;
    f32 turn_error;
    u32 unused;
    u16 age;

    state = moby->pvars;
    trooper_spawn_parts_pal(moby, 0);
    SpawnHealthThresholdEffects_pal(moby);
    if ((g_frame_l20_counter & 7) == (((s32)moby >> 8) & 7)) {
        trooper_count_closer_mates(moby);
    }
    turn_step = 0.013962637f;
    turn_error = fast_subtract_rotations(state->gun_yaw, moby->rot[2]);
    {
        f32 turn_step_b = turn_step;
        math_approach_target_with_direction_mode(&state->gun_turn, &state->gun_turn_velocity, turn_error, turn_step, turn_step_b, 0.69813186f, 0);
    }
    state->gun_yaw = moby->rot[2];
    age = moby->state_time;
    if ((u32)age <= 0xFFFEu) {
        moby->state_time = age + 1;
    }
}


