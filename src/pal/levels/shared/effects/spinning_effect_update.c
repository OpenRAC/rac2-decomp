#include "names.h"
/* func_PAL_L22_003FFAFC, the PAL copy of func_L22_003FB310: the same C, where 45 becomes 37, 46 becomes 38,
 * 0.022222223f becomes 0.027027028f, 0.018907737f becomes 0.022689285f, 0.00029088825f becomes 0.0003490659f,
 * and the switch's second distance is scaled by 1.2f. Its own unit, so that func_PAL_L22_004001E8 stays external. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SpinningEffectUpdateVars {
    /* 0x00 */ u8 pad_00[0x2A];
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ f32 dist;
} SpinningEffectUpdateVars;

extern f32 fast_vec_dist(void *, void *);
extern void gravity_get_up_direction(void *, void *, int);
extern int flag_set_first_pending(void *);
extern int snd_start_in_slot(int, int, int);
extern void euler_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void vec_negate_and_forward(void *, void *, int);
extern void FastVecScale(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);
extern void set_identity_rotation_rows(void *);
extern void part_kill(void *);
extern void DeleteMoby(void *);
extern void vec_scale_to_length(void *, void *, f32);
extern int CollLine(void *, void *, int, int, int);
extern void arena_push_point_out(void *, f32);
extern int math_random_int_below(int);
extern f32 g_spinning_effect_spark_start_distance __attribute__((sda));
extern f32 g_spinning_effect_spark_direction_scale __attribute__((sda));
extern int g_spinning_effect_spark_count __attribute__((sda));
extern f32 g_spinning_effect_shrink_scale __attribute__((sda));
extern u8 * g_spinning_effect_followed_moby __attribute__((sda));
extern f32 g_spinning_effect_hop_distance_forward __attribute__((sda));
extern f32 g_spinning_effect_hop_distance_back;
extern const f32 g_spinning_effect_far_hero_distance;
extern u8 g_spinning_effect_fallback_position[];
extern u8 * g_spinning_effect_reusable_moby;
extern void part_l22_emit_spark_burst_pal(void *, void *, int, int);
extern void part_update_effect_particles_pal(void *);

/* Per-frame update for moby class 3642: a spinning, shrinking effect that follows the camera view, throws sparks, kills its particles and removes itself when done. (PAL: 50 Hz timings) */
void spinning_effect_update_pal(Moby *obj) {
    f32 axis[4] __attribute__((aligned(16)));
    SpinningEffectUpdateVars *vars = obj->pvars;
    f32 dist;
    int i;
    f32 rot[4] __attribute__((aligned(16)));
    /* Transform construction and collision recovery use this scratch space
     * in separate phases. */
    union {
        struct {
            f32 mat[12];
            f32 start[4];
            f32 end[4];
            f32 scale[12];
        } transform;
        struct {
            f32 mat[4];
            f32 move[4];
            f32 start[4];
            f32 end[4];
        } collision;
    } scratch __attribute__((aligned(16)));
    if (obj->state == 0x62) return;
    dist = fast_vec_dist(g_hero.motion.pos, obj->position);
    vars->dist = dist;
    if (g_spinning_effect_far_hero_distance <= dist) obj->alpha = 255;
    gravity_get_up_direction(obj->position, axis, 0);
    if (flag_set_first_pending(obj) && obj->state == 0x10) snd_start_in_slot(0x12, 0, 0);
    if (obj->state == 0) {
        qzero_nc(rot);
        rot[2] = 0.022689285f;
        euler_rotation_basis(scratch.transform.mat, rot);
        multiply_matrix3x3(obj->rot_rows, obj->rot_rows, scratch.transform.mat);
        vec_negate_and_forward(obj->rot_rows, axis, 0);
        part_update_effect_particles_pal(obj);
    } else {
        qzero_nc(rot);
        rot[2] = ((37.0f - (f32)obj->state_time) * 22.0f + 155.0f) * 0.0003490659f;
        euler_rotation_basis(scratch.transform.mat, rot);

        if (obj->alpha >= 3) obj->alpha--;
        if (obj->alpha >= 11 && obj->state == 0x10) {
            switch (obj->state_time & 3) {
            case 0:
                FastVecScale(scratch.transform.start, obj->rot_rows, -g_spinning_effect_spark_start_distance);
                FastVecAdd(scratch.transform.start, scratch.transform.start, obj->position);
                FastVecScale(scratch.transform.end, obj->rot_rows[1], -(g_spinning_effect_spark_direction_scale * 1.2f));
                break;
            case 1:
                FastVecScale(scratch.transform.start, obj->rot_rows, g_spinning_effect_spark_start_distance);
                FastVecAdd(scratch.transform.start, scratch.transform.start, obj->position);
                FastVecScale(scratch.transform.end, obj->rot_rows[1], g_spinning_effect_spark_direction_scale * 1.2f);
                break;
            case 2:
                FastVecScale(scratch.transform.start, obj->rot_rows[1], g_spinning_effect_spark_start_distance);
                FastVecAdd(scratch.transform.start, scratch.transform.start, obj->position);
                FastVecScale(scratch.transform.end, obj->rot_rows, g_spinning_effect_spark_direction_scale * 1.2f);
                break;
            case 3:
                FastVecScale(scratch.transform.start, obj->rot_rows[1], -g_spinning_effect_spark_start_distance);
                FastVecAdd(scratch.transform.start, scratch.transform.start, obj->position);
                FastVecScale(scratch.transform.end, obj->rot_rows, -(g_spinning_effect_spark_direction_scale * 1.2f));
                break;
            }
            part_l22_emit_spark_burst_pal(scratch.transform.start, scratch.transform.end, g_spinning_effect_spark_count, 0);
        }
        set_identity_rotation_rows(scratch.transform.scale);
        dist = (37.0f - (f32)obj->state_time * 0.027027028f) * (g_spinning_effect_shrink_scale * 0.027027028f);
        scratch.transform.scale[0] = scratch.transform.scale[5] = scratch.transform.scale[10] = dist;
        multiply_matrix3x3(scratch.transform.mat, scratch.transform.scale, scratch.transform.mat);
        multiply_matrix3x3(obj->rot_rows, obj->rot_rows, scratch.transform.mat);
        for (i = 0; i < 8; i++) {
            void **slot = (void **)((u8 *)vars + 0x60 + i * 4);
            if (*slot) { part_kill(*slot); *slot = 0; }
        }
        if (obj->state_time >= 38) {
            if (g_spinning_effect_reusable_moby == obj) obj->state = 0x62; else DeleteMoby(obj);
            return;
        }
        if (obj->state == 0x10) {
            qcopy(obj->position, g_hero.motion.pos);
            gravity_get_up_direction(obj->position, axis, 0);
            vec_negate_and_forward(obj->rot_rows, axis, 0);
            vec_scale_to_length(scratch.transform.start, axis, -((f32)obj->state_time * 0.027027028f) * 7.5f);
            FastVecAdd(obj->position, obj->position, scratch.transform.start);
        } else {
            qcopy(obj->position, g_spinning_effect_followed_moby + 0x10);
            gravity_get_up_direction(obj->position, axis, 0);
            vec_negate_and_forward(obj->rot_rows, axis, 0);
            vec_scale_to_length(scratch.transform.start, axis, -((f32)obj->state_time * 0.027027028f) * 7.5f);
            FastVecAdd(obj->position, obj->position, scratch.transform.start);
        }
    }
    if (obj->state_time < 65535) (obj->state_time)++;
    else obj->state_time = 0;
    if (vars->unk_2A != 0 && (obj->state_time & 31) == 0) {
        FastVecScale(rot, axis, 6.0f);
        FastVecScale(scratch.collision.mat, axis, -3.0f);
        FastVecAdd(rot, rot, obj->position);
        FastVecAdd(scratch.collision.mat, scratch.collision.mat, obj->position);
        if (CollLine(scratch.collision.mat, rot, 0x12, 0, 0) == 0) {
            arena_push_point_out(obj->position, 0.0f);
            FastVecScale(scratch.collision.move,
                (u8 *)obj + 0xC0 + math_random_int_below(2) * 16,
                math_random_int_below(2) ? g_spinning_effect_hop_distance_forward : -g_spinning_effect_hop_distance_back);
            FastVecAdd(obj->position, obj->position, scratch.collision.move);
            arena_push_point_out(obj->position, 0.0f);
            FastVecScale(scratch.collision.start, axis, 3.0f);
            FastVecScale(scratch.collision.end, axis, -3.0f);
            FastVecAdd(scratch.collision.start, scratch.collision.start, obj->position);
            FastVecAdd(scratch.collision.end, scratch.collision.end, obj->position);
            if (CollLine(scratch.collision.end, scratch.collision.start, 0x12, 0, 0)) qcopy(obj->position, g_spinning_effect_fallback_position);
            vars->unk_2A = 0;
        }
    }
}
