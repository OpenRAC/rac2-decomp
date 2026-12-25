#include "structs/three_part_turret.h"
#include "vector_math.h"

/* The part of a voice of g_sound_state that this file reads. */
typedef struct {
    u8 unk_00[0x74];
    /* 0x74 */ u8 status; /* 0: it is free */
    u8 unk_75[0x13];
    /* 0x88 */ Moby *owner;
} VoiceView;

#define VOICE_SIZE 112

extern void math_build_axis_angle_quat(void *out, void *axis, float angle);
extern void vec_rotate_by_quaternion(void *out, void *vector, void *quat);
extern int g_turret_random_range SDATA(D_001AFAFC);
extern void part_spawn_spark_pairs(void *position, int count);
extern int snd_is_voice_playing_for_owner(void *owner, int voice);
extern int PlayMobySound(int sound, int unk_flags, void *moby);
extern void snd_stop_voice(int voice);
extern void gfx_update_color_fade(void *moby, void *fade);
extern int FastDecTimer(void *timer);
extern char g_sound_state[];

/* Spins the three rotors of the enemy and throws sparks off them, with a sound that goes on, while it is awake. When it
   is not, the sound stops. */
void three_part_turret_update_parts(Moby *moby)
{
    float vector[4]; /* a quaternion, then the place of a rotor */
    TurretVars *vars = moby->pvars;

    /* 0x95 of the moby is the behavior. */
    if ((moby->behavior != TURRET_BEHAVIOR_WAIT) && (moby->state != TURRET_HOVERS)
        && (moby->behavior != TURRET_BEHAVIOR_HURT) && (vars->rotors_stand_still == 0)) {
        vars->rotor_angle = FastAddRotations(vars->rotor_angle, 0.3141593039035797f /* 18 degrees */);
        if (0.00001f <= math_fabs(vars->rotor_angle)) {
            Moby *rotor;

            rotor = vars->rotors[0];
            math_build_axis_angle_quat(vector, rotor->rot_rows[2], vars->rotor_angle);
            {
                f32 *row = vars->rotors[0]->rot_rows[0];
                vec_rotate_by_quaternion(row, row, vector);
            }
            {
                f32 *row = vars->rotors[0]->rot_rows[1];
                vec_rotate_by_quaternion(row, row, vector);
            }
            rotor = vars->rotors[1];
            math_build_axis_angle_quat(vector, rotor->rot_rows[2], vars->rotor_angle);
            {
                f32 *row = vars->rotors[1]->rot_rows[0];
                vec_rotate_by_quaternion(row, row, vector);
            }
            {
                f32 *row = vars->rotors[1]->rot_rows[1];
                vec_rotate_by_quaternion(row, row, vector);
            }
            rotor = vars->rotors[2];
            math_build_axis_angle_quat(vector, rotor->rot_rows[2], vars->rotor_angle);
            {
                f32 *row = vars->rotors[2]->rot_rows[0];
                vec_rotate_by_quaternion(row, row, vector);
            }
            {
                f32 *row = vars->rotors[2]->rot_rows[1];
                vec_rotate_by_quaternion(row, row, vector);
            }
        }
        /* KEPT: qcopy_nc. The call after each copy is the only reader of it. */
        if (math_random_int_below(g_turret_random_range) == 1) {
            qcopy_nc(vector, vars->rotors[0]->position);
            part_spawn_spark_pairs(vector, 1);
        }
        if (math_random_int_below(g_turret_random_range) == 1) {
            qcopy_nc(vector, vars->rotors[1]->position);
            part_spawn_spark_pairs(vector, 1);
        }
        if (math_random_int_below(g_turret_random_range) == 1) {
            qcopy_nc(vector, vars->rotors[2]->position);
            part_spawn_spark_pairs(vector, 1);
        }
        if (!snd_is_voice_playing_for_owner(vars->rotors[2], vars->voice)) {
            vars->voice = PlayMobySound(0, 4, vars->rotors[2]);
        }
    } else {
        int voice = vars->voice;

        if (voice != -1) {
            VoiceView *playing = (VoiceView *)(g_sound_state + voice * VOICE_SIZE);

            /* The voice may play for another moby by now. */
            if ((playing->owner == vars->rotors[2]) && (playing->status != 0)) {
                snd_stop_voice(voice);
            }
        }
        vars->voice = -1;
    }
    gfx_update_color_fade(moby, vars->color_fade);
    FastDecTimer(&vars->timer);
    FastDecTimer(&vars->timer_2);
    /* 0x96: how long it has been in its state; it stops at the largest value. */
    if (moby->state_time < 0xFFFF) {
        moby->state_time += 1;
    }
}
