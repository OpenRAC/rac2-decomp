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
        qcopy(vars->start_position, moby->position);
        qcopy(vars->start_rotation, moby->rot);
        level = g_current_map_index[0];
        vars->amount = 0;
        vars->unk_B8 = 0;
        if ((g_moby_group_flags[moby->mission + (level << 4)] & 0x80) ||
            (uid = (u16)moby->uid, g_level_save_state_backup.collected[(s16)uid]) ||
            (entry = g_moby_nibble_table + (((s16)uid >> 1) + (level << 10)),
            (bits = *entry, (uid & 1) ? (bits >> 4) & 7 : bits & 7))) {
            vars->is_done = 1;
            moby_set_state(moby, 2, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1: {
        u16 uid;

        if (moby->command)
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
            vars->is_done = 1;
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    case 2: {
        f32 t;

        vars->amount += 1.0f / vars->move_frames;
        if (vars->amount > 1.0f)
            vars->amount = 1.0f;
        else if (vars->amount < 0.0f)
            vars->amount = 0.0f;
        t = 1.0f - FastCos(vars->amount * 3.14159274f);
        t = t * 0.5f;
        FastVecScale(delta, vars->move, t);
        euler_rotation_basis(rotation, vars->start_rotation);
        matrix_mul_vec3(delta, delta, rotation);
        FastVecAdd(moby->position, vars->start_position, delta);
        moby->rot[2] = math_move_angle_toward_target(vars->start_rotation[2], FastAddRotations(vars->start_rotation[2], vars->turn_z), t);
        moby->rot[1] = math_move_angle_toward_target(vars->start_rotation[1], FastAddRotations(vars->start_rotation[1], vars->turn_y), t);
        moby->rot[0] = math_move_angle_toward_target(vars->start_rotation[0], FastAddRotations(vars->start_rotation[0], vars->turn_x), t);
        if (vars->amount >= 1.0f) {
            vars->timer = vars->wait_frames;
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
            vars->is_done = 1;
        }
        if (!vars->is_done && !moby->command && fast_dec_word_timer(&vars->timer))
            moby_set_state(moby, 4, -1);
        break;
    }
    case 4: {
        f32 t;

        vars->amount -= 1.0f / vars->move_frames;
        if (vars->amount > 1.0f)
            vars->amount = 1.0f;
        else if (vars->amount < 0.0f)
            vars->amount = 0.0f;
        t = 1.0f - FastCos(vars->amount * 3.14159274f);
        t = t * 0.5f;
        FastVecScale(delta, vars->move, t);
        euler_rotation_basis(rotation, vars->start_rotation);
        matrix_mul_vec3(delta, delta, rotation);
        FastVecAdd(moby->position, vars->start_position, delta);
        moby->rot[2] = math_move_angle_toward_target(vars->start_rotation[2], FastAddRotations(vars->start_rotation[2], vars->turn_z), t);
        moby->rot[1] = math_move_angle_toward_target(vars->start_rotation[1], FastAddRotations(vars->start_rotation[1], vars->turn_y), t);
        moby->rot[0] = math_move_angle_toward_target(vars->start_rotation[0], FastAddRotations(vars->start_rotation[0], vars->turn_x), t);
        if (vars->amount >= 1.0f)
            moby_set_state(moby, 1, -1);
        if (moby->command)
            moby_set_state(moby, 2, -1);
        if (vars->cuboid_index != -1 && IsPointInCuboid(&g_hero.motion, vars->cuboid_index)) {
            vars->is_done = 1;
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    }
    if (moby->oclass == 0xA9D /* moby class 2717 */ && moby->state >= 2 && moby->state < 5)
        gfx_add_draw_callback_first(gfx_draw_scrolling_ribbon, moby);
    if (moby->state < 5) {
        FastVecSub(delta, moby->position, oldPos);
        mat_combine_and_store(&vars->ride, delta, oldAngle, moby->rot);
    }
    if (vars->is_loop)
        moby->command = 0;
}
