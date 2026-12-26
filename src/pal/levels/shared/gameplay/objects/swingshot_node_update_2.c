#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
typedef struct {
    u8 pad0[0x14];
    u8 *target;
    f32 f18;
    f32 f1C;
    f32 f20;
} FollowVars;
extern u32 g_pad_pressed_flags;
extern unsigned int shop_get_entry_for_state(int);
extern unsigned int hero_l22_set_move_state_pal(int, int);
extern void set_hero_animation_pal(int, int, float);
extern void hud_add_moby_marker(void *, float, u32, void *, int, float, int, float, int);
extern int CollLine(void *, void *, int, void *, void *);
extern void gfx_add_draw_callback_first(void (*)(char *), char *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern float fast_vec_dist(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void anim_start_blended_pal(void *, int, int, int);
extern int PlayMobySound(int, int, char *);
extern s32 swingshot_hook_spawn_pal(s32 arg0, f32 fparg0);
extern void DrawWavyLinkStrip(char *);

/* Updates a swingshot target moby: spawns its hook, shows the hero's markers on it and steps its
   state machine as the hero fires, swings and releases the hook. (PAL: 50 Hz timings) */
void swingshot_l22_node_update_pal(Moby *moby)
{
    FollowVars *data;
    u8 *vars;
    f32 dist;
    f32 link_vec[4];
    f32 probe_pos[4];

    if (g_hero.state.current == HERO_STATE_LOOK)
        hero_l22_set_move_state_pal(HERO_STATE_LOOK_WITH_WEAPON, 1);
    data = moby->pvars;
    if (data == 0)
        return;
    vars = 0;
    if (data->target == 0) {
        data->target = (u8 *)swingshot_hook_spawn_pal((s32)moby, 0.96000004f);
        if (data->target == 0)
            goto have;
    }
    vars = *(u8 **)(data->target + 0x68);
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
        if (data->target != 0) {
            u8 *hook;
            moby_transform_joint_to_world(moby, 0, data->target + 0x10);
            hook = data->target;
            *(VecQuad *)(hook + 0xC0) = *(VecQuad *)moby->rot_rows;
            *(VecQuad *)(hook + 0xD0) = *(VecQuad *)moby->rot_rows[1];
            *(VecQuad *)(hook + 0xE0) = *(VecQuad *)moby->rot_rows[2];
        }
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SHOOT || (g_hero.state.control_mode == HERO_MODE_GRIND && g_hero.grind_hook_flying != 0)) {
            if (vars != 0) {
                data->f20 = 0.28f;
                data->f1C = 1.0f;
                data->f18 = 0.0f;
                *(f32 *)(vars + 4) = 0.96000004f;
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 8);
                PlayMobySound(0, 0, (char *)moby);
                moby->state = 2;
            }
        } else if (g_hero.state.current == HERO_STATE_PULL_SHOOT) {
            if (vars != 0) {
                data->f20 = 0.28f;
                data->f1C = 1.0f;
                data->f18 = 0.0f;
                *(f32 *)(vars + 4) = 0.96000004f;
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 8);
                PlayMobySound(0, 0, (char *)moby);
                moby->state = 0xF;
            }
        } else if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING) {
            if (vars != 0) {
                f32 hook_dist = fast_vec_dist(g_hero.swing_target_moby->position, data->target + 0x10);
                int divisor = 6;
                if (g_hero.items[0].ready_frames <= 0x18)
                    divisor = 4;
                *(f32 *)(vars + 4) = hook_dist / (f32)divisor;
                data->f20 = 0.28f;
                data->f1C = 1.0f;
                data->f18 = 0.0f;
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 8);
                PlayMobySound(0, 0, (char *)moby);
                moby->state = 9;
            }
        }
        break;
    case 2:
        gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        FastVecSub(link_vec, g_hero.grapple_target->position, data->target + 0x10);
        dist = *(f32 *)(vars + 4);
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
                hero_l22_set_move_state_pal(HERO_STATE_FALL, 1);
            } else {
                hero_l22_set_move_state_pal(HERO_STATE_IDLE, 0);
                set_hero_animation_pal(shop_get_entry_for_state(0), 0, 12.0f);
            }
            moby->state = 6;
        } else if (dist < fast_vec_dist(data->target + 0x10, g_hero.grapple_target->position)) {
            vec_scale_to_length(link_vec, link_vec, dist);
            FastVecAdd(data->target + 0x10, data->target + 0x10, link_vec);
        } else {
            qcopy(data->target + 0x10, g_hero.grapple_target->position);
            moby->state = 3;
        }
        break;
    case 3:
        PlayMobySound(1, 0, (char *)moby);
        gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        qcopy(data->target + 0x10, g_hero.grapple_target->position);
        moby->state = 4;
        break;
    case 4:
        moby_transform_joint_to_world(moby, 0, link_vec);
        qcopy(link_vec, g_hero.motion.pos);
        link_vec[2] += 0.5f;
        if (CollLine(link_vec, g_hero.grapple_target->position, 2, 0, 0) != 0) {
            if (g_hero.air_frames != 0) {
                hero_l22_set_move_state_pal(HERO_STATE_FALL, 1);
            } else {
                hero_l22_set_move_state_pal(HERO_STATE_IDLE, 1);
            }
            moby->state = 6;
        } else {
            if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
                anim_start_blended_pal(moby, 4, 0, 8);
            gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
            data->f20 = data->f20 * 0.88f;
            data->f18 = data->f18 + 0.6981318f;
            if (data->f20 < 0.16800001f) {
                g_hero.grind_hook_flying = 0;
                if (data->target != 0 && fast_vec_dist(data->target + 0x10, g_hero.motion.pos) > 3.5f) {
                    if ((g_pad_pressed_flags & g_hero.items[0].button_mask) == 0) {
                        g_hero.swingshot_released = 1;
                        hero_l22_set_move_state_pal(HERO_STATE_IDLE, 0);
                        set_hero_animation_pal(shop_get_entry_for_state(0), 0, 12.0f);
                        moby->state = 6;
                    } else {
                        PlayMobySound(2, 0, (char *)moby);
                        if (g_hero.grapple_hangs != 0) {
                            hero_l22_set_move_state_pal(HERO_STATE_GRAPPLE_HANG, 1);
                        } else {
                            hero_l22_set_move_state_pal(HERO_STATE_GRAPPLE_PULL, 1);
                        }
                        moby->state = 5;
                    }
                } else {
                    hero_l22_set_move_state_pal(HERO_STATE_IDLE, 1);
                    moby->state = 6;
                }
            }
        }
        break;
    case 5:
        qcopy(data->target + 0x10, g_hero.grapple_target->position);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        data->f20 = data->f20 * 0.88f;
        data->f18 = data->f18 + 0.6981318f;
        gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        if (g_hero.state.current != HERO_STATE_GRAPPLE_PULL && g_hero.state.current != HERO_STATE_GRAPPLE_HANG)
            moby->state = 6;
        break;
    case 6:
        gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        *(f32 *)(vars + 4) = 1.6000001f;
        moby->state = 7;
        break;
    case 7:
        moby_transform_joint_to_world(moby, 0, probe_pos);
        FastVecSub(link_vec, probe_pos, data->target + 0x10);
        dist = *(f32 *)(vars + 4);
        dist += FastVecLength(g_hero.motion.platform_carry);
        if (dist < fast_vec_dist(data->target + 0x10, probe_pos)) {
            vec_scale_to_length(link_vec, link_vec, dist);
            FastVecAdd(data->target + 0x10, data->target + 0x10, link_vec);
            gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        } else {
            qcopy(data->target + 0x10, probe_pos);
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 8);
            moby->state = 1;
        }
        break;
    case 9:
        gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        FastVecSub(link_vec, g_hero.swing_target_moby->position, data->target + 0x10);
        if (*(f32 *)(vars + 4) < FastVecLength(link_vec)) {
            vec_scale_to_length(link_vec, link_vec, *(f32 *)(vars + 4));
            FastVecAdd(data->target + 0x10, data->target + 0x10, link_vec);
        } else {
            qcopy(data->target + 0x10, g_hero.swing_target_moby->position);
            moby->state = 0xB;
            PlayMobySound(1, 0, (char *)moby);
        }
        break;
    case 10:
        gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        moby->state = 0xB;
        break;
    case 11:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        data->f20 = data->f20 * 0.27999997f;
        data->f18 = data->f18 + 0.6981318f;
        if (data->f20 < 0.16800001f) {
            g_hero.swing_hooked = 1;
            moby->state = 0xC;
        }
        break;
    case 12:
        if (g_hero.swing_target_moby != 0)
            qcopy(data->target + 0x10, g_hero.swing_target_moby->position);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        data->f20 = data->f20 * 0.27999997f;
        data->f18 = data->f18 + 0.6981318f;
        gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        if (g_hero.state.current != HERO_STATE_GRAPPLE_SWING)
            moby->state = 0xD;
        break;
    case 13:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        *(f32 *)(vars + 4) = 1.6000001f;
        moby->state = 0xE;
        break;
    case 14:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        moby_transform_joint_to_world(moby, 0, probe_pos);
        FastVecSub(link_vec, probe_pos, data->target + 0x10);
        if (*(f32 *)(vars + 4) < fast_vec_dist(data->target + 0x10, probe_pos)) {
            vec_scale_to_length(link_vec, link_vec, *(f32 *)(vars + 4));
            FastVecAdd(data->target + 0x10, data->target + 0x10, link_vec);
            gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        } else {
            qcopy(data->target + 0x10, probe_pos);
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 8);
            moby->state = 1;
        }
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING && vars != 0) {
            *(f32 *)(vars + 4) = fast_vec_dist(g_hero.swing_target_moby->position, data->target + 0x10) * 0.1f;
            data->f1C = 1.0f;
            data->f20 = 0.0f;
            data->f18 = 0.0f;
            if (moby->next_seq != 3)
                anim_start_blended_pal(moby, 3, 0, 8);
            moby->state = 9;
        }
        break;
    case 15:
        gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        qcopy(link_vec, g_hero.motion.pos);
        link_vec[2] += 0.5f;
        if (CollLine(link_vec, g_hero.pull_target->position, 2, 0, 0) != 0) {
            if (g_hero.ground_distance > 0.5f) {
                hero_l22_set_move_state_pal(HERO_STATE_FALL, 1);
            } else {
                hero_l22_set_move_state_pal(HERO_STATE_IDLE, 0);
                set_hero_animation_pal(shop_get_entry_for_state(0), 0, 12.0f);
            }
            moby->state = 0x13;
        } else {
            FastVecSub(probe_pos, g_hero.pull_target->position, data->target + 0x10);
            if (*(f32 *)(vars + 4) < FastVecLength(probe_pos)) {
                vec_scale_to_length(probe_pos, probe_pos, *(f32 *)(vars + 4));
                FastVecAdd(data->target + 0x10, data->target + 0x10, probe_pos);
            } else {
                qcopy(data->target + 0x10, g_hero.pull_target->position);
                moby->state = 0x11;
                PlayMobySound(1, 0, (char *)moby);
            }
        }
        break;
    case 16:
        gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        moby->state = 0x11;
        break;
    case 17:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        data->f20 = data->f20 * 0.27999997f;
        data->f18 = data->f18 + 0.6981318f;
        if (data->f20 < 0.16800001f) {
            g_hero.pull_hook_landed = 1;
            moby->state = 0x12;
        }
        break;
    case 18:
        if (g_hero.pull_target != 0)
            qcopy(data->target + 0x10, g_hero.pull_target->position);
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        data->f20 = data->f20 * 0.27999997f;
        data->f18 = data->f18 + 0.6981318f;
        gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        if (g_hero.state.control_mode != HERO_MODE_PULL)
            moby->state = 0x13;
        break;
    case 19:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        *(f32 *)(vars + 4) = 1.6000001f;
        moby->state = 0x14;
        break;
    case 20:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 4)
            anim_start_blended_pal(moby, 4, 0, 8);
        moby_transform_joint_to_world(moby, 0, probe_pos);
        FastVecSub(link_vec, probe_pos, data->target + 0x10);
        if (*(f32 *)(vars + 4) < fast_vec_dist(data->target + 0x10, probe_pos)) {
            vec_scale_to_length(link_vec, link_vec, *(f32 *)(vars + 4));
            FastVecAdd(data->target + 0x10, data->target + 0x10, link_vec);
            gfx_add_draw_callback_first(DrawWavyLinkStrip, (char *)moby);
        } else {
            qcopy(data->target + 0x10, probe_pos);
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 8);
            moby->state = 1;
        }
        if (g_hero.state.control_mode == HERO_MODE_PULL && vars != 0) {
            *(f32 *)(vars + 4) = fast_vec_dist(g_hero.pull_target->position, data->target + 0x10) * 0.1f;
            data->f1C = 1.0f;
            data->f20 = 0.0f;
            data->f18 = 0.0f;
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
