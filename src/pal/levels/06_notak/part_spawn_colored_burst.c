#include "include_asm.h"

#include "common.h"
#include "pvars/patrol_shooter.h"
#include "structs/moby.h"

extern void FastVecSub(char *, char *, char *);
extern void FastVecAdd(char *, char *, char *);
extern int FloatToInt(float);
extern void vec_scale_to_length(char *, char *, float);
extern int math_random_int_below(int);
extern char g_hero_l06_position[];
extern int math_random_int_below(int);
extern float math_random_signed_float_range(float, float);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);
extern int FloatToInt(float);
extern float math_random_float_range(float, float);

/* Throws a burst of colored particles away from the hero's side of the given position (PAL: 50 Hz timings). */
void part_spawn_colored_burst_pal(float *pos, int count) {
    float velocity[4], origin[4], direction[4], axis[4], offset[4];
    float size, angle;
    int i;
    int sign;
    char *particle;
    FastVecSub((char *)direction, (char *)g_hero_l06_position, (char *)pos);
    vec_scale_to_length((char *)offset, (char *)direction, 0.3f);
    direction[2] = 0;
    axis[0] = 0;
    axis[1] = 0;
    axis[2] = 1.0f;
    axis[3] = 1.0f;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(0.5f, 2.0f);
        sign = math_random_int_below(2);
        if (!sign) sign--;
        angle = math_random_float_range(-1.0471977f, 1.0471977f);
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        vec_scale_to_length((char *)velocity, (char *)velocity, math_random_float_range(0.05f, 3.0f) * 0.020000001f);
        velocity[2] = math_random_float_range(1.0f, 5.0f) * 0.020000001f;
        FastVecAdd((char *)origin, (char *)pos, (char *)offset);
        pos[0] += math_random_signed_float_range(0, 0.15f);
        pos[1] += math_random_signed_float_range(0, 0.15f);
        pos[2] += math_random_signed_float_range(0, 0.15f);
        particle = part_spawn_ground_effect(origin, 17, size * 0.1f, size, 0x7F801010, 0, sign, velocity, 0, 0.0028800003f);
        if (particle) particle[9] = FloatToInt(4.0f) + 0x70;
        particle = part_spawn_ground_effect(origin, 17, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, 0.0028800003f);
        if (particle) particle[9] = FloatToInt(4.0f) + 0x70;
    }
}

extern void moby_set_state(char *, int, int);
extern int fast_dec_word_timer(char *);
extern void anim_start_blended_pal(char *, int, int, int);

/* Picks the actor's next walking or idle animation after it reaches a goal or finishes a turn (PAL: 50 Hz timings). */
void actor_choose_idle_anim_pal(Moby *moby)
{
    PatrolShooterVars *state = moby->pvars;

    if (state->unk_5A0 == 1) {
        if (state->unk_23C == -1) {
            if (fast_dec_word_timer((char *)state + 0x25C)) {
                moby_set_state(moby, 7, 2);
                if (moby->next_seq != 0x13) {
                    anim_start_blended_pal(moby, 0x13, 0, 17);
                }
                state->info.look_range = FloatToInt(20.0f);
                state->info.look_height = FloatToInt(24.0f);
            }
        } else {
            moby_set_state(moby, 8, 2);
            if (moby->next_seq != 0x12) {
                anim_start_blended_pal(moby, 0x12, 0, 17);
            }
            state->info.look_range = FloatToInt(20.0f);
            state->info.look_height = FloatToInt(24.0f);
        }
    } else if (state->unk_492 != 0 && fast_dec_word_timer((char *)state + 0x25C)) {
        state->unk_492 = 0;
        moby_set_state(moby, 7, 2);
        if (!math_random_int_below(2)) {
            if (moby->next_seq != 0x11) {
                anim_start_blended_pal(moby, 0x11, 0, 17);
            }
            state->info.look_range = FloatToInt(20.0f);
            state->info.look_height = FloatToInt(24.0f);
        } else {
            if (moby->next_seq != 0x13) {
                anim_start_blended_pal(moby, 0x13, 0, 17);
            }
            state->info.look_range = FloatToInt(20.0f);
            state->info.look_height = FloatToInt(24.0f);
        }
    } else if (state->unk_492 == 0 && fast_dec_word_timer((char *)state + 0x25C)) {
        moby_set_state(moby, 9, 2);
        if (moby->next_seq != 0x12) {
            anim_start_blended_pal(moby, 0x12, 0, 17);
        }
        state->info.look_range = FloatToInt(20.0f);
        state->info.look_height = FloatToInt(24.0f);
    }
}

