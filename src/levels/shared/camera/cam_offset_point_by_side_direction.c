#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "enums/hero_state.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/particles.h"
#include "structs/hero.h"

extern f32 ApproachValue(void *value, float target, float step);
extern void euler_to_matrix(void *, void *);
extern float fast_subtract_rotations(float, float);
extern void math_store_angle_update_result(struct Moby *object, void *angle, int arg_a, int arg_b, float delta);
extern void matrix_from_basis_rows(void *, void *);
extern void vec_set_length_xy(void *, void *, float);

extern Hero g_hero_state_platform_view;

extern char g_hero_state_object_view[];

extern char g_hero_state_height_offset_view[];

extern char g_hero_state_vector_view[];

            /* 0x00189E20 */

extern unsigned char g_hero_state_transition_view[];

extern unsigned char g_hero_state_basis_view[];

extern char g_hero_state_height_scale_view[];

extern char g_hero_state_sideways_scale_view[];

typedef struct {
    unsigned char pad[120];
    int field120;
} Node;

extern Hero g_hero_state_record;

extern int g_current_game_mode_l00 __attribute__((sda));

/* Dispatches on one byte of a fixed global table: when it is zero it copies a 16-byte block from the second argument to the first and then accumulates two table-derived floats, each scaled by the third argument, into the first two words of that block; when it is 1 or 2 it builds a 16-byte vector from two table-derived values and a zero, fills two 64-byte matrices through helper routines, composes them into a vector and passes that vector with the two pointers to a closing routine. */
/* Moves a point sideways, by the distance given, relative to the current camera or view mode. */
void cam_offset_point_by_side_direction(VecQuad *out, VecQuad *in, float scale)
{
    char *hero_base = g_hero_state_object_view;
    unsigned char view_mode;

    view_mode = *(unsigned char *)(hero_base + 0x22C3);

    switch (view_mode) {
    case 0:
        *out = *in;
        *(float *)out += FastCos(*(float *)(*(int *)(hero_base + 0x2290) + 248)) * scale;
        *(float *)((char *)out + 4) += FastSin(*(float *)(*(int *)(hero_base + 0x2290) + 248)) * scale;
        break;
    case 1:
    case 2: {
        float m[16];
        float v[4];

        v[0] = FastCos(0.0f) * scale;
        v[1] = FastSin(0.0f) * scale;
        v[2] = 0.0f;
        euler_to_matrix(m, (char *)*(int *)(hero_base + 0x2290) + 240);
        transform_vector(v, v, m);
        FastVecAdd(out, in, v);
        break;
    }
    }
}

/* Reads a byte state from a global root; when zero it copies a 16-byte vector and adds a float to its third element, otherwise (state 1 or 2) it builds a 4x4 matrix from a global object and transforms a vector by it. */
/* Offsets a point by the given amount along the view height direction, turned by the current view mode. */
void cam_offset_point_in_view_space(VecQuad *out, VecQuad *in, float amount)
{
    char *hero_base = g_hero_state_height_offset_view;
    unsigned char mode_byte = hero_base[8899];
    int view_mode = mode_byte;
    float matrix[4][4];
    float offset[4];

    if (view_mode == 0) {
        *out = *in;
        ((float *)out)[2] += amount;
        return;
    }
    if (view_mode < 0)
        return;
    if (view_mode >= 3)
        return;
    vec_clear_128(offset);
    offset[2] = amount;
    euler_to_matrix(matrix, *(int *)(hero_base + 0x2290) + 240);
    transform_vector(offset, offset, matrix);
    FastVecAdd(out, in, offset);
}

/* switches on a state byte in a shared table: copies 16 bytes and clears the third word, or computes a dot product that scales a vector and subtracts it into the destination */
/* Flattens a vector against the current view mode, removing the part that points along the view direction. */
void cam_project_vector_onto_view_plane(char *dst, char *src)
{
    char projected[16];
    char *hero_base;
    float dot;

    hero_base = g_hero_state_vector_view;
    switch (*(unsigned char *)(hero_base + 0x22C3)) {
    case 0:
        vec_copy(dst, src);
        *(int *)(dst + 8) = 0;
        break;
    case 1:
        vec_scale_to_length(projected, hero_base + 672, 1.0f);
        dot = FastVecDot(projected, src);
        FastVecScale(projected, projected, dot);
        FastVecSub(dst, src, projected);
        break;
    case 2:
        dot = FastVecDot(hero_base + 704, src);
        FastVecScale(projected, hero_base + 704, dot);
        FastVecSub(dst, src, projected);
        break;
    }
}

/* Reads one byte and one pointer from a shared global; returns a callee float when the byte is zero, returns 0.0f when the byte is outside 0..2, otherwise fills three stack locals through three callees and returns the last callee float. */
/* Returns the length of a vector after turning it into the current view mode space. */
float cam_get_view_space_vector_length(char *vec)
{
    char matrix[64];
    char inverse[64];
    char result[16];
    unsigned char *hero_base = g_hero_state_transition_view;
    int view_mode = hero_base[8899];

    if (view_mode == 0)
        return vec_length_xy(vec);
    if (view_mode < 0)
        return 0.0f;
    if (view_mode >= 3)
        return 0.0f;
    euler_to_matrix(matrix, (char *)(*(int *)(hero_base + 0x2290) + 240));
    matrix_from_basis_rows(inverse, matrix);
    transform_vector(result, vec, inverse);
    return vec_length_xy(result);
}

/* Returns the height part of a vector after turning it into the current view mode space. */
float cam_get_view_space_height(char *in)
{
    Hero *hero_base = &g_hero_state_record;
    int view_mode = hero_base->gravity_mode;
    float rotated[4];

    if (view_mode == 0)
        return *(float *)(in + 8);
    if (view_mode < 0)
        return 0.0f;
    if (view_mode >= 3)
        return 0.0f;
    matrix_mul_vec3(rotated, in, hero_base->inv_rot_matrix);
    return rotated[2];
}

/* Copies a vector into view space, sets its height to the given value, and turns it back. */
void cam_set_view_space_height(VecQuad *dst, VecQuad *src, float k)
{
    Hero *hero_base = &g_hero_state_record;
    int view_mode = hero_base->gravity_mode;

    if (view_mode == 0) {
        *dst = *src;
        ((float *)dst)[2] = k;
        return;
    }
    if (view_mode < 0)
        return;
    if (view_mode >= 3)
        return;
    transform_vector(dst, src, hero_base->inv_rot_matrix);
    ((float *)dst)[2] = k;
    transform_vector(dst, dst, hero_base);
}

/* reads a mode byte from a global block; when zero it forwards the arguments to one helper, otherwise it range-checks the byte and drives two helpers with the object and block pointers */
/* Sets a vector to a given length in view space, then turns it back to world space. */
void cam_set_view_space_vector_length(char *vec, int source, float length)
{
    unsigned char *hero_base = g_hero_state_basis_view;
    float saved_length;
    int view_mode;

    saved_length = length;
    view_mode = hero_base[8899];
    if (view_mode == 0) {
        vec_set_length_xy(vec, source, length);
        return;
    }
    if (view_mode < 0)
        return;
    if (view_mode >= 3)
        return;
    transform_vector(vec, source, (char *)hero_base + 0x40);
    vec_set_length_xy(vec, vec, saved_length);
    transform_vector(vec, vec, hero_base);
}

/* Flag-gated record update: copies 16 bytes src->dst and scales dst+8 by k when a byte flag is zero, otherwise runs two helper calls with DATA0+64 and DATA0 offsets and scales the same field between them. */
/* Scales the height part of a vector in view space, then turns it back to world space. */
void cam_scale_view_space_height(float *dst, char *src, float k)
{
    char *hero_base = g_hero_state_height_scale_view;
    int view_mode = *(unsigned char *)(hero_base + 0x22C3);

    if (view_mode == 0) {
        vec_copy(dst, src);
        dst[2] = dst[2] * k;
        return;
    }
    if (view_mode < 0)
        return;
    if (view_mode >= 3)
        return;
    transform_vector(dst, src, hero_base + 64);
    dst[2] = dst[2] * k;
    transform_vector(dst, dst, hero_base);
}

/* dispatches on one byte of a global table with a three-case switch: case 0 scales two floats of the destination by the incoming scale, cases 1 and 2 first run a helper over the destination with a table at +64, scale the same two floats and then run a second helper with the destination as both source and destination */
/* Scales the sideways parts of a vector in view space, then turns it back to world space. */
void cam_scale_view_space_sideways(float *dst, void *src, float scale)
{
    char *hero_base = g_hero_state_sideways_scale_view;
    int view_mode = *(unsigned char *)(hero_base + 0x22C3);

    switch (view_mode) {
    case 0:
        dst[0] = dst[0] * scale;
        dst[1] = dst[1] * scale;
        break;
    case 1:
    case 2:
        transform_vector(dst, src, hero_base + 64);
        dst[0] = dst[0] * scale;
        dst[1] = dst[1] * scale;
        transform_vector(dst, dst, hero_base);
        break;
    }

}

#ifndef RAC2_T_ENTRY_262570
#define RAC2_T_ENTRY_262570
#endif

extern unsigned char g_weapon_ammo_type_table[];

extern int g_weapon_ammo_counts[];

/* Spends the given amount of ammo for a weapon slot if there is enough. Returns 1 on success and 0 if there is not enough. */
int weapon_spend_ammo(int slot_index, int cost)
{
    int slot = slot_index;
    unsigned char type_index;
    WeaponRow *entry;
    int current;

    if (slot == -1)
        slot = g_hero.items[0].item_id;
    type_index = g_weapon_ammo_type_table[slot];

    entry = (WeaponRow *)&g_weapon_table_l00[type_index].is_weapon;
    if (entry->max_ammo == 0)
        return 1;
    current = g_weapon_ammo_counts[slot];
    if (current < cost)
        return 0;
    g_weapon_ammo_counts[slot] = current - cost;
    return 1;
}

/* Return the complete supplied unsigned-long 64-bit value unchanged. */
/* Target: FUN_003427B0 — identity function returning its first argument */
/* Disassembly: jr ra; move v0,a0 (MIPS delay slot) */
/* Compiled with: -O2 -G0 -ffunction-sections */

/* Returns its argument unchanged. */
unsigned long math_l00_return_argument_2(unsigned long param_1)
{
  return param_1;
}

extern unsigned char g_weapon_ammo_type_table[];

#ifndef RAC2_T_ENTRY_262570
#define RAC2_T_ENTRY_262570
typedef struct {
    unsigned char pad0[142];
    unsigned short f8E;
    unsigned char rest[80];
} WeaponRow;
#endif

extern int g_weapon_ammo_counts[];

/* Returns how much ammo a weapon slot has, or 1 if that weapon has no ammo limit. */
int get_ammo(int slot_index)
{
    int slot = slot_index;
    unsigned char type_index;
    WeaponRow *entry;

    if (slot == -1)
        slot = g_hero.items[0].item_id;
    type_index = g_weapon_ammo_type_table[slot];

    entry = (WeaponRow *)&g_weapon_table_l00[type_index].is_weapon;
    if (entry->max_ammo == 0)
        return 1;
    return g_weapon_ammo_counts[slot];
}

extern s32 hero_l00_set_move_state(int, int);

/* Stores a target, a mode and a time on the hero, and starts hero state 98 unless the hero is already in states 98 to 100. */
void hero_start_target_state(VecQuad *vec, int mode, float time)
{
    char *hero_base = (char *)&g_hero_state_record + 0x18A0;
    int hero_state;

    *(VecQuad *)hero_base = *vec;
    /* rebase the copy destination (base + 0x18A0) back to the record base */
    hero_base -= 0x18A0;
    hero_state = *(int *)(hero_base + 0x2294);
    *(int *)(hero_base + 0x18B0) = mode;
    *(float *)(hero_base + 0x18AC) = time;
    if ((unsigned)(hero_state - 98) >= 3)
        hero_l00_set_move_state(HERO_STATE_APPROACH_TARGET_POSE, 2);
}

/* Returns 1 or 2 depending on which of hero states 98 to 100 is running, otherwise 0. */
int hero_get_target_state_kind(void)
{
    switch (g_hero.state.current) {
    case 98:
    case 99:
        return 1;
    case 100:
        return 2;
    }
    return 0;
}

/* Carry the hero with the supporting platform, including ledge anchors,
 * rotation and the displacement retained while the hero leaves the platform.
 * Counterpart: RAC1 update_hero_attachment in hero_mapped_animations.c.
 */
void UpdateHeroAttachment(void)
{
    float local_pos[4], local_rot[4], delta[4], next[4];
    float hero_pos[4], hero_rot[4], anchor_pos[4], anchor_rot[4], anchor2_pos[4], anchor2_rot[4];
    float offset[4];
    float height, length;
    int mode = 0;
    float blend = 0.0f;
    float old_yaw = g_hero_state_platform_view.motion.rot[2];
    MobyRide *object;

    if (g_hero_state_platform_view.air_frames == 0) {
        if ((int)g_hero_state_platform_view.ground_moby) {
            mode = 1;
            if ((int)g_hero_state_platform_view.platform_moby != (int)g_hero_state_platform_view.ground_moby)
                g_hero_state_platform_view.attach_flags &= ~1;
            *(int *)&g_hero_state_platform_view.platform_moby = (int)g_hero_state_platform_view.ground_moby;
        } else {
            g_hero_state_platform_view.platform_moby = 0;
            g_hero_state_platform_view.attach_flags &= ~1;
            g_hero_state_platform_view.attach_flags &= ~2;
        }
    } else if (g_hero_state_platform_view.state.current == 27 && (int)g_hero_state_platform_view.ledge_moby) {
        *(int *)&g_hero_state_platform_view.platform_moby = (int)g_hero_state_platform_view.ledge_moby;
        mode = 1;
    } else if (g_hero_state_platform_view.state.control_mode == 3 && (int)g_hero_state_platform_view.ledge_moby) {
        *(int *)&g_hero_state_platform_view.platform_moby = (int)g_hero_state_platform_view.ledge_moby;
        mode = 1;
    } else if ((int)g_hero_state_platform_view.platform_moby) {
        mode = 1;
        IntToFloat(120 - g_hero_state_platform_view.air_frames);
        blend = g_hero_state_platform_view.air_frames;
    } else {
        g_hero_state_platform_view.platform_moby = 0;
        g_hero_state_platform_view.attach_flags &= ~1;
        g_hero_state_platform_view.attach_flags &= ~2;
    }

    if (!mode)
        return;
    object = moby_get_ride((int)g_hero_state_platform_view.platform_moby);
    if (!object)
        return;

    if (((g_hero_state_platform_view.state.control_mode == 0 || g_hero_state_platform_view.state.control_mode == 12) &&
         FastVecLength(g_hero_state_platform_view.motion.momentum) == 0.0f &&
         g_hero_state_platform_view.air_frames == 0 && g_hero_state_platform_view.path_push_timer == 0) ||
        (unsigned)(g_hero_state_platform_view.state.current - 23) < 2) {
        if (((g_hero_state_platform_view.attach_flags ^ 1) & 1)) {
            if ((unsigned)(g_hero_state_platform_view.state.current - 23) < 2) {
                qcopy(delta, g_hero_state_platform_view.ledge_pull_pos);
                delta[0] += FastCos(FastAddRotations(g_hero_state_platform_view.ledge_normal_yaw,
                        3.1415925f)) * 0.45f;
                delta[1] += FastSin(FastAddRotations(g_hero_state_platform_view.ledge_normal_yaw,
                        3.1415925f)) * 0.45f;
                delta[2] -= -1.43f;
                moby_transform_point_and_rotation_by_parent((int)g_hero_state_platform_view.moby, (int)g_hero_state_platform_view.platform_moby,
                        g_hero_state_platform_view.ledge_pull_pos, g_hero_state_platform_view.motion.rot, next, hero_pos);
                moby_transform_point_and_rotation_by_parent((int)g_hero_state_platform_view.moby, (int)g_hero_state_platform_view.platform_moby, delta,
                        g_hero_state_platform_view.motion.rot, delta, hero_pos);
                moby_get_attachment_rotation_angles((int)g_hero_state_platform_view.moby, (int)g_hero_state_platform_view.platform_moby,
                        g_hero_state_platform_view.ledge_pull_pos, g_hero_state_platform_view.motion.rot, g_hero_state_platform_view.attach_anchor_pos,
                        hero_pos);
                moby_get_attachment_rotation_angles((int)g_hero_state_platform_view.moby, (int)g_hero_state_platform_view.platform_moby, delta,
                        g_hero_state_platform_view.motion.rot, g_hero_state_platform_view.attach_anchor_alt_pos, hero_pos);
            } else if (object->flags & 4) {
                moby_get_attachment_rotation_angles((int)g_hero_state_platform_view.moby, (int)g_hero_state_platform_view.platform_moby,
                        g_hero_state_platform_view.motion.pos, g_hero_state_platform_view.motion.rot, g_hero_state_platform_view.attach_anchor_pos, delta);
            } else {
                moby_transform_point_and_rotation_by_parent((int)g_hero_state_platform_view.moby, (int)g_hero_state_platform_view.platform_moby,
                        g_hero_state_platform_view.motion.pos, g_hero_state_platform_view.motion.rot, next, hero_pos);
                moby_get_attachment_rotation_angles((int)g_hero_state_platform_view.moby, (int)g_hero_state_platform_view.platform_moby, next, hero_pos,
                        g_hero_state_platform_view.attach_anchor_pos, delta);
            }
            g_hero_state_platform_view.attach_flags |= 1;
        }
    } else
        g_hero_state_platform_view.attach_flags &= ~1;

    if ((g_hero_state_platform_view.state.control_mode == 0 || g_hero_state_platform_view.state.control_mode == 12) && g_hero_state_platform_view.motion.yaw_rate == 0.0f &&
        g_hero_state_platform_view.air_frames == 0) {
        if (!(g_hero_state_platform_view.attach_flags & 2)) {
            moby_get_attachment_rotation_angles((int)g_hero_state_platform_view.moby, (int)g_hero_state_platform_view.platform_moby, g_hero_state_platform_view.motion.pos,
                    g_hero_state_platform_view.motion.rot, delta, g_hero_state_platform_view.attach_anchor_rot);
            g_hero_state_platform_view.attach_flags |= 2;
        }
    } else
        g_hero_state_platform_view.attach_flags &= ~2;

    if (g_hero_state_platform_view.attach_flags & 3)
        mode = 2;
    vec_clear_128(delta);
    vec_clear_128(next);

    if (blend != 0.0f) {
        int flags;
        float planar = vec_length_xy(g_hero_state_platform_view.attached_moby_move);

        flags = object->flags;
        height = g_hero_state_platform_view.attached_moby_move[2];
        length = planar;
        if (!(flags & 2)) {
            float rate = 2.0f;

            if (flags & 16)
                rate = 20.0f;
            rate *= PER_SEC_SQ(1);
            ApproachValue(&height, 0.0f, blend * PER_SEC_SQ(25));
            ApproachValue(&length, 0.0f, rate * blend);
            vec_set_length_xy(delta, (int)g_hero_state_platform_view.attached_moby_move, length);
            delta[2] = height;
        } else if ((int)g_hero_state_platform_view.platform_moby) {
            moby_transform_point_and_rotation_by_parent((int)g_hero_state_platform_view.moby, (int)g_hero_state_platform_view.platform_moby, g_hero_state_platform_view.motion.pos,
                    g_hero_state_platform_view.motion.rot, local_pos, local_rot);
            if (g_hero_state_platform_view.grapple_pull_timer == 0)
                vec_copy(g_hero_state_platform_view.motion.rot, local_rot);
            FastVecSub(delta, local_pos, g_hero_state_platform_view.motion.pos);
            qcopy(g_hero_state_platform_view.attached_moby_move, delta);
        } else
            qcopy(delta, g_hero_state_platform_view.attached_moby_move);
        qcopy(next, delta);
    } else if (mode == 1) {
        moby_transform_point_and_rotation_by_parent((int)g_hero_state_platform_view.moby, (int)g_hero_state_platform_view.platform_moby, g_hero_state_platform_view.motion.pos,
                g_hero_state_platform_view.motion.rot, local_pos, local_rot);
        if (g_hero_state_platform_view.grapple_pull_timer == 0)
            vec_copy(g_hero_state_platform_view.motion.rot, local_rot);
        FastVecSub(delta, local_pos, g_hero_state_platform_view.motion.pos);
        qcopy(g_hero_state_platform_view.attached_moby_move, delta);
    } else if (mode == 2) {
        moby_transform_point_and_rotation_by_parent((int)g_hero_state_platform_view.moby, (int)g_hero_state_platform_view.platform_moby, g_hero_state_platform_view.motion.pos,
                g_hero_state_platform_view.motion.rot, hero_pos, hero_rot);
        coll_apply_push_to_object((int)g_hero_state_platform_view.moby, (int)g_hero_state_platform_view.platform_moby, g_hero_state_platform_view.attach_anchor_pos,
                g_hero_state_platform_view.attach_anchor_rot, anchor_pos, anchor_rot);
        coll_apply_push_to_object((int)g_hero_state_platform_view.moby, (int)g_hero_state_platform_view.platform_moby, g_hero_state_platform_view.attach_anchor_alt_pos,
                g_hero_state_platform_view.attach_anchor_rot, anchor2_pos, anchor2_rot);
        if (g_hero_state_platform_view.grapple_pull_timer == 0) {
            if ((g_hero_state_platform_view.state.current == 1 || g_hero_state_platform_view.state.current == 29) &&
                g_hero_state_platform_view.hide_hero)
                g_hero_state_platform_view.motion.rot[2] = hero_rot[2];
            else
                g_hero_state_platform_view.motion.rot[2] =
                    (g_hero_state_platform_view.attach_flags & 2) ? anchor_rot[2] : hero_rot[2];
        }
        if (g_hero_state_platform_view.attach_flags & 1) {
            if ((unsigned)(g_hero_state_platform_view.state.current - 23) < 2) {
                offset[0] = FastCos(g_hero_state_platform_view.ledge_normal_yaw) * 0.45f;
                offset[1] = FastSin(g_hero_state_platform_view.ledge_normal_yaw) * 0.45f;
                offset[2] = 0;
                FastVecAdd(offset, offset, anchor2_pos);
                offset[2] += -1.43f;
                FastVecSub(delta, hero_pos, g_hero_state_platform_view.motion.pos);
                qcopy(g_hero_state_platform_view.ledge_pull_pos, offset);
                g_hero_state_platform_view.ledge_normal_yaw = fast_arc_tan(anchor_pos[0] - anchor2_pos[0],
                        anchor_pos[1] - anchor2_pos[1]);
            } else {
                float distance;

                FastVecSub(delta, anchor_pos, g_hero_state_platform_view.motion.pos);
                distance = FastVecLength(delta);
                if (distance < 0.0001f) {
                    vec_clear_128(delta);
                    qcopy(g_hero_state_platform_view.motion.pos, anchor_pos);
                } else if (distance > 2.0f) {
                    vec_clear_128(delta);
                    g_hero_state_platform_view.attach_flags &= ~2;
                    g_hero_state_platform_view.attach_flags &= ~1;
                }
                FastVecAdd(g_hero_state_platform_view.ledge_pull_pos, g_hero_state_platform_view.ledge_pull_pos, delta);
                FastVecSub(offset, delta, g_hero_state_platform_view.motion.platform_carry);
                if (FastVecLength(offset) > 0.1f)
                    g_hero_state_platform_view.attach_flags &= ~1;
            }
        } else {
            FastVecSub(delta, hero_pos, g_hero_state_platform_view.motion.pos);
            qcopy(next, delta);
        }
        qcopy(g_hero_state_platform_view.attached_moby_move, delta);
    }

    FastVecAdd(g_hero_state_platform_view.motion.platform_delta, g_hero_state_platform_view.motion.platform_delta, delta);
    g_hero_state_platform_view.motion.platform_delta[3] = fast_subtract_rotations(g_hero_state_platform_view.motion.rot[2], old_yaw);
}

extern int path_push_point_out_of_edges(int, float, char *, char *);

/* Runs a check on the hero and, if it succeeds, sets a hero field to 4. */
void hero_check_timed_condition(void)
{
    Hero *hero_base = &g_hero_state_record;

    if (path_push_point_out_of_edges(hero_base->path_constrain_pending, hero_base->capsule_radius, (char *)hero_base->motion.pos, (char *)hero_base->motion.pos)) {
        hero_base->path_push_timer = 4;
    }
}

extern int g_glow_fade_mode __attribute__((sda));

/* Fades the colors of the level glow objects back and forth over time. */
void level_fade_glow_colors(void)
{
    Moby *node;

    node = g_hero_state_record.items[4].moby;
    if (node != 0) {
        if (g_glow_fade_mode == 2)
            g_hero_state_record.item_glow_angles[0] = FastAddRotations(g_hero_state_record.item_glow_angles[0], DEG_PER_SEC(70));
        else
            g_hero_state_record.item_glow_angles[0] = FastAddRotations(g_hero_state_record.item_glow_angles[0], PER_SEC(DEG(120)));
        node->glow_color = FastTweenColor(0xd2d2d2, 0x285050,
                                 FastSin(g_hero_state_record.item_glow_angles[0]) * 0.5f + 0.5f);
    }
    node = g_hero_state_record.items[4].moby2;
    if (node != 0) {
        if (g_current_game_mode_l00 != GAME_MODE_CUTSCENE) {
            float angle;
            int target_color;

            angle = FastAddRotations(g_hero_state_record.item_glow_angles[1], PER_SEC(DEG(170)));
            g_hero_state_record.item_glow_angles[1] = angle;
            target_color = 0x1ee628;
            if (angle > 0.0f && angle < DEG(110)) {
                target_color = 0x1e1ed2;
            }
            node->glow_color = FastTweenColor(node->glow_color, target_color, 0.07f);
        } else {
            g_hero_state_record.item_glow_angles[1] = FastAddRotations(g_hero_state_record.item_glow_angles[1], PER_SEC(DEG(90)));
            node->glow_color = FastTweenColor(0x1e1ed2, 0x1e1e50,
                                     FastSin(g_hero_state_record.item_glow_angles[1]) * 0.5f + 0.5f);
        }
    }
    if (g_hero_state_record.items[4].moby3 != 0) {
        if (g_current_game_mode_l00 == GAME_MODE_CUTSCENE)
            math_store_angle_update_result((int)g_hero_state_record.items[4].moby3, &g_hero_state_record.item_glow_angles[2], 0xdcdcdc, 0x323232,
                    PER_SEC(DEG(90)));
        else
            math_store_angle_update_result((int)g_hero_state_record.items[4].moby3, &g_hero_state_record.item_glow_angles[2], 0xdcdcdc, 0x323232,
                    DEG_PER_SEC(140));
    }
}

extern char D_00189E20_4D98[];
extern void update_hero_item_mobys(char *);

/* One-shot spawn: arms the state word, and when the slot is free asks the allocator for a
   0x50A object, writes its flags, the packed constant at +0x38 and the level's tag, then runs
   the two level entry points on the argument. */
/* Creates the glow object for the level effect if it does not exist yet, then runs the two level update steps. */
void level_spawn_glow_object(char *object) {
    char *hero_base = D_00189E20_4D98;
    Moby *glow_object;

    *(int *)(hero_base + 0x12E8) = 0x2F;
    if (*(int *)(hero_base + 0x12C0) == 0) {
        glow_object = CreateMoby(MOBY_CLASS_PILOTS_HELMET);
        if (glow_object != 0) {
            glow_object->draw_dist = 0x20;
            glow_object->flags =
                glow_object->flags | MOBY_NO_UPDATE;
            glow_object->in_view = 1;
            glow_object->light = 0x20202000000000UL;
            glow_object->update = 0;
            if (glow_object->pclass->metal_part_count != 0)
                glow_object->metal_dist = 0x10;
            glow_object->flags =
                glow_object->flags | 0x800;
            *(int *)(hero_base + 0x12C0) = glow_object;
            *(int *)(hero_base + 0x12E4) = 2;
        }
    }
    part_spawn_effect_from_record(object);
    update_hero_item_mobys(object);
}

extern short g_glow_object_limit_pairs[];

extern int g_experience_points __attribute__((sda));

/* Walks the halfword pairs of the table at g_glow_object_limit_pairs (a negative first half ends it, and
   so do 77 pairs): the first half of each pair is added to a running sum while the sum stays
   within g_experience_points / 32, and each pair that passes adds its second half to *a2 and stores the
   sum to *a0. *a1 gets the final sum. The retail unit returns int without setting it: $v0 is
   live at the exit, which keeps the load of g_experience_points out of the exit branch's delay slot
   (a void function gives that slot to the load, as a $gp access). */
/* Adds up table entries until the running total passes a limit. Reports the totals through the three pointers. */
int math_sum_table_entries_under_limit(int *last_sum_out, int *total_out, int *bonus_out) {
    int sum = 0;
    int i = 0;
    short *second = &g_glow_object_limit_pairs[1];
    short *first = second - 1;

    for (; i < 77 && *first >= 0 && (sum += *first) <= (g_experience_points >> 5);
         i++, second += 2, first += 2) {
        *bonus_out += *second;
        *last_sum_out = sum;
    }
    *total_out = sum;
}

extern int g_menu_toggle_option __attribute__((sda));
extern CameraSystem g_camera_l00;

/* Returns 1 when a hero action is allowed right now. Returns 0 in several special modes and hero states. */
int hero_is_action_allowed(void)
{
    int value;

    if (g_menu_toggle_option == 0)
        return 0;
    value = g_current_game_mode_l00;
    if (value == 2 || value == 6)
        return 0;
    if ((char *)g_camera_l00.current != 0 && *(short *)((char *)g_camera_l00.current + 0x86) == 5)
        return 0;
    if (g_hero.vehicle_mode != HERO_AS_RATCHET || g_hero.state.control_mode == HERO_MODE_DYING ||
        g_hero.health.hp == 0)
        return 0;
    value = g_hero.state.current;
    if (value == 0x6F || value == 0x31 || value == 0x1C || value == 0x8C)
        return 0;
    return 1;
}
