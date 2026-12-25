#include "structs/moby.h"
#include "vector_math.h"

/* The blast's own data. Its times are in frames, and each rate is 1 / such a time. */
typedef struct {
    /* 0x00 */ f32 angles[6]; /* random */
    /* 0x18 */ f32 ground_height; /* of the mark on the ground; 0: none */
    /* 0x1C */ s16 first_time;
    /* 0x1E */ s16 second_time;
    /* 0x20 */ f32 first_rate;
    /* 0x24 */ f32 second_rate;
    /* 0x28 */ s16 first_rest; /* first_time without its first part */
    /* 0x2A */ s16 second_rest;
    /* 0x2C */ f32 first_rest_rate;
    /* 0x30 */ f32 second_rest_rate;
    /* 0x34 */ s16 near_time; /* only when it is in view and near; else 0 */
    /* 0x36 */ s16 seen_time; /* only when nothing is between it and the camera; else 0 */
    /* 0x38 */ f32 seen_rate;
    /* 0x3C */ f32 near_rate;
    /* 0x40 */ s32 shake_time;
    /* 0x44 */ f32 shake_rate; /* made before the extra time is added */
} BlastEffect;

/* Which way is up at a position (assumed: it also gives the direction of gravity). */
extern void cam_compute_view_direction(void *position, void *out, int mode);
extern void FastVecCross(void *out, void *a, void *b);
extern int CollLine(void *from, void *to, int flags, void *skip, int hit);
extern int math_fast_helper_a(void *sphere, float distance); /* 1: the sphere is in view and near (assumed) */
extern void part_emit_blast_and_shake(void *moby, void *unused);
extern char g_camera_eye_state[];
extern float g_blast_moby_height_limit __attribute__((sda));
extern short g_blast_moby_first_id_a __attribute__((sda));
extern short g_blast_moby_second_id __attribute__((sda));
extern short g_blast_moby_first_id_b __attribute__((sda));
extern short g_blast_moby_first_id_c __attribute__((sda));
extern short g_blast_moby_state_short_a __attribute__((sda));
extern short g_blast_moby_state_short_b __attribute__((sda));
extern int g_blast_moby_state_word __attribute__((sda));
extern int g_blast_moby_extra_word __attribute__((sda));

/* Makes a blast at a place, half a unit along its direction, and sets off its particles. ground_height is where its mark
   on the ground goes, 0 for none; it gets none when it is too far above it. Returns the moby, or 0. */
Moby *part_spawn_blast_effect_moby(int unused, float *position, float *direction, float ground_height)
{
    float up[4], offset[4], sphere[4];
    Moby *moby = CreateMoby(0xD4E /* moby class 3406 */);
    BlastEffect *blast;
    float value;
    unsigned short time, second_time;
    int extra_time;

    if (moby) {
        moby->update_dist = 255;
        moby->draw_dist = 255;
        blast = moby->pvars;
        moby->state = 0;
        qcopy(moby->position, position);
        moby->position[3] = 1.0f;
        cam_compute_view_direction(moby->position, up, 1);
        qcopy(moby->rot_rows[0], direction);
        FastVecCross(moby->rot_rows[1], moby->rot_rows[0], up);
        vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], 1.0f);
        FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows[0]);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        FastVecScale(offset, moby->rot_rows[0], 0.5f);
        FastVecAdd(moby->position, moby->position, offset);
        if (ground_height != 0.0f) {
            if (g_blast_moby_height_limit * 1.5f <= moby->position[2] - ground_height) {
                ground_height = 0.0f;
            }
        }
        blast->ground_height = ground_height;
        blast->angles[0] = math_random_angle();
        blast->angles[1] = math_random_angle();
        blast->angles[2] = math_random_angle();
        blast->angles[3] = math_random_angle();
        blast->angles[4] = math_random_angle();
        /* KEPT: the values and the times go through these variables, for retail's order of the stores. */
        value = math_random_angle();
        time = g_blast_moby_first_id_a;
        second_time = g_blast_moby_second_id;
        blast->first_time = time;
        blast->second_time = second_time;
        blast->angles[5] = value;
        blast->first_rate = 1.0f / IntToFloat(blast->first_time);
        value = 1.0f / IntToFloat(blast->second_time);
        time = g_blast_moby_first_id_b;
        blast->first_rest = blast->first_time - time;
        blast->second_rate = value;
        value = 1.0f / IntToFloat(blast->first_rest);
        time = g_blast_moby_first_id_c;
        blast->second_rest = blast->second_time - time;
        blast->first_rest_rate = value;
        blast->second_rest_rate = 1.0f / IntToFloat(blast->second_rest);
        if (CollLine(moby->position, g_camera_eye_state, 18, 0, 0)) {
            blast->seen_time = 0;
        } else {
            blast->seen_time = g_blast_moby_state_short_a;
            blast->seen_rate = 1.0f / IntToFloat(blast->seen_time);
            qcopy(sphere, moby->position);
            sphere[3] = 1.0f;
            if (math_fast_helper_a(sphere, 128.0f) == 1) {
                blast->near_time = g_blast_moby_state_short_b;
                blast->near_rate = 1.0f / IntToFloat(blast->near_time);
                blast->shake_time = g_blast_moby_state_word;
                blast->shake_rate = 1.0f / IntToFloat(blast->shake_time);
                extra_time = g_blast_moby_extra_word;
                blast->shake_time += extra_time;
            } else {
                blast->near_time = 0;
                blast->shake_time = 0;
            }
        }
        part_emit_blast_and_shake(moby, up);
    }
    return moby;
}
