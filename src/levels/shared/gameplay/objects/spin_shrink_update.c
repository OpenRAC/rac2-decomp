#include "common.h"
extern u8 g_hero_state[];
extern f32 fast_vec_dist(void *, void *);
extern void cam_compute_view_direction(void *, void *, int);
extern int flag_set_first_pending(void *);
extern int snd_start_in_slot(int, int, int);
extern void euler_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void vec_negate_and_forward(void *, void *, int);
extern void FastVecScale(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);
extern void set_identity_rotation_rows(void *);
extern void part_kill(void *);
extern void moby_mark_spawned(void *);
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
void spin_shrink_update(u8 *obj) {
    u8 *ctl = *(u8 **)(obj + 0x68);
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
    if (flag_set_first_pending(obj) && obj[0x20] == 0x10) snd_start_in_slot(0x12, 0, 0);
    if (obj[0x31]) {
        f = fast_vec_dist(g_hero_state + 0x80, obj + 0x10);
        *(f32 *)(ctl + 0x44) = f;
    if (g_spin_shrink_far_distance <= f) obj[0x23] = 127;
    } else *(f32 *)(ctl + 0x44) = 2000.0f;
    if (obj[0x20] == 0) {
        qzero_nc(rot);
        rot[2] = 0.018907737f;
        euler_rotation_basis(scratch.transform.mat, rot);
        multiply_matrix3x3(obj + 0xC0, obj + 0xC0, scratch.transform.mat);
        cam_compute_view_direction(obj + 0x10, ctl + 0x10, 0);
        vec_negate_and_forward(obj + 0xC0, ctl + 0x10, 0);
    } else {
        qzero_nc(rot);
        rot[2] = ((45.0f - (f32)*(u16 *)(obj + 0x96)) * 22.0f + 155.0f) * 0.00029088825f;
        euler_rotation_basis(scratch.transform.mat, rot);
        if (flag_set_first_pending(obj)) { obj[0x23] = 127; *(f32 *)(obj + 0x2C) *= 1.2f; }
        if (obj[0x23] >= 3) obj[0x23]--;
        if (obj[0x23] >= 11 && obj[0x20] == 0x10) {
            switch (*(u16 *)(obj + 0x96) & 3) {
            case 0:
                FastVecScale(scratch.transform.start, obj + 0xC0, -g_spin_shrink_spray_offset);
                FastVecAdd(scratch.transform.start, scratch.transform.start, obj + 0x10);
                FastVecScale(scratch.transform.end, obj + 0xD0, -g_spin_shrink_spray_speed);
                break;
            case 1:
                FastVecScale(scratch.transform.start, obj + 0xC0, g_spin_shrink_spray_offset);
                FastVecAdd(scratch.transform.start, scratch.transform.start, obj + 0x10);
                FastVecScale(scratch.transform.end, obj + 0xD0, g_spin_shrink_spray_speed);
                break;
            case 2:
                FastVecScale(scratch.transform.start, obj + 0xD0, g_spin_shrink_spray_offset);
                FastVecAdd(scratch.transform.start, scratch.transform.start, obj + 0x10);
                FastVecScale(scratch.transform.end, obj + 0xC0, g_spin_shrink_spray_speed);
                break;
            case 3:
                FastVecScale(scratch.transform.start, obj + 0xD0, -g_spin_shrink_spray_offset);
                FastVecAdd(scratch.transform.start, scratch.transform.start, obj + 0x10);
                FastVecScale(scratch.transform.end, obj + 0xC0, -g_spin_shrink_spray_speed);
                break;
            }
            part_emit_spray_burst(scratch.transform.start, scratch.transform.end, g_spin_shrink_spray_count, 0);
        }
        set_identity_rotation_rows(scratch.transform.scale);
        scratch.transform.scale[0] = scratch.transform.scale[5] = scratch.transform.scale[10] = (45.0f - (f32)*(u16 *)(obj + 0x96) * 0.022222223f) * (g_spin_shrink_scale_rate * 0.022222223f);
        multiply_matrix3x3(scratch.transform.mat, scratch.transform.scale, scratch.transform.mat);
        multiply_matrix3x3(obj + 0xC0, obj + 0xC0, scratch.transform.mat);
        
        if (*(u16 *)(obj + 0x96) >= 46) {
            moby_mark_spawned(obj);
            return;
        }
        if (obj[0x20] == 0x10) {
            qcopy(obj + 0x10, g_hero_state + 0x80);
            cam_compute_view_direction(obj + 0x10, ctl + 0x10, 0);
            vec_negate_and_forward(obj + 0xC0, ctl + 0x10, 0);
            vec_scale_to_length(scratch.transform.start, ctl + 0x10, -((f32)*(u16 *)(obj + 0x96) * 0.022222223f) * 7.5f);
            FastVecAdd(obj + 0x10, obj + 0x10, scratch.transform.start);
        } else {
            qcopy(obj + 0x10, g_spin_shrink_target_moby + 0x10);
            cam_compute_view_direction(obj + 0x10, ctl + 0x10, 0);
            vec_negate_and_forward(obj + 0xC0, ctl + 0x10, 0);
            vec_scale_to_length(scratch.transform.start, ctl + 0x10, -((f32)*(u16 *)(obj + 0x96) * 0.022222223f) * 7.5f);
            FastVecAdd(obj + 0x10, obj + 0x10, scratch.transform.start);
        }
    }
    if (*(u16 *)(obj + 0x96) < 65535) (*(u16 *)(obj + 0x96))++;
    else *(u16 *)(obj + 0x96) = 0;
    if (*(s16 *)(ctl + 0x2A) != 0 && (*(u16 *)(obj + 0x96) & 31) == 0) {
        FastVecScale(rot, ctl + 0x10, 6.0f);
        FastVecScale(scratch.collision.mat, ctl + 0x10, -3.0f);
        FastVecAdd(rot, rot, obj + 0x10);
        FastVecAdd(scratch.collision.mat, scratch.collision.mat, obj + 0x10);
        if (CollLine(scratch.collision.mat, rot, 0x12, 0, 0) == 0) {
            arena_push_point_out(obj + 0x10, 0.0f);
            FastVecScale(scratch.collision.move,
                obj + 0xC0 + math_random_int_below(2) * 16,
                math_random_int_below(2) ? g_spin_shrink_side_offset_positive : -g_spin_shrink_side_offset_negative);
            FastVecAdd(obj + 0x10, obj + 0x10, scratch.collision.move);
            arena_push_point_out(obj + 0x10, 0.0f);
            FastVecScale(scratch.collision.start, ctl + 0x10, 3.0f);
            FastVecScale(scratch.collision.end, ctl + 0x10, -3.0f);
            FastVecAdd(scratch.collision.start, scratch.collision.start, obj + 0x10);
            FastVecAdd(scratch.collision.end, scratch.collision.end, obj + 0x10);
            if (CollLine(scratch.collision.end, scratch.collision.start, 0x12, 0, 0)) qcopy(obj + 0x10, ref_L22_003FC870_08);
            *(s16 *)(ctl + 0x2A) = 0;
        }
    }
}
