#include "common.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/ui.h"

#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "pvars/swingshot.h"
#include "pvars/swingshot_hook.h"

extern unsigned int hero_set_move_state_l22_pal(int, int);
extern void set_hero_animation_pal(int, int, float);
extern void hud_add_moby_marker(void *, float, u32, void *, int, float, int, float, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern s32 swingshot_hook_spawn_pal(Moby *moby, f32 fparg0);
extern void DrawWavyLinkStrip(char *);

/* Updates the Swingshot each frame, as swingshot_update does. The two levels in orbit have a copy of their own. (PAL build) */
void swingshot_update_l22_pal(Moby *moby)
{
    SwingshotVars *swingshot_vars;
    SwingshotHookVars *hook_vars;
    f32 dist;
    f32 link_vec[4];
    f32 probe_pos[4];

    if (g_hero.state.current == HERO_STATE_LOOK)
        hero_set_move_state_l22_pal(HERO_STATE_LOOK_WITH_WEAPON, 1);
    swingshot_vars = moby->pvars;
    if (swingshot_vars == 0)
        return;
    hook_vars = 0;
    if (swingshot_vars->hook == 0) {
        swingshot_vars->hook = (Moby *)swingshot_hook_spawn_pal(moby, 0.96000004f);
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
                anim_start_blended_pal(moby, 1, 0, 8);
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
                hook_vars->speed = 0.96000004f;
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 8);
                PlayMobySound(0, 0, moby);
                moby->state = SWINGSHOT_GRAPPLE_FLY;
            }
        } else if (g_hero.state.current == HERO_STATE_PULL_SHOOT) {
            if (hook_vars != 0) {
                swingshot_vars->wave_amplitude = 0.28f;
                swingshot_vars->unk_1C = 1.0f;
                swingshot_vars->wave_phase = 0.0f;
                hook_vars->speed = 0.96000004f;
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 8);
                PlayMobySound(0, 0, moby);
                moby->state = SWINGSHOT_PULL_FLY;
            }
        } else if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING) {
            if (hook_vars != 0) {
                f32 hook_dist = fast_vec_dist(g_hero.swing_target_moby->position, swingshot_vars->hook->position);
                int divisor = 6;
                if (g_hero.items[0].ready_frames <= 0x18)
                    divisor = 4;
                hook_vars->speed = hook_dist / (f32)divisor;
                swingshot_vars->wave_amplitude = 0.28f;
                swingshot_vars->unk_1C = 1.0f;
                swingshot_vars->wave_phase = 0.0f;
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 8);
                PlayMobySound(0, 0, moby);
                moby->state = SWINGSHOT_SWING_FLY;
            }
        }
        break;
    case SWINGSHOT_GRAPPLE_FLY:
        gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        FastVecSub(link_vec, g_hero.grapple_target->position, swingshot_vars->hook->position);
        dist = hook_vars->speed;
        dist += FastVecLength(g_hero.motion.platform_carry);
        if (g_hero.state.control_mode == HERO_MODE_GRIND) {
            dist += g_hero.grind_speed;
        } else if ((g_hero.state.prev_control_mode == HERO_MODE_JUMP || g_hero.state.prev_control_mode == HERO_MODE_FALL) && g_hero.ground_distance > 2.0f) {
            dist = 0.96000004f;
        }
        qcopy(probe_pos, g_hero.motion.pos);
        probe_pos[2] += 0.5f;
        if (CollLine(probe_pos, g_hero.grapple_target->position, 2, 0, 0) != 0) {
            if (g_hero.ground_distance > 0.5f) {
                hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
            } else {
                hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0);
                set_hero_animation_pal(hero_get_idle_anim_l22(0), 0, 12.0f);
            }
            moby->state = SWINGSHOT_GRAPPLE_LET_GO;
        } else if (dist < fast_vec_dist(swingshot_vars->hook->position, g_hero.grapple_target->position)) {
            vec_scale_to_length(link_vec, link_vec, dist);
            FastVecAdd(swingshot_vars->hook->position, swingshot_vars->hook->position, link_vec);
        } else {
            qcopy(swingshot_vars->hook->position, g_hero.grapple_target->position);
            moby->state = SWINGSHOT_GRAPPLE_HIT;
        }
        break;
    case SWINGSHOT_GRAPPLE_HIT:
        PlayMobySound(1, 0, moby);
        gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        qcopy(swingshot_vars->hook->position, g_hero.grapple_target->position);
        moby->state = SWINGSHOT_GRAPPLE_TIGHTEN;
        break;
    case SWINGSHOT_GRAPPLE_TIGHTEN:
        moby_transform_joint_to_world(moby, 0, link_vec);
        qcopy(link_vec, g_hero.motion.pos);
        link_vec[2] += 0.5f;
        if (CollLine(link_vec, g_hero.grapple_target->position, 2, 0, 0) != 0) {
            if (g_hero.air_frames != 0) {
                hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
            } else {
                hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
            }
            moby->state = SWINGSHOT_GRAPPLE_LET_GO;
        } else {
            if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
                anim_start_blended_pal(moby, 4, 0, 8);
            gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
            swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.88f;
            swingshot_vars->wave_phase = swingshot_vars->wave_phase + 0.6981318f;
            if (swingshot_vars->wave_amplitude < 0.16800001f) {
                g_hero.grind_hook_flying = 0;
                if (swingshot_vars->hook != 0 && fast_vec_dist(swingshot_vars->hook->position, g_hero.motion.pos) > 3.5f) {
                    if ((g_pad_state.held & g_hero.items[0].button_mask) == 0) {
                        g_hero.swingshot_released = 1;
                        hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0);
                        set_hero_animation_pal(hero_get_idle_anim_l22(0), 0, 12.0f);
                        moby->state = SWINGSHOT_GRAPPLE_LET_GO;
                    } else {
                        PlayMobySound(2, 0, moby);
                        if (g_hero.grapple_hangs != 0) {
                            hero_set_move_state_l22_pal(HERO_STATE_GRAPPLE_HANG, 1);
                        } else {
                            hero_set_move_state_l22_pal(HERO_STATE_GRAPPLE_PULL, 1);
                        }
                        moby->state = SWINGSHOT_GRAPPLE_HOLD;
                    }
                } else {
                    hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
                    moby->state = SWINGSHOT_GRAPPLE_LET_GO;
                }
            }
        }
        break;
    case SWINGSHOT_GRAPPLE_HOLD:
        qcopy(swingshot_vars->hook->position, g_hero.grapple_target->position);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.88f;
        swingshot_vars->wave_phase = swingshot_vars->wave_phase + 0.6981318f;
        gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        if (g_hero.state.current != HERO_STATE_GRAPPLE_PULL && g_hero.state.current != HERO_STATE_GRAPPLE_HANG)
            moby->state = SWINGSHOT_GRAPPLE_LET_GO;
        break;
    case SWINGSHOT_GRAPPLE_LET_GO:
        gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        hook_vars->speed = 1.6000001f;
        moby->state = SWINGSHOT_GRAPPLE_RETURN;
        break;
    case SWINGSHOT_GRAPPLE_RETURN:
        moby_transform_joint_to_world(moby, 0, probe_pos);
        FastVecSub(link_vec, probe_pos, swingshot_vars->hook->position);
        dist = hook_vars->speed;
        dist += FastVecLength(g_hero.motion.platform_carry);
        if (dist < fast_vec_dist(swingshot_vars->hook->position, probe_pos)) {
            vec_scale_to_length(link_vec, link_vec, dist);
            FastVecAdd(swingshot_vars->hook->position, swingshot_vars->hook->position, link_vec);
            gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        } else {
            qcopy(swingshot_vars->hook->position, probe_pos);
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 8);
            moby->state = SWINGSHOT_READY;
        }
        break;
    case SWINGSHOT_SWING_FLY:
        gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        FastVecSub(link_vec, g_hero.swing_target_moby->position, swingshot_vars->hook->position);
        if (hook_vars->speed < FastVecLength(link_vec)) {
            vec_scale_to_length(link_vec, link_vec, hook_vars->speed);
            FastVecAdd(swingshot_vars->hook->position, swingshot_vars->hook->position, link_vec);
        } else {
            qcopy(swingshot_vars->hook->position, g_hero.swing_target_moby->position);
            moby->state = SWINGSHOT_SWING_TIGHTEN;
            PlayMobySound(1, 0, moby);
        }
        break;
    case SWINGSHOT_SWING_HIT:
        gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        moby->state = SWINGSHOT_SWING_TIGHTEN;
        break;
    case SWINGSHOT_SWING_TIGHTEN:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.27999997f;
        swingshot_vars->wave_phase = swingshot_vars->wave_phase + 0.6981318f;
        if (swingshot_vars->wave_amplitude < 0.16800001f) {
            g_hero.swing_hooked = 1;
            moby->state = SWINGSHOT_SWING_HOLD;
        }
        break;
    case SWINGSHOT_SWING_HOLD:
        if (g_hero.swing_target_moby != 0)
            qcopy(swingshot_vars->hook->position, g_hero.swing_target_moby->position);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.27999997f;
        swingshot_vars->wave_phase = swingshot_vars->wave_phase + 0.6981318f;
        gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        if (g_hero.state.current != HERO_STATE_GRAPPLE_SWING)
            moby->state = SWINGSHOT_SWING_LET_GO;
        break;
    case SWINGSHOT_SWING_LET_GO:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        hook_vars->speed = 1.6000001f;
        moby->state = SWINGSHOT_SWING_RETURN;
        break;
    case SWINGSHOT_SWING_RETURN:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        moby_transform_joint_to_world(moby, 0, probe_pos);
        FastVecSub(link_vec, probe_pos, swingshot_vars->hook->position);
        if (hook_vars->speed < fast_vec_dist(swingshot_vars->hook->position, probe_pos)) {
            vec_scale_to_length(link_vec, link_vec, hook_vars->speed);
            FastVecAdd(swingshot_vars->hook->position, swingshot_vars->hook->position, link_vec);
            gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        } else {
            qcopy(swingshot_vars->hook->position, probe_pos);
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 8);
            moby->state = SWINGSHOT_READY;
        }
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING && hook_vars != 0) {
            hook_vars->speed = fast_vec_dist(g_hero.swing_target_moby->position, swingshot_vars->hook->position) * 0.1f;
            swingshot_vars->unk_1C = 1.0f;
            swingshot_vars->wave_amplitude = 0.0f;
            swingshot_vars->wave_phase = 0.0f;
            if (moby->next_seq != 3)
                anim_start_blended_pal(moby, 3, 0, 8);
            moby->state = SWINGSHOT_SWING_FLY;
        }
        break;
    case SWINGSHOT_PULL_FLY:
        gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        qcopy(link_vec, g_hero.motion.pos);
        link_vec[2] += 0.5f;
        if (CollLine(link_vec, g_hero.pull_target->position, 2, 0, 0) != 0) {
            if (g_hero.ground_distance > 0.5f) {
                hero_set_move_state_l22_pal(HERO_STATE_FALL, 1);
            } else {
                hero_set_move_state_l22_pal(HERO_STATE_IDLE, 0);
                set_hero_animation_pal(hero_get_idle_anim_l22(0), 0, 12.0f);
            }
            moby->state = SWINGSHOT_PULL_LET_GO;
        } else {
            FastVecSub(probe_pos, g_hero.pull_target->position, swingshot_vars->hook->position);
            if (hook_vars->speed < FastVecLength(probe_pos)) {
                vec_scale_to_length(probe_pos, probe_pos, hook_vars->speed);
                FastVecAdd(swingshot_vars->hook->position, swingshot_vars->hook->position, probe_pos);
            } else {
                qcopy(swingshot_vars->hook->position, g_hero.pull_target->position);
                moby->state = SWINGSHOT_PULL_TIGHTEN;
                PlayMobySound(1, 0, moby);
            }
        }
        break;
    case SWINGSHOT_PULL_HIT:
        gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        moby->state = SWINGSHOT_PULL_TIGHTEN;
        break;
    case SWINGSHOT_PULL_TIGHTEN:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.27999997f;
        swingshot_vars->wave_phase = swingshot_vars->wave_phase + 0.6981318f;
        if (swingshot_vars->wave_amplitude < 0.16800001f) {
            g_hero.pull_hook_landed = 1;
            moby->state = SWINGSHOT_PULL_HOLD;
        }
        break;
    case SWINGSHOT_PULL_HOLD:
        if (g_hero.pull_target != 0)
            qcopy(swingshot_vars->hook->position, g_hero.pull_target->position);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        swingshot_vars->wave_amplitude = swingshot_vars->wave_amplitude * 0.27999997f;
        swingshot_vars->wave_phase = swingshot_vars->wave_phase + 0.6981318f;
        gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        if (g_hero.state.control_mode != HERO_MODE_PULL)
            moby->state = SWINGSHOT_PULL_LET_GO;
        break;
    case SWINGSHOT_PULL_LET_GO:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        hook_vars->speed = 1.6000001f;
        moby->state = SWINGSHOT_PULL_RETURN;
        break;
    case SWINGSHOT_PULL_RETURN:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        moby_transform_joint_to_world(moby, 0, probe_pos);
        FastVecSub(link_vec, probe_pos, swingshot_vars->hook->position);
        if (hook_vars->speed < fast_vec_dist(swingshot_vars->hook->position, probe_pos)) {
            vec_scale_to_length(link_vec, link_vec, hook_vars->speed);
            FastVecAdd(swingshot_vars->hook->position, swingshot_vars->hook->position, link_vec);
            gfx_add_draw_callback_first(DrawWavyLinkStrip, moby);
        } else {
            qcopy(swingshot_vars->hook->position, probe_pos);
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 8);
            moby->state = SWINGSHOT_READY;
        }
        if (g_hero.state.control_mode == HERO_MODE_PULL && hook_vars != 0) {
            hook_vars->speed = fast_vec_dist(g_hero.pull_target->position, swingshot_vars->hook->position) * 0.1f;
            swingshot_vars->unk_1C = 1.0f;
            swingshot_vars->wave_amplitude = 0.0f;
            swingshot_vars->wave_phase = 0.0f;
            if (moby->next_seq != 3)
                anim_start_blended_pal(moby, 3, 0, 8);
            moby->state = SWINGSHOT_PULL_FLY;
        }
        break;
    case SWINGSHOT_IDLE:
    default:
        break;
    }
}
