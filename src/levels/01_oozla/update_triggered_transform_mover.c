#include "common.h"
#include "pvars/triggered_transform_mover.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern s32 g_current_map_index[] __attribute__((sda));
extern u8 g_moby_group_flags[] NOT_SDA;
extern u8 g_moby_nibble_table[] NOT_SDA;
extern struct { u8 header[0x464]; u8 collected[0]; } g_level_save_state_backup;
extern s32 IsPointInCuboid(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 FastCos(f32);
extern void FastVecScale(void *, void *, f32);
extern void euler_rotation_basis(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern f32 FastAddRotations(f32, f32);
extern f32 math_move_angle_toward_target(f32, f32, f32);
extern s32 fast_dec_word_timer(void *);
extern void gfx_add_draw_callback_first(void (*)(void *), void *);
extern void gfx_draw_scrolling_ribbon(void *);
extern void mat_combine_and_store(void *, void *, void *, void *);

/* Saves the starting transform, waits for a trigger or saved activation, and
   eases the position and Euler angles through the outgoing and returning states.
   The branch-local counter pointers and blend values have separate lifetimes. */
/* Slides a platform to its second spot when triggered, then slides it back. */
void UpdateTriggeredTransformMover(Moby *moby)
{
    f32 oldPos[4] __attribute__((aligned(16)));
    f32 oldAngle[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    f32 rotation[12] __attribute__((aligned(16)));
    TriggeredTransformMoverVars *vars = moby->pvars;
    s32 level, bits;
    u16 uid;
    u8 *entry;

    qcopy(oldPos, moby->position);
    qcopy(oldAngle, moby->rot);
    switch (moby->state) {
    case 0:
        qcopy(vars->unk_60, moby->position);
        qcopy(vars->unk_70, moby->rot);
        level = g_current_map_index[0];
        vars->unk_AC = 0;
        vars->unk_B8 = 0;
        if ((g_moby_group_flags[moby->mission + (level << 4)] & 0x80) ||
            (uid = (u16)moby->uid, g_level_save_state_backup.collected[(s16)uid]) ||
            (entry = g_moby_nibble_table + (((s16)uid >> 1) + (level << 10)),
            (bits = *entry, (uid & 1) ? (bits >> 4) & 7 : bits & 7))) {
            vars->unk_A8 = 1;
            moby_set_state(moby, 2, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1: {
        u16 uid;

        if (moby->unk_BC)
            moby_set_state(moby, 2, -1);
        if (vars->cuboid_index != -1 && IsPointInCuboid(&g_hero.motion, vars->cuboid_index)) {
            uid = (u16)moby->uid;
            if (uid & 1) {
                u8 *entry = g_moby_nibble_table + (((s16)uid >> 1) + (g_current_map_index[0] << 10));
                if (((*entry >> 4) & 7) != 7)
                    *entry += 0x10;
            } else {
                u8 *entry = g_moby_nibble_table + (((s16)uid >> 1) + (g_current_map_index[0] << 10));
                if ((*entry & 7) != 7)
                    ++*entry;
            }
            vars->unk_A8 = 1;
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    case 2: {
        f32 t;

        vars->unk_AC += 1.0f / vars->unk_A4;
        if (vars->unk_AC > 1.0f)
            vars->unk_AC = 1.0f;
        else if (vars->unk_AC < 0.0f)
            vars->unk_AC = 0.0f;
        t = 1.0f - FastCos(vars->unk_AC * 3.14159274f);
        t = t * 0.5f;
        FastVecScale(delta, vars->unk_80, t);
        euler_rotation_basis(rotation, vars->unk_70);
        matrix_mul_vec3(delta, delta, rotation);
        FastVecAdd(moby->position, vars->unk_60, delta);
        moby->rot[2] = math_move_angle_toward_target(vars->unk_70[2], FastAddRotations(vars->unk_70[2], vars->unk_98), t);
        moby->rot[1] = math_move_angle_toward_target(vars->unk_70[1], FastAddRotations(vars->unk_70[1], vars->unk_94), t);
        moby->rot[0] = math_move_angle_toward_target(vars->unk_70[0], FastAddRotations(vars->unk_70[0], vars->unk_90), t);
        if (vars->unk_AC >= 1.0f) {
            vars->timer = vars->unk_AA;
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    case 3: {
        u16 uid;

        if (vars->cuboid_index != -1 && IsPointInCuboid(&g_hero.motion, vars->cuboid_index)) {
            uid = (u16)moby->uid;
            if (uid & 1) {
                u8 *entry = g_moby_nibble_table + (((s16)uid >> 1) + (g_current_map_index[0] << 10));
                if (((*entry >> 4) & 7) != 7)
                    *entry += 0x10;
            } else {
                u8 *entry = g_moby_nibble_table + (((s16)uid >> 1) + (g_current_map_index[0] << 10));
                if ((*entry & 7) != 7)
                    ++*entry;
            }
            vars->unk_A8 = 1;
        }
        if (!vars->unk_A8 && !moby->unk_BC && fast_dec_word_timer(&vars->timer))
            moby_set_state(moby, 4, -1);
        break;
    }
    case 4: {
        f32 t;

        vars->unk_AC -= 1.0f / vars->unk_A4;
        if (vars->unk_AC > 1.0f)
            vars->unk_AC = 1.0f;
        else if (vars->unk_AC < 0.0f)
            vars->unk_AC = 0.0f;
        t = 1.0f - FastCos(vars->unk_AC * 3.14159274f);
        t = t * 0.5f;
        FastVecScale(delta, vars->unk_80, t);
        euler_rotation_basis(rotation, vars->unk_70);
        matrix_mul_vec3(delta, delta, rotation);
        FastVecAdd(moby->position, vars->unk_60, delta);
        moby->rot[2] = math_move_angle_toward_target(vars->unk_70[2], FastAddRotations(vars->unk_70[2], vars->unk_98), t);
        moby->rot[1] = math_move_angle_toward_target(vars->unk_70[1], FastAddRotations(vars->unk_70[1], vars->unk_94), t);
        moby->rot[0] = math_move_angle_toward_target(vars->unk_70[0], FastAddRotations(vars->unk_70[0], vars->unk_90), t);
        if (vars->unk_AC >= 1.0f)
            moby_set_state(moby, 1, -1);
        if (moby->unk_BC)
            moby_set_state(moby, 2, -1);
        if (vars->cuboid_index != -1 && IsPointInCuboid(&g_hero.motion, vars->cuboid_index)) {
            vars->unk_A8 = 1;
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    }
    if (moby->oclass == 0xA9D /* moby class 2717 */ && moby->state >= 2 && moby->state < 5)
        gfx_add_draw_callback_first(gfx_draw_scrolling_ribbon, moby);
    if (moby->state < 5) {
        FastVecSub(delta, moby->position, oldPos);
        mat_combine_and_store((u8 *)vars + 0x20, delta, oldAngle, moby->rot);
    }
    if (vars->unk_A9)
        moby->unk_BC = 0;
}
