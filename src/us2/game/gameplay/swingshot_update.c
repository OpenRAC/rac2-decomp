#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* func_0030F7B0: follower state machine (22 states) chasing the hero's
 * targets at 0xAA4/0xAD4/0xB10.  -g gives the pre-div.s nop pair (line
 * label floor); the 5/7 divisor is a conditional move after the call. */


typedef struct {
    u8 pad0[0x14];
    u8 *hook;
    f32 wave_phase;
    f32 f1C;
    f32 wave_amplitude;
} FollowVars;

extern u32 g_pad_pressed_flags;

extern unsigned int stub_empty(int);
extern unsigned int stub_empty_8(int, int);
extern void stub_empty_12(int, int, float);
extern void hud_add_moby_marker(void *, float, u32, void *, int, float, int, float, int);
extern int CollLine(void *, void *, int, void *, void *);
extern void gfx_register_world_draw_callback(void (*)(char *), char *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern float fast_vec_dist(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void anim_start_blended(void *, int, int, int);
extern int PlayMobySound(int, int, char *);
extern s32 swingshot_hook_spawn(s32 arg0, f32 fparg0);
extern void gfx_draw_wavy_link_strip(char *);


/* Updates the Swingshot each frame. Its hook follows the hero's target, flies out to it, pulls the hero along, and lets go when the swing ends. */
void swingshot_update_us2(Moby *moby)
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
    if (swingshot_vars->hook == 0) {
        swingshot_vars->hook = (u8 *)swingshot_hook_spawn((s32)moby, 0.8000001f);
        if (swingshot_vars->hook == 0)
            goto have;
    }
    hook_vars = *(u8 **)(swingshot_vars->hook + 0x68);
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
                anim_start_blended(moby, 1, 0, 10);
            moby->state = 1;
        }
        if (swingshot_vars->hook != 0) {
            u8 *hook;
            moby_transform_joint_to_world(moby, 0, swingshot_vars->hook + 0x10);
            hook = swingshot_vars->hook;
            *(VecQuad *)(hook + 0xC0) = *(VecQuad *)moby->rot_rows;
            *(VecQuad *)(hook + 0xD0) = *(VecQuad *)moby->rot_rows[1];
            *(VecQuad *)(hook + 0xE0) = *(VecQuad *)moby->rot_rows[2];
        }
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SHOOT || (g_hero.state.control_mode == HERO_MODE_GRIND && g_hero.grind_hook_flying != 0)) {
            if (hook_vars != 0) {
                swingshot_vars->wave_amplitude = 0.28f;
                swingshot_vars->f1C = 1.0f;
                swingshot_vars->wave_phase = 0.0f;
                *(f32 *)(hook_vars + 4) = 0.8000001f;
                if (moby->next_seq != 3)
                    anim_start_blended(moby, 3, 0, 10);
                PlayMobySound(0, 0, (char *)moby);
                moby->state = 2;
            }
        } else if (g_hero.state.current == HERO_STATE_PULL_SHOOT) {
            if (hook_vars != 0) {
                swingshot_vars->wave_amplitude = 0.28f;
                swingshot_vars->f1C = 1.0f;
                swingshot_vars->wave_phase = 0.0f;
                *(f32 *)(hook_vars + 4) = 0.8000001f;
                if (moby->next_seq != 3)
                    anim_start_blended(moby, 3, 0, 10);
                PlayMobySound(0, 0, (char *)moby);
                moby->state = 0xF;
            }
        } else if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING) {
            if (hook_vars != 0) {
                f32 target_distance = fast_vec_dist(g_hero.swing_target_moby->position, swingshot_vars->hook + 0x10);
                int flight_frames = 7;
                if (g_hero.items[0].ready_frames <= 0x1D)
                    flight_frames = 5;
                *(f32 *)(hook_vars + 4) = target_distance / (f32)flight_frames;
                swingshot_vars->wave_amplitude = 0.28f;
                swingshot_vars->f1C = 1.0f;
                swingshot_vars->wave_phase = 0.0f;
                if (moby->next_seq != 3)
                    anim_start_blended(moby, 3, 0, 10);
                PlayMobySound(0, 0, (char *)moby);
                moby->state = 9;
            }
        }
        break;
    case 2:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        FastVecSub(v1, g_hero.grapple_target->position, swingshot_vars->hook + 0x10);
        dist = *(f32 *)(hook_vars + 4);
        dist += FastVecLength(g_hero.motion.platform_carry);
        if (g_hero.state.control_mode == HERO_MODE_GRIND) {
            dist += g_hero.grind_speed;
        } else if ((g_hero.state.prev_control_mode == HERO_MODE_JUMP || g_hero.state.prev_control_mode == HERO_MODE_FALL) && g_hero.ground_distance > 2.0f) {
            dist = 0.8000001f;
        }
        qcopy(v2, g_hero.motion.pos);
        v2[2] += 0.5f;
        if (CollLine(v2, g_hero.grapple_target->position, 2, 0, 0) != 0) {
            if (g_hero.ground_distance > 0.5f) {
                stub_empty_8(6, 1);
            } else {
                stub_empty_8(0, 0);
                stub_empty_12(stub_empty(0), 0, 14.0f);
            }
            moby->state = 6;
        } else if (dist < fast_vec_dist(swingshot_vars->hook + 0x10, g_hero.grapple_target->position)) {
            vec_scale_to_length(v1, v1, dist);
            FastVecAdd(swingshot_vars->hook + 0x10, swingshot_vars->hook + 0x10, v1);
        } else {
            qcopy(swingshot_vars->hook + 0x10, g_hero.grapple_target->position);
            moby->state = 3;
        }
        break;
    case 3:
        PlayMobySound(1, 0, (char *)moby);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        qcopy(swingshot_vars->hook + 0x10, g_hero.grapple_target->position);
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
                anim_start_blended(moby, 4, 0, 10);
            gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
            swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.9f;
            swingshot_vars->wave_phase = swingshot_vars->wave_phase + 0.6981318f;
            if (swingshot_vars->wave_amplitude < 0.16800001f) {
                g_hero.grind_hook_flying = 0;
                if (swingshot_vars->hook != 0 && fast_vec_dist(swingshot_vars->hook + 0x10, g_hero.motion.pos) > 3.5f) {
                    if ((g_pad_pressed_flags & g_hero.items[0].button_mask) == 0) {
                        g_hero.swingshot_released = 1;
                        stub_empty_8(0, 0);
                        stub_empty_12(stub_empty(0), 0, 14.0f);
                        moby->state = 6;
                    } else {
                        PlayMobySound(2, 0, (char *)moby);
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
        qcopy(swingshot_vars->hook + 0x10, g_hero.grapple_target->position);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.9f;
        swingshot_vars->wave_phase = swingshot_vars->wave_phase + 0.6981318f;
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        if (g_hero.state.current != HERO_STATE_GRAPPLE_PULL && g_hero.state.current != HERO_STATE_GRAPPLE_HANG)
            moby->state = 6;
        break;
    case 6:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        *(f32 *)(hook_vars + 4) = 1.3333334f;
        moby->state = 7;
        break;
    case 7:
        moby_transform_joint_to_world(moby, 0, v2);
        FastVecSub(v1, v2, swingshot_vars->hook + 0x10);
        dist = *(f32 *)(hook_vars + 4);
        dist += FastVecLength(g_hero.motion.platform_carry);
        if (dist < fast_vec_dist(swingshot_vars->hook + 0x10, v2)) {
            vec_scale_to_length(v1, v1, dist);
            FastVecAdd(swingshot_vars->hook + 0x10, swingshot_vars->hook + 0x10, v1);
            gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        } else {
            qcopy(swingshot_vars->hook + 0x10, v2);
            if (moby->next_seq != 1)
                anim_start_blended(moby, 1, 0, 10);
            moby->state = 1;
        }
        break;
    case 9:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        FastVecSub(v1, g_hero.swing_target_moby->position, swingshot_vars->hook + 0x10);
        if (*(f32 *)(hook_vars + 4) < FastVecLength(v1)) {
            vec_scale_to_length(v1, v1, *(f32 *)(hook_vars + 4));
            FastVecAdd(swingshot_vars->hook + 0x10, swingshot_vars->hook + 0x10, v1);
        } else {
            qcopy(swingshot_vars->hook + 0x10, g_hero.swing_target_moby->position);
            moby->state = 0xB;
            PlayMobySound(1, 0, (char *)moby);
        }
        break;
    case 10:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        moby->state = 0xB;
        break;
    case 11:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.39999998f;
        swingshot_vars->wave_phase = swingshot_vars->wave_phase + 0.6981318f;
        if (swingshot_vars->wave_amplitude < 0.16800001f) {
            g_hero.swing_hooked = 1;
            moby->state = 0xC;
        }
        break;
    case 12:
        if (g_hero.swing_target_moby != 0)
            qcopy(swingshot_vars->hook + 0x10, g_hero.swing_target_moby->position);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.39999998f;
        swingshot_vars->wave_phase = swingshot_vars->wave_phase + 0.6981318f;
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        if (g_hero.state.current != HERO_STATE_GRAPPLE_SWING)
            moby->state = 0xD;
        break;
    case 13:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        *(f32 *)(hook_vars + 4) = 1.3333334f;
        moby->state = 0xE;
        break;
    case 14:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        moby_transform_joint_to_world(moby, 0, v2);
        FastVecSub(v1, v2, swingshot_vars->hook + 0x10);
        if (*(f32 *)(hook_vars + 4) < fast_vec_dist(swingshot_vars->hook + 0x10, v2)) {
            vec_scale_to_length(v1, v1, *(f32 *)(hook_vars + 4));
            FastVecAdd(swingshot_vars->hook + 0x10, swingshot_vars->hook + 0x10, v1);
            gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        } else {
            qcopy(swingshot_vars->hook + 0x10, v2);
            if (moby->next_seq != 1)
                anim_start_blended(moby, 1, 0, 10);
            moby->state = 1;
        }
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING && hook_vars != 0) {
            *(f32 *)(hook_vars + 4) = fast_vec_dist(g_hero.swing_target_moby->position, swingshot_vars->hook + 0x10) * 0.1f;
            swingshot_vars->f1C = 1.0f;
            swingshot_vars->wave_amplitude = 0.0f;
            swingshot_vars->wave_phase = 0.0f;
            if (moby->next_seq != 3)
                anim_start_blended(moby, 3, 0, 10);
            moby->state = 9;
        }
        break;
    case 15:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        qcopy(v1, g_hero.motion.pos);
        v1[2] += 0.5f;
        if (CollLine(v1, g_hero.pull_target->position, 2, 0, 0) != 0) {
            if (g_hero.ground_distance > 0.5f) {
                stub_empty_8(6, 1);
            } else {
                stub_empty_8(0, 0);
                stub_empty_12(stub_empty(0), 0, 14.0f);
            }
            moby->state = 0x13;
        } else {
            FastVecSub(v2, g_hero.pull_target->position, swingshot_vars->hook + 0x10);
            if (*(f32 *)(hook_vars + 4) < FastVecLength(v2)) {
                vec_scale_to_length(v2, v2, *(f32 *)(hook_vars + 4));
                FastVecAdd(swingshot_vars->hook + 0x10, swingshot_vars->hook + 0x10, v2);
            } else {
                qcopy(swingshot_vars->hook + 0x10, g_hero.pull_target->position);
                moby->state = 0x11;
                PlayMobySound(1, 0, (char *)moby);
            }
        }
        break;
    case 16:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        moby->state = 0x11;
        break;
    case 17:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.39999998f;
        swingshot_vars->wave_phase = swingshot_vars->wave_phase + 0.6981318f;
        if (swingshot_vars->wave_amplitude < 0.16800001f) {
            g_hero.pull_hook_landed = 1;
            moby->state = 0x12;
        }
        break;
    case 18:
        if (g_hero.pull_target != 0)
            qcopy(swingshot_vars->hook + 0x10, g_hero.pull_target->position);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.39999998f;
        swingshot_vars->wave_phase = swingshot_vars->wave_phase + 0.6981318f;
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        if (g_hero.state.control_mode != HERO_MODE_PULL)
            moby->state = 0x13;
        break;
    case 19:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        *(f32 *)(hook_vars + 4) = 1.3333334f;
        moby->state = 0x14;
        break;
    case 20:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        moby_transform_joint_to_world(moby, 0, v2);
        FastVecSub(v1, v2, swingshot_vars->hook + 0x10);
        if (*(f32 *)(hook_vars + 4) < fast_vec_dist(swingshot_vars->hook + 0x10, v2)) {
            vec_scale_to_length(v1, v1, *(f32 *)(hook_vars + 4));
            FastVecAdd(swingshot_vars->hook + 0x10, swingshot_vars->hook + 0x10, v1);
            gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        } else {
            qcopy(swingshot_vars->hook + 0x10, v2);
            if (moby->next_seq != 1)
                anim_start_blended(moby, 1, 0, 10);
            moby->state = 1;
        }
        if (g_hero.state.control_mode == HERO_MODE_PULL && hook_vars != 0) {
            *(f32 *)(hook_vars + 4) = fast_vec_dist(g_hero.pull_target->position, swingshot_vars->hook + 0x10) * 0.1f;
            swingshot_vars->f1C = 1.0f;
            swingshot_vars->wave_amplitude = 0.0f;
            swingshot_vars->wave_phase = 0.0f;
            if (moby->next_seq != 3)
                anim_start_blended(moby, 3, 0, 10);
            moby->state = 0xF;
        }
        break;
    case 21:
    default:
        break;
    }
}
