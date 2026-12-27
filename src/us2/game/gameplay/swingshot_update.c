#include "common.h"
#include "pvars/swingshot.h"
#include "pvars/swingshot_hook.h"
#include "units.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/moby.h"

/* swingshot_update: follower state machine (22 states) chasing the hero's
 * targets at 0xAA4/0xAD4/0xB10.  -g gives the pre-div.s nop pair (line
 * label floor); the 5/7 divisor is a conditional move after the call. */

extern unsigned int stub_empty(int);
extern void stub_empty_12(int, int, float);
extern void hud_add_moby_marker(void *, float, u32, void *, int, float, int, float, int);
extern void gfx_register_world_draw_callback(void (*)(char *), char *);

/* Updates the Swingshot each frame. Its hook follows the hero's target, flies out to it, pulls the hero along, and lets go when the swing ends. */
void swingshot_update_us2(Moby *moby)
{
    SwingshotVars *swingshot_vars;
    SwingshotHookVars *hook_vars;
    f32 dist;
    f32 v1[4];
    f32 v2[4];

    if (g_hero.state.current == HERO_STATE_LOOK)
        stub_empty_8(0x1D, 1);
    swingshot_vars = moby->pvars;
    if (swingshot_vars == 0)
        return;
    hook_vars = 0;
    if (swingshot_vars->hook == 0) {
        swingshot_vars->hook = (Moby *)swingshot_hook_spawn(moby, PER_SEC(48));
        if (swingshot_vars->hook == 0)
            goto have;
    }
    hook_vars = swingshot_vars->hook->pvars;
have:
    if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) && g_hero.state_timer >= 2) {
        hud_add_moby_marker(moby, 1.0f, 0xFF0000FF, 0, 0x24, 0.0f, -1, 90.0f, 4);
        if (g_hero.grapple_target_in_sight != 0 && g_hero.grapple_target != 0)
            hud_add_moby_marker(moby, 1.4f, 0xFFFF0000, g_hero.grapple_target->position, 0x24, 0.0f, -1, 90.0f, 4);
        else if (g_hero.swing_target != 0)
            hud_add_moby_marker(moby, 1.4f, 0xFFFF0000, g_hero.swing_target->position, 0x24, 0.0f, -1, 90.0f, 4);
    }

    switch (moby->state) {
    case SWINGSHOT_TAKE_OUT:
    case SWINGSHOT_READY:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 1)
                anim_start_blended(moby, 1, 0, 10);
            moby->state = SWINGSHOT_READY;
        }
        if (swingshot_vars->hook != 0) {
            Moby *hook;
            moby_transform_joint_to_world(moby, 0, swingshot_vars->hook->position);
            hook = swingshot_vars->hook;
            vec_copy(hook->rot_rows, moby->rot_rows);
            vec_copy(hook->rot_rows[1], moby->rot_rows[1]);
            vec_copy(hook->rot_rows[2], moby->rot_rows[2]);
        }
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SHOOT || (g_hero.state.control_mode == HERO_MODE_GRIND && g_hero.grind_hook_flying != 0)) {
            if (hook_vars != 0) {
                swingshot_vars->wave_amplitude = 0.28f;
                swingshot_vars->unk_1C = 1.0f;
                swingshot_vars->wave_phase = 0.0f;
                hook_vars->speed = 0.8000001f;
                if (moby->next_seq != 3)
                    anim_start_blended(moby, 3, 0, 10);
                PlayMobySound(0, 0, moby);
                moby->state = SWINGSHOT_GRAPPLE_FLY;
            }
        } else if (g_hero.state.current == HERO_STATE_PULL_SHOOT) {
            if (hook_vars != 0) {
                swingshot_vars->wave_amplitude = 0.28f;
                swingshot_vars->unk_1C = 1.0f;
                swingshot_vars->wave_phase = 0.0f;
                hook_vars->speed = 0.8000001f;
                if (moby->next_seq != 3)
                    anim_start_blended(moby, 3, 0, 10);
                PlayMobySound(0, 0, moby);
                moby->state = SWINGSHOT_PULL_FLY;
            }
        } else if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING) {
            if (hook_vars != 0) {
                f32 target_distance = fast_vec_dist(g_hero.swing_target_moby->position, swingshot_vars->hook->position);
                int flight_frames = 7;
                if (g_hero.items[0].ready_frames <= 0x1D)
                    flight_frames = 5;
                hook_vars->speed = target_distance / (f32)flight_frames;
                swingshot_vars->wave_amplitude = 0.28f;
                swingshot_vars->unk_1C = 1.0f;
                swingshot_vars->wave_phase = 0.0f;
                if (moby->next_seq != 3)
                    anim_start_blended(moby, 3, 0, 10);
                PlayMobySound(0, 0, moby);
                moby->state = SWINGSHOT_SWING_FLY;
            }
        }
        break;
    case SWINGSHOT_GRAPPLE_FLY:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, moby);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        FastVecSub(v1, g_hero.grapple_target->position, swingshot_vars->hook->position);
        dist = hook_vars->speed;
        dist += FastVecLength(g_hero.motion.platform_carry);
        if (g_hero.state.control_mode == HERO_MODE_GRIND) {
            dist += g_hero.grind_speed;
        } else if ((g_hero.state.prev_control_mode == HERO_MODE_JUMP || g_hero.state.prev_control_mode == HERO_MODE_FALL) && g_hero.ground_distance > 2.0f) {
            dist = PER_SEC(48);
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
            moby->state = SWINGSHOT_GRAPPLE_LET_GO;
        } else if (dist < fast_vec_dist(swingshot_vars->hook->position, g_hero.grapple_target->position)) {
            vec_scale_to_length(v1, v1, dist);
            FastVecAdd(swingshot_vars->hook->position, swingshot_vars->hook->position, v1);
        } else {
            qcopy(swingshot_vars->hook->position, g_hero.grapple_target->position);
            moby->state = SWINGSHOT_GRAPPLE_HIT;
        }
        break;
    case SWINGSHOT_GRAPPLE_HIT:
        PlayMobySound(1, 0, moby);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, moby);
        qcopy(swingshot_vars->hook->position, g_hero.grapple_target->position);
        moby->state = SWINGSHOT_GRAPPLE_TIGHTEN;
        break;
    case SWINGSHOT_GRAPPLE_TIGHTEN:
        moby_transform_joint_to_world(moby, 0, v1);
        qcopy(v1, g_hero.motion.pos);
        v1[2] += 0.5f;
        if (CollLine(v1, g_hero.grapple_target->position, 2, 0, 0) != 0) {
            if (g_hero.air_frames != 0) {
                stub_empty_8(6, 1);
            } else {
                stub_empty_8(0, 1);
            }
            moby->state = SWINGSHOT_GRAPPLE_LET_GO;
        } else {
            if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
                anim_start_blended(moby, 4, 0, 10);
            gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, moby);
            swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.9f;
            swingshot_vars->wave_phase = swingshot_vars->wave_phase + DEG(40);
            if (swingshot_vars->wave_amplitude < 0.16800001f) {
                g_hero.grind_hook_flying = 0;
                if (swingshot_vars->hook != 0 && fast_vec_dist(swingshot_vars->hook->position, g_hero.motion.pos) > 3.5f) {
                    if ((g_pad_state.held & g_hero.items[0].button_mask) == 0) {
                        g_hero.swingshot_released = 1;
                        stub_empty_8(0, 0);
                        stub_empty_12(stub_empty(0), 0, 14.0f);
                        moby->state = SWINGSHOT_GRAPPLE_LET_GO;
                    } else {
                        PlayMobySound(2, 0, moby);
                        if (g_hero.grapple_hangs != 0) {
                            stub_empty_8(0x25, 1);
                        } else {
                            stub_empty_8(0x24, 1);
                        }
                        moby->state = SWINGSHOT_GRAPPLE_HOLD;
                    }
                } else {
                    stub_empty_8(0, 1);
                    moby->state = SWINGSHOT_GRAPPLE_LET_GO;
                }
            }
        }
        break;
    case SWINGSHOT_GRAPPLE_HOLD:
        qcopy(swingshot_vars->hook->position, g_hero.grapple_target->position);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.9f;
        swingshot_vars->wave_phase = swingshot_vars->wave_phase + DEG(40);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, moby);
        if (g_hero.state.current != HERO_STATE_GRAPPLE_PULL && g_hero.state.current != HERO_STATE_GRAPPLE_HANG)
            moby->state = SWINGSHOT_GRAPPLE_LET_GO;
        break;
    case SWINGSHOT_GRAPPLE_LET_GO:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, moby);
        hook_vars->speed = 1.3333334f;
        moby->state = SWINGSHOT_GRAPPLE_RETURN;
        break;
    case SWINGSHOT_GRAPPLE_RETURN:
        moby_transform_joint_to_world(moby, 0, v2);
        FastVecSub(v1, v2, swingshot_vars->hook->position);
        dist = hook_vars->speed;
        dist += FastVecLength(g_hero.motion.platform_carry);
        if (dist < fast_vec_dist(swingshot_vars->hook->position, v2)) {
            vec_scale_to_length(v1, v1, dist);
            FastVecAdd(swingshot_vars->hook->position, swingshot_vars->hook->position, v1);
            gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        } else {
            qcopy(swingshot_vars->hook->position, v2);
            if (moby->next_seq != 1)
                anim_start_blended(moby, 1, 0, 10);
            moby->state = SWINGSHOT_READY;
        }
        break;
    case SWINGSHOT_SWING_FLY:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        FastVecSub(v1, g_hero.swing_target_moby->position, swingshot_vars->hook->position);
        if (hook_vars->speed < FastVecLength(v1)) {
            vec_scale_to_length(v1, v1, hook_vars->speed);
            FastVecAdd(swingshot_vars->hook->position, swingshot_vars->hook->position, v1);
        } else {
            qcopy(swingshot_vars->hook->position, g_hero.swing_target_moby->position);
            moby->state = SWINGSHOT_SWING_TIGHTEN;
            PlayMobySound(1, 0, moby);
        }
        break;
    case SWINGSHOT_SWING_HIT:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, moby);
        moby->state = SWINGSHOT_SWING_TIGHTEN;
        break;
    case SWINGSHOT_SWING_TIGHTEN:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.39999998f;
        swingshot_vars->wave_phase = swingshot_vars->wave_phase + DEG(40);
        if (swingshot_vars->wave_amplitude < 0.16800001f) {
            g_hero.swing_hooked = 1;
            moby->state = SWINGSHOT_SWING_HOLD;
        }
        break;
    case SWINGSHOT_SWING_HOLD:
        if (g_hero.swing_target_moby != 0)
            qcopy(swingshot_vars->hook->position, g_hero.swing_target_moby->position);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.39999998f;
        swingshot_vars->wave_phase = swingshot_vars->wave_phase + DEG(40);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        if (g_hero.state.current != HERO_STATE_GRAPPLE_SWING)
            moby->state = SWINGSHOT_SWING_LET_GO;
        break;
    case SWINGSHOT_SWING_LET_GO:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        hook_vars->speed = 1.3333334f;
        moby->state = SWINGSHOT_SWING_RETURN;
        break;
    case SWINGSHOT_SWING_RETURN:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        moby_transform_joint_to_world(moby, 0, v2);
        FastVecSub(v1, v2, swingshot_vars->hook->position);
        if (hook_vars->speed < fast_vec_dist(swingshot_vars->hook->position, v2)) {
            vec_scale_to_length(v1, v1, hook_vars->speed);
            FastVecAdd(swingshot_vars->hook->position, swingshot_vars->hook->position, v1);
            gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        } else {
            qcopy(swingshot_vars->hook->position, v2);
            if (moby->next_seq != 1)
                anim_start_blended(moby, 1, 0, 10);
            moby->state = SWINGSHOT_READY;
        }
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING && hook_vars != 0) {
            hook_vars->speed = fast_vec_dist(g_hero.swing_target_moby->position, swingshot_vars->hook->position) * 0.1f;
            swingshot_vars->unk_1C = 1.0f;
            swingshot_vars->wave_amplitude = 0.0f;
            swingshot_vars->wave_phase = 0.0f;
            if (moby->next_seq != 3)
                anim_start_blended(moby, 3, 0, 10);
            moby->state = SWINGSHOT_SWING_FLY;
        }
        break;
    case SWINGSHOT_PULL_FLY:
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
            moby->state = SWINGSHOT_PULL_LET_GO;
        } else {
            FastVecSub(v2, g_hero.pull_target->position, swingshot_vars->hook->position);
            if (hook_vars->speed < FastVecLength(v2)) {
                vec_scale_to_length(v2, v2, hook_vars->speed);
                FastVecAdd(swingshot_vars->hook->position, swingshot_vars->hook->position, v2);
            } else {
                qcopy(swingshot_vars->hook->position, g_hero.pull_target->position);
                moby->state = SWINGSHOT_PULL_TIGHTEN;
                PlayMobySound(1, 0, moby);
            }
        }
        break;
    case SWINGSHOT_PULL_HIT:
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, moby);
        moby->state = SWINGSHOT_PULL_TIGHTEN;
        break;
    case SWINGSHOT_PULL_TIGHTEN:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.39999998f;
        swingshot_vars->wave_phase = swingshot_vars->wave_phase + DEG(40);
        if (swingshot_vars->wave_amplitude < 0.16800001f) {
            g_hero.pull_hook_landed = 1;
            moby->state = SWINGSHOT_PULL_HOLD;
        }
        break;
    case SWINGSHOT_PULL_HOLD:
        if (g_hero.pull_target != 0)
            qcopy(swingshot_vars->hook->position, g_hero.pull_target->position);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.39999998f;
        swingshot_vars->wave_phase = swingshot_vars->wave_phase + DEG(40);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        if (g_hero.state.control_mode != HERO_MODE_PULL)
            moby->state = SWINGSHOT_PULL_LET_GO;
        break;
    case SWINGSHOT_PULL_LET_GO:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        hook_vars->speed = 1.3333334f;
        moby->state = SWINGSHOT_PULL_RETURN;
        break;
    case SWINGSHOT_PULL_RETURN:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended(moby, 4, 0, 10);
        moby_transform_joint_to_world(moby, 0, v2);
        FastVecSub(v1, v2, swingshot_vars->hook->position);
        if (hook_vars->speed < fast_vec_dist(swingshot_vars->hook->position, v2)) {
            vec_scale_to_length(v1, v1, hook_vars->speed);
            FastVecAdd(swingshot_vars->hook->position, swingshot_vars->hook->position, v1);
            gfx_register_world_draw_callback(gfx_draw_wavy_link_strip, (char *)moby);
        } else {
            qcopy(swingshot_vars->hook->position, v2);
            if (moby->next_seq != 1)
                anim_start_blended(moby, 1, 0, 10);
            moby->state = SWINGSHOT_READY;
        }
        if (g_hero.state.control_mode == HERO_MODE_PULL && hook_vars != 0) {
            hook_vars->speed = fast_vec_dist(g_hero.pull_target->position, swingshot_vars->hook->position) * 0.1f;
            swingshot_vars->unk_1C = 1.0f;
            swingshot_vars->wave_amplitude = 0.0f;
            swingshot_vars->wave_phase = 0.0f;
            if (moby->next_seq != 3)
                anim_start_blended(moby, 3, 0, 10);
            moby->state = SWINGSHOT_PULL_FLY;
        }
        break;
    case SWINGSHOT_IDLE:
    default:
        break;
    }
}
