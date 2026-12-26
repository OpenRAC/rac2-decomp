#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SpinShrinkVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0xA];
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ u8 pad_2C[0x18];
    /* 0x44 */ f32 unk_44;
} SpinShrinkVars;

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
extern f32 g_spin_shrink_spray_offset __attribute__((sda));
extern f32 g_spin_shrink_spray_speed __attribute__((sda));
extern int g_spin_shrink_spray_count __attribute__((sda));
extern f32 g_spin_shrink_scale_rate __attribute__((sda));
extern u8 * g_spin_shrink_target_moby __attribute__((sda));
extern f32 g_spin_shrink_side_offset_positive __attribute__((sda));
extern f32 g_spin_shrink_side_offset_negative;
extern const f32 g_spin_shrink_far_distance;
extern u8 ref_L22_003FC870_08[];
extern u8 * ref_L22_003FC870_09;
extern void part_emit_spray_burst(void *, void *, int, int);

/* Updates moby class 3643 each frame. It spins and shrinks over about 45 frames following the player or a target, then removes itself. */
void spin_shrink_update(Moby *obj) {
    SpinShrinkVars *ctl = obj->pvars;
    f32 f;
    int i;
    u8 *basis;
    f32 side;
    f32 rot[4] __attribute__((aligned(16)));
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
    if (flag_set_first_pending(obj) && obj->state == 0x10) snd_start_in_slot(0x12, 0, 0);
    if (obj->in_view) {
        f = fast_vec_dist(g_hero.motion.pos, obj->position);
        ctl->unk_44 = f;
    if (g_spin_shrink_far_distance <= f) obj->alpha = 127;
    } else ctl->unk_44 = 2000.0f;
    if (obj->state == 0) {
        qzero_nc(rot);
        rot[2] = 0.018907737f;
        euler_rotation_basis(scratch.transform.mat, rot);
        multiply_matrix3x3(obj->rot_rows, obj->rot_rows, scratch.transform.mat);
        gravity_get_up_direction(obj->position, ctl->unk_10, 0);
        vec_negate_and_forward(obj->rot_rows, ctl->unk_10, 0);
    } else {
        qzero_nc(rot);
        rot[2] = ((45.0f - (f32)obj->state_time) * 22.0f + 155.0f) * 0.00029088825f;
        euler_rotation_basis(scratch.transform.mat, rot);
        if (flag_set_first_pending(obj)) { obj->alpha = 127; obj->scale *= 1.2f; }
        if (obj->alpha >= 3) obj->alpha--;
        if (obj->alpha >= 11 && obj->state == 0x10) {
            switch (obj->state_time & 3) {
            case 0:
                FastVecScale(scratch.transform.start, obj->rot_rows, -g_spin_shrink_spray_offset);
                FastVecAdd(scratch.transform.start, scratch.transform.start, obj->position);
                FastVecScale(scratch.transform.end, obj->rot_rows[1], -g_spin_shrink_spray_speed);
                break;
            case 1:
                FastVecScale(scratch.transform.start, obj->rot_rows, g_spin_shrink_spray_offset);
                FastVecAdd(scratch.transform.start, scratch.transform.start, obj->position);
                FastVecScale(scratch.transform.end, obj->rot_rows[1], g_spin_shrink_spray_speed);
                break;
            case 2:
                FastVecScale(scratch.transform.start, obj->rot_rows[1], g_spin_shrink_spray_offset);
                FastVecAdd(scratch.transform.start, scratch.transform.start, obj->position);
                FastVecScale(scratch.transform.end, obj->rot_rows, g_spin_shrink_spray_speed);
                break;
            case 3:
                FastVecScale(scratch.transform.start, obj->rot_rows[1], -g_spin_shrink_spray_offset);
                FastVecAdd(scratch.transform.start, scratch.transform.start, obj->position);
                FastVecScale(scratch.transform.end, obj->rot_rows, -g_spin_shrink_spray_speed);
                break;
            }
            part_emit_spray_burst(scratch.transform.start, scratch.transform.end, g_spin_shrink_spray_count, 0);
        }
        set_identity_rotation_rows(scratch.transform.scale);
        scratch.transform.scale[0] = scratch.transform.scale[5] = scratch.transform.scale[10] = (45.0f - (f32)obj->state_time * 0.022222223f) * (g_spin_shrink_scale_rate * 0.022222223f);
        multiply_matrix3x3(scratch.transform.mat, scratch.transform.scale, scratch.transform.mat);
        multiply_matrix3x3(obj->rot_rows, obj->rot_rows, scratch.transform.mat);
        
        if (obj->state_time >= 46) {
            DeleteMoby(obj);
            return;
        }
        if (obj->state == 0x10) {
            qcopy(obj->position, g_hero.motion.pos);
            gravity_get_up_direction(obj->position, ctl->unk_10, 0);
            vec_negate_and_forward(obj->rot_rows, ctl->unk_10, 0);
            vec_scale_to_length(scratch.transform.start, ctl->unk_10, -((f32)obj->state_time * 0.022222223f) * 7.5f);
            FastVecAdd(obj->position, obj->position, scratch.transform.start);
        } else {
            qcopy(obj->position, g_spin_shrink_target_moby + 0x10);
            gravity_get_up_direction(obj->position, ctl->unk_10, 0);
            vec_negate_and_forward(obj->rot_rows, ctl->unk_10, 0);
            vec_scale_to_length(scratch.transform.start, ctl->unk_10, -((f32)obj->state_time * 0.022222223f) * 7.5f);
            FastVecAdd(obj->position, obj->position, scratch.transform.start);
        }
    }
    if (obj->state_time < 65535) (obj->state_time)++;
    else obj->state_time = 0;
    if (ctl->unk_2A != 0 && (obj->state_time & 31) == 0) {
        FastVecScale(rot, ctl->unk_10, 6.0f);
        FastVecScale(scratch.collision.mat, ctl->unk_10, -3.0f);
        FastVecAdd(rot, rot, obj->position);
        FastVecAdd(scratch.collision.mat, scratch.collision.mat, obj->position);
        if (CollLine(scratch.collision.mat, rot, 0x12, 0, 0) == 0) {
            arena_push_point_out(obj->position, 0.0f);
            FastVecScale(scratch.collision.move,
                (u8 *)obj + 0xC0 + math_random_int_below(2) * 16,
                math_random_int_below(2) ? g_spin_shrink_side_offset_positive : -g_spin_shrink_side_offset_negative);
            FastVecAdd(obj->position, obj->position, scratch.collision.move);
            arena_push_point_out(obj->position, 0.0f);
            FastVecScale(scratch.collision.start, ctl->unk_10, 3.0f);
            FastVecScale(scratch.collision.end, ctl->unk_10, -3.0f);
            FastVecAdd(scratch.collision.start, scratch.collision.start, obj->position);
            FastVecAdd(scratch.collision.end, scratch.collision.end, obj->position);
            if (CollLine(scratch.collision.end, scratch.collision.start, 0x12, 0, 0)) qcopy(obj->position, ref_L22_003FC870_08);
            ctl->unk_2A = 0;
        }
    }
}
