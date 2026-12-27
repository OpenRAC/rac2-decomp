#include "common.h"
#include "structs/three_part_turret.h"
#include "units.h"
#include "game/audio.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/three_part_turret.h"
#include "structs/voice.h"
#include "structs/moby.h"

#define VOICE_SIZE 112

extern int g_turret_random_range SDATA(D_001AFAFC);
extern void part_spawn_spark_pairs_pal(void *, int);
extern void gfx_update_color_fade_pal(void *, void *);

/* Turns the three attached parts toward the target and throws sparks from them while active. It keeps a looping sound going, and stops it when the object is not active (PAL: 50 Hz timings). */
void three_part_turret_update_parts_pal(Moby *object)
{
    float vector[4];
    ThreePartTurretVars *vars = object->pvars;
    if (object->behavior != TURRET_BEHAVIOR_WAIT &&
        object->state != TURRET_HOVERS &&
        object->behavior != TURRET_BEHAVIOR_HURT &&
        vars->open == 0) {
        vars->angle = FastAddRotations(vars->angle, DEG(18));
        if (0.00001f <= math_fabs(vars->angle)) {
            Moby *target;
            target = vars->target_270;
            math_build_axis_angle_quat(vector, target->rot_rows[2], vars->angle);
            { char *row = vars->target_270->rot_rows;
                vec_rotate_by_quaternion(row, row, vector); }
            { char *row = vars->target_270->rot_rows[1];
                vec_rotate_by_quaternion(row, row, vector); }
            target = vars->target_274;
            math_build_axis_angle_quat(vector, target->rot_rows[2], vars->angle);
            { char *row = vars->target_274->rot_rows;
                vec_rotate_by_quaternion(row, row, vector); }
            { char *row = vars->target_274->rot_rows[1];
                vec_rotate_by_quaternion(row, row, vector); }
            target = vars->target_278;
            math_build_axis_angle_quat(vector, target->rot_rows[2], vars->angle);
            { char *row = vars->target_278->rot_rows;
                vec_rotate_by_quaternion(row, row, vector); }
            { char *row = vars->target_278->rot_rows[1];
                vec_rotate_by_quaternion(row, row, vector); }
        }
        /* KEPT: qcopy_nc. The call after each copy is the only reader of it. */
        if (math_random_int_below(g_turret_random_range) == 1) {
            qcopy_nc(vector, vars->target_270->position);
            part_spawn_spark_pairs_pal(vector, 1);
        }
        if (math_random_int_below(g_turret_random_range) == 1) {
            qcopy_nc(vector, vars->target_274->position);
            part_spawn_spark_pairs_pal(vector, 1);
        }
        if (math_random_int_below(g_turret_random_range) == 1) {
            qcopy_nc(vector, vars->target_278->position);
            part_spawn_spark_pairs_pal(vector, 1);
        }
        if (!snd_is_voice_playing_for_owner(vars->target_278, vars->sound))
            vars->sound = PlayMobySound(0, 4, vars->target_278);
    } else {
        int handle = vars->sound;
        if (handle != -1) {
            VoicePoolRow *sound = VOICE_ROW(handle);
            if ((char *)sound->voice.moby == (void *)vars->target_278 &&
                sound->voice.state != VOICE_FREE)
                snd_stop_voice(handle);
        }
        vars->sound = -1;
    }
    gfx_update_color_fade_pal(object, (char *)vars + 0x50);
    FastDecTimer((char *)vars + 0x240);
    FastDecTimer((char *)vars + 0x242);
    if (object->state_time < 0xFFFF)
        object->state_time += 1;
}
