#include "common.h"
#include "units.h"
#include "game/render.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/collision.h"

#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
typedef struct {
    u8 pad0[0x14];
    struct Moby *target;
    f32 f18;
    f32 f1C;
    f32 f20;
} FollowVars;
extern unsigned int stub_empty(int);
extern void stub_empty_12(int, int, float);
extern void hud_add_moby_marker(void *, float, u32, void *, int, float, int, float, int);
extern void gfx_register_world_draw_callback(void (*)(char *), char *);
extern void anim_start_blended_pal(void *, int, int, int);
extern s32 swingshot_hook_spawn_pal(Moby *moby, f32 fparg0);

/* Updates the Swingshot each frame. Its hook follows the hero's target, flies out to it, pulls the hero along, and lets go when the swing ends (PAL build). */
void swingshot_update_pal(Moby *moby)
{
    FollowVars *swingshot_vars;
    u8 *hook_vars;
    f32 dist;
    f32 v1[4];
    f32 v2[4];

    if (g_hero.state.current == HERO_STATE_LOOK)
        stub_empty_8(0x1D, 1);
    swingshot_vars = moby->pvars;
    if (swingshot_vars == 0)
        return;
    /* The float at offset 4 of the hook's private data is the speed it travels at, in world
       units per frame. */
    hook_vars = 0;
    if (swingshot_vars->target == 0) {
        swingshot_vars->target = (u8 *)swingshot_hook_spawn_pal(moby, 0.96000004f);
        if (swingshot_vars->target == 0)
            goto have;
    }
    hook_vars = ((u8 **)swingshot_vars->target->pvars);
have:
    if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) && g_hero.state_timer >= 2) {
        hud_add_moby_marker(moby, 1.0f, 0xFF0000FF, 0, 0x24, 0.0f, -1, 90.0f, 4);
        if (g_hero.grapple_target_in_sight != 0 && g_hero.grapple_target != 0)
            hud_add_moby_marker(moby, 1.4f, 0xFFFF0000, g_hero.grapple_target->position, 0x24, 0.0f, -1, 90.0f, 4);
        else if (g_hero.swing_target != 0)
            hud_add_moby_marker(moby, 1.4f, 0xFFFF0000, g_hero.swing_target->position, 0x24, 0.0f, -1, 90.0f, 4);
    }

    switch (moby->state) {
    case 0:
    case 1:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 8);
            moby->state = 1;
        }
        if (swingshot_vars->target != 0) {
            u8 *hook;
            moby_transform_joint_to_world(moby, 0, swingshot_vars->target->position);
            hook = swingshot_vars->target;
            vec_copy(hook + 0xC0, moby->rot_rows);
            vec_copy(hook + 0xD0, moby->rot_rows[1]);
            vec_copy(hook + 0xE0, moby->rot_rows[2]);
        }
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SHOOT || (g_hero.state.control_mode == HERO_MODE_GRIND && g_hero.grind_hook_flying != 0)) {
            if (hook_vars != 0) {
                swingshot_vars->f20 = 0.28f;
                swingshot_vars->f1C = 1.0f;
                swingshot_vars->f18 = 0.0f;
                *(f32 *)(hook_vars + 4) = 0.96000004f;
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 8);
                PlayMobySound(0, 0, moby);
                moby->state = 2;
            }
        } else if (g_hero.state.current == HERO_STATE_PULL_SHOOT) {
            if (hook_vars != 0) {
                swingshot_vars->f20 = 0.28f;
                swingshot_vars->f1C = 1.0f;
                swingshot_vars->f18 = 0.0f;
                *(f32 *)(hook_vars + 4) = 0.96000004f;
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 8);
                PlayMobySound(0, 0, moby);
                moby->state = 0xF;
            }
        } else if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING) {
            if (hook_vars != 0) {
                f32 target_distance = fast_vec_dist(g_hero.swing_target_moby->position, swingshot_vars->target->position);
                int flight_frames = 6;
                if (g_hero.items[0].ready_frames <= 0x18)
                    flight_frames = 4;
                *(f32 *)(hook_vars + 4) = target_distance / (f32)flight_frames;
                swingshot_vars->f20 = 0.28f;
                swingshot_vars->f1C = 1.0f;
                swingshot_vars->f18 = 0.0f;
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 8);
                PlayMobySound(0, 0, moby);
                moby->state = 9;
            }
        }
        break;
    case 2:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, moby);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        FastVecSub(v1, g_hero.grapple_target->position, swingshot_vars->target->position);
        dist = *(f32 *)(hook_vars + 4);
        dist += FastVecLength(g_hero.motion.platform_carry);
        if (g_hero.state.control_mode == HERO_MODE_GRIND) {
            dist += g_hero.grind_speed;
        } else if ((g_hero.state.prev_control_mode == HERO_MODE_JUMP || g_hero.state.prev_control_mode == HERO_MODE_FALL) && g_hero.ground_distance > 2.0f) {
            dist = 0.96000004f;
        }
        qcopy(v2, g_hero.motion.pos);
        v2[2] += 0.5f;
        if (CollLine(v2, g_hero.grapple_target->position, 2, 0, 0) != 0) {
            if (g_hero.ground_distance > 0.5f) {
                stub_empty_8(6, 1);
            } else {
                stub_empty_8(0, 0);
                stub_empty_12(stub_empty(0), 0, 12.0f);
            }
            moby->state = 6;
        } else if (dist < fast_vec_dist(swingshot_vars->target->position, g_hero.grapple_target->position)) {
            vec_scale_to_length(v1, v1, dist);
            FastVecAdd(swingshot_vars->target->position, swingshot_vars->target->position, v1);
        } else {
            qcopy(swingshot_vars->target->position, g_hero.grapple_target->position);
            moby->state = 3;
        }
        break;
    case 3:
        PlayMobySound(1, 0, moby);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, moby);
        qcopy(swingshot_vars->target->position, g_hero.grapple_target->position);
        moby->state = 4;
        break;
    case 4:
        moby_transform_joint_to_world(moby, 0, v1);
        qcopy(v1, g_hero.motion.pos);
        v1[2] += 0.5f;
        if (CollLine(v1, g_hero.grapple_target->position, 2, 0, 0) != 0) {
            if (g_hero.air_frames != 0) {
                stub_empty_8(6, 1);
            } else {
                stub_empty_8(0, 1);
            }
            moby->state = 6;
        } else {
            if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
                anim_start_blended_pal(moby, 4, 0, 8);
            gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, moby);
            swingshot_vars->f20 = swingshot_vars->f20 * 0.88f;
            swingshot_vars->f18 = swingshot_vars->f18 + DEG(40);
            if (swingshot_vars->f20 < 0.16800001f) {
                g_hero.grind_hook_flying = 0;
                if (swingshot_vars->target != 0 && fast_vec_dist(swingshot_vars->target->position, g_hero.motion.pos) > 3.5f) {
                    if ((g_pad_state.held & g_hero.items[0].button_mask) == 0) {
                        g_hero.swingshot_released = 1;
                        stub_empty_8(0, 0);
                        stub_empty_12(stub_empty(0), 0, 12.0f);
                        moby->state = 6;
                    } else {
                        PlayMobySound(2, 0, moby);
                        if (g_hero.grapple_hangs != 0) {
                            stub_empty_8(0x25, 1);
                        } else {
                            stub_empty_8(0x24, 1);
                        }
                        moby->state = 5;
                    }
                } else {
                    stub_empty_8(0, 1);
                    moby->state = 6;
                }
            }
        }
        break;
    case 5:
        qcopy(swingshot_vars->target->position, g_hero.grapple_target->position);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        swingshot_vars->f20 = swingshot_vars->f20 * 0.88f;
        swingshot_vars->f18 = swingshot_vars->f18 + DEG(40);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, moby);
        if (g_hero.state.current != HERO_STATE_GRAPPLE_PULL && g_hero.state.current != HERO_STATE_GRAPPLE_HANG)
            moby->state = 6;
        break;
    case 6:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, moby);
        *(f32 *)(hook_vars + 4) = 1.6000001f;
        moby->state = 7;
        break;
    case 7:
        moby_transform_joint_to_world(moby, 0, v2);
        FastVecSub(v1, v2, swingshot_vars->target->position);
        dist = *(f32 *)(hook_vars + 4);
        dist += FastVecLength(g_hero.motion.platform_carry);
        if (dist < fast_vec_dist(swingshot_vars->target->position, v2)) {
            vec_scale_to_length(v1, v1, dist);
            FastVecAdd(swingshot_vars->target->position, swingshot_vars->target->position, v1);
            gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        } else {
            qcopy(swingshot_vars->target->position, v2);
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 8);
            moby->state = 1;
        }
        break;
    case 9:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        FastVecSub(v1, g_hero.swing_target_moby->position, swingshot_vars->target->position);
        if (*(f32 *)(hook_vars + 4) < FastVecLength(v1)) {
            vec_scale_to_length(v1, v1, *(f32 *)(hook_vars + 4));
            FastVecAdd(swingshot_vars->target->position, swingshot_vars->target->position, v1);
        } else {
            qcopy(swingshot_vars->target->position, g_hero.swing_target_moby->position);
            moby->state = 0xB;
            PlayMobySound(1, 0, moby);
        }
        break;
    case 10:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, moby);
        moby->state = 0xB;
        break;
    case 11:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        swingshot_vars->f20 = swingshot_vars->f20 * 0.27999997f;
        swingshot_vars->f18 = swingshot_vars->f18 + DEG(40);
        if (swingshot_vars->f20 < 0.16800001f) {
            g_hero.swing_hooked = 1;
            moby->state = 0xC;
        }
        break;
    case 12:
        if (g_hero.swing_target_moby != 0)
            qcopy(swingshot_vars->target->position, g_hero.swing_target_moby->position);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        swingshot_vars->f20 = swingshot_vars->f20 * 0.27999997f;
        swingshot_vars->f18 = swingshot_vars->f18 + DEG(40);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        if (g_hero.state.current != HERO_STATE_GRAPPLE_SWING)
            moby->state = 0xD;
        break;
    case 13:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        *(f32 *)(hook_vars + 4) = 1.6000001f;
        moby->state = 0xE;
        break;
    case 14:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        moby_transform_joint_to_world(moby, 0, v2);
        FastVecSub(v1, v2, swingshot_vars->target->position);
        if (*(f32 *)(hook_vars + 4) < fast_vec_dist(swingshot_vars->target->position, v2)) {
            vec_scale_to_length(v1, v1, *(f32 *)(hook_vars + 4));
            FastVecAdd(swingshot_vars->target->position, swingshot_vars->target->position, v1);
            gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        } else {
            qcopy(swingshot_vars->target->position, v2);
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 8);
            moby->state = 1;
        }
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING && hook_vars != 0) {
            *(f32 *)(hook_vars + 4) = fast_vec_dist(g_hero.swing_target_moby->position, swingshot_vars->target->position) * 0.1f;
            swingshot_vars->f1C = 1.0f;
            swingshot_vars->f20 = 0.0f;
            swingshot_vars->f18 = 0.0f;
            if (moby->next_seq != 3)
                anim_start_blended_pal(moby, 3, 0, 8);
            moby->state = 9;
        }
        break;
    case 15:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        qcopy(v1, g_hero.motion.pos);
        v1[2] += 0.5f;
        if (CollLine(v1, g_hero.pull_target->position, 2, 0, 0) != 0) {
            if (g_hero.ground_distance > 0.5f) {
                stub_empty_8(6, 1);
            } else {
                stub_empty_8(0, 0);
                stub_empty_12(stub_empty(0), 0, 12.0f);
            }
            moby->state = 0x13;
        } else {
            FastVecSub(v2, g_hero.pull_target->position, swingshot_vars->target->position);
            if (*(f32 *)(hook_vars + 4) < FastVecLength(v2)) {
                vec_scale_to_length(v2, v2, *(f32 *)(hook_vars + 4));
                FastVecAdd(swingshot_vars->target->position, swingshot_vars->target->position, v2);
            } else {
                qcopy(swingshot_vars->target->position, g_hero.pull_target->position);
                moby->state = 0x11;
                PlayMobySound(1, 0, moby);
            }
        }
        break;
    case 16:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, moby);
        moby->state = 0x11;
        break;
    case 17:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        swingshot_vars->f20 = swingshot_vars->f20 * 0.27999997f;
        swingshot_vars->f18 = swingshot_vars->f18 + DEG(40);
        if (swingshot_vars->f20 < 0.16800001f) {
            g_hero.pull_hook_landed = 1;
            moby->state = 0x12;
        }
        break;
    case 18:
        if (g_hero.pull_target != 0)
            qcopy(swingshot_vars->target->position, g_hero.pull_target->position);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        swingshot_vars->f20 = swingshot_vars->f20 * 0.27999997f;
        swingshot_vars->f18 = swingshot_vars->f18 + DEG(40);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        if (g_hero.state.control_mode != HERO_MODE_PULL)
            moby->state = 0x13;
        break;
    case 19:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        *(f32 *)(hook_vars + 4) = 1.6000001f;
        moby->state = 0x14;
        break;
    case 20:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        moby_transform_joint_to_world(moby, 0, v2);
        FastVecSub(v1, v2, swingshot_vars->target->position);
        if (*(f32 *)(hook_vars + 4) < fast_vec_dist(swingshot_vars->target->position, v2)) {
            vec_scale_to_length(v1, v1, *(f32 *)(hook_vars + 4));
            FastVecAdd(swingshot_vars->target->position, swingshot_vars->target->position, v1);
            gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        } else {
            qcopy(swingshot_vars->target->position, v2);
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 8);
            moby->state = 1;
        }
        if (g_hero.state.control_mode == HERO_MODE_PULL && hook_vars != 0) {
            *(f32 *)(hook_vars + 4) = fast_vec_dist(g_hero.pull_target->position, swingshot_vars->target->position) * 0.1f;
            swingshot_vars->f1C = 1.0f;
            swingshot_vars->f20 = 0.0f;
            swingshot_vars->f18 = 0.0f;
            if (moby->next_seq != 3)
                anim_start_blended_pal(moby, 3, 0, 8);
            moby->state = 0xF;
        }
        break;
    case 21:
    default:
        break;
    }
}
