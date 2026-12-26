#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "enums/item_id.h"

extern Hero g_hero_l01_state_block;
extern int g_frame_counter_4;



extern PadState g_pad_state;
extern unsigned char *g_target_lists[];
extern unsigned char g_sound_record_table_tail[];
extern int D_L01_001A8F40_abs __asm__("D_L01_001A8F40");
extern float g_hero_l01_reach_timer_b, g_hero_l01_reach_timer_a;
extern unsigned char g_hero_reach_flag;
extern void hero_ease_lean_to_upright(void), hero_queue_glow_draw_routine(void), hero_update_landing_slide(void), hero_record_play_counters(void);
extern int FastDecTimer(void *), fast_dec_word_timer(void *);
extern void vec_clear_128(void *);
extern int moby_is_in_special_class_range(void *), math_random_int_below(int);
extern void FastVecSub(void *, void *, void *), vec_scale_to_length(void *, void *, float);
extern void moby_queue_hit(void *, int, int, void *, void *, float);
extern void FastVecAdd(void *, void *, void *), FastVecScale(void *, void *, float);
extern float cam_get_view_space_height(void *), FastVecLength(void *);
extern float fast_vec_dist(void *, void *);
extern void hero_build_relative_point(void *, int, float, float, float), hero_apply_mode_transform_reversed(void *, void *, float);

/* Corresponds to RAC1 update_hero_timers_and_reach_state in
 * src/overlays/shared/hero_vehicle_and_collision.c.
 * Each frame, advances the hero's timers and counters, pushes nearby objects away,
 * tracks whether the hero stands still, and refreshes the reach distance and height. */
void hero_update_timers_and_reach_state(void) {
    Moby *moby;
    unsigned char *moby_pos, *hero_pos;
    float sum[4], delta[4];
    int i, count, history_index, first_index, second_index;
    if (!g_hero_l01_state_block.tilt_disabled) hero_ease_lean_to_upright();
    {
        int state = g_hero_l01_state_block.state_timer+1;
        int control = g_hero_l01_state_block.control_mode_timer+1;
        int step = g_hero_l01_state_block.step_frames+1;
        int animation = g_hero_l01_state_block.anim_seq_frames+1;
        g_hero_l01_state_block.state_timer = state;
        g_hero_l01_state_block.control_mode_timer = control;
        g_hero_l01_state_block.step_frames = step;
        g_hero_l01_state_block.anim_seq_frames = animation;
    }
    FastDecTimer(&g_hero_l01_state_block.move_lock_timer);
    FastDecTimer(&g_hero_l01_state_block.invulnerable_frames);
    FastDecTimer(&g_hero_l01_state_block.item_select_unlock_timer);
    FastDecTimer(&g_hero_l01_state_block.long_jump_lockout);
    FastDecTimer(&g_hero_l01_state_block.jump_lockout_timer);
    FastDecTimer(&g_hero_l01_state_block.dive_lockout);
    fast_dec_word_timer(&g_hero_l01_state_block.wall_jump_window);
    FastDecTimer(&g_hero_l01_state_block.ledge_ahead_timer);
    FastDecTimer(&g_hero_l01_state_block.ledge_probe_cooldown);
    FastDecTimer(&g_hero_l01_state_block.rail_grab_lockout);
    FastDecTimer(&g_hero_l01_state_block.rail_catch_grace);
    FastDecTimer(&g_hero_l01_state_block.rail_grab_cooldown);
    FastDecTimer(&g_hero_l01_state_block.grapple_lockout_timer);
    FastDecTimer(&g_hero_l01_state_block.collision_off_frames);
    FastDecTimer(&g_hero_l01_state_block.item_release_timer);
    FastDecTimer(&g_hero_l01_state_block.jump_buffer_lockout);
    FastDecTimer(&g_hero_l01_state_block.fidget_cooldown);
    FastDecTimer(&g_hero_l01_state_block.slide_timer);
    FastDecTimer(&g_hero_l01_state_block.hurt_glow_timer);
    FastDecTimer(&g_hero_l01_state_block.wall_push_timer);
    FastDecTimer(&g_hero_l01_state_block.carried_timer);
    FastDecTimer(&g_hero_l01_state_block.jump_lock_timer);
    FastDecTimer(&g_hero_l01_state_block.condition_anim_timer);
    FastDecTimer(&g_hero_l01_state_block.path_push_timer);
    FastDecTimer(&g_hero_l01_state_block.item_hold_up_timer);
    FastDecTimer(&g_hero_l01_state_block.ground_tilt_timer);
    FastDecTimer(&g_hero_l01_state_block.levitator_timer);
    FastDecTimer(&g_hero_l01_state_block.ledge_camera_timer);
    FastDecTimer(&g_hero_l01_state_block.glow_quads_timer);
    FastDecTimer(&g_hero_l01_state_block.grab_lockout);
    FastDecTimer(&g_hero_l01_state_block.triangles_off_timer);
    FastDecTimer(&g_hero_l01_state_block.gadget_hold_timer);
    FastDecTimer(&g_hero_l01_state_block.charge_hit_timer);
    FastDecTimer(&g_hero_l01_state_block.grapple_pull_timer);

    if (!(g_pad_state.held&PAD_L1)) g_hero_l01_state_block.unk_20C = 0;
    if (g_hero_l01_state_block.glow_quads_timer) hero_queue_glow_draw_routine();
    if (g_hero_l01_state_block.item_anim_active) g_hero_l01_state_block.item_anim_frames++;
    else g_hero_l01_state_block.item_anim_frames = 0;
    if (g_pad_state.no_direction) {
        g_hero_l01_state_block.stick_held_frames = 0;
        g_hero_l01_state_block.stick_idle_frames++;
    }
    else {
        g_hero_l01_state_block.stick_idle_frames = 0;
        g_hero_l01_state_block.stick_held_frames++;
    }
    if (g_hero_l01_state_block.gravity_mode && !g_hero_l01_state_block.state.control_mode && g_hero_l01_state_block.grounded_frames && g_hero_l01_state_block.motion.full_speed<0.0016666668f && g_hero_l01_state_block.motion.platform_speed<0.0016666668f) qcopy(&g_hero_l01_state_block.motion, g_hero_l01_state_block.saved_pos);
    if (g_hero_l01_state_block.locked_on) g_hero_l01_state_block.not_locked_on_frames = 0;
    else g_hero_l01_state_block.not_locked_on_frames++;
    if (!D_L01_001A8F40_abs) {
        if (g_hero_l01_reach_timer_b>0) g_hero_l01_state_block.left_reach_frames++;
        else g_hero_l01_state_block.left_reach_frames = 0;
        if (g_hero_l01_state_block.left_reach_frames>120) {
            g_hero_l01_reach_timer_b = 0;
            g_hero_l01_state_block.left_reach_frames = 0;
        }
        if (g_hero_l01_reach_timer_a>0) g_hero_l01_state_block.right_reach_frames++;
        else g_hero_l01_state_block.right_reach_frames = 0;
        if (g_hero_l01_state_block.right_reach_frames>120) {
            g_hero_l01_state_block.right_reach_frames = 0;
            g_hero_l01_reach_timer_a = 0;
        }
    }
    if (g_hero_l01_state_block.charge_hit_timer) {
        for (i = 0;(moby = g_target_lists[i]) != 0;i++) {
            if (moby_is_in_special_class_range(moby) || (moby && moby->pclass && moby->pclass->type == 22)) {
                if ((g_frame_counter_4&7) == (((int)moby>>8)&7) || !math_random_int_below(4)) {
                    hero_pos = &g_hero_l01_state_block.motion;
                    moby_pos = moby->position;
                    if (fast_vec_dist(hero_pos, moby_pos)<15.37f) {
                        FastVecSub(sum, moby_pos, hero_pos);
                        vec_scale_to_length(sum, sum, 1.7f);
                        moby_queue_hit(moby, (int)g_hero_l01_state_block.moby, 0x4000000, hero_pos, sum, 1.0f);
                    }
                }
            }
        }
    }
    for (i = 0;i<4;i++) fast_dec_word_timer(g_sound_record_table_tail+i*0x70);
    g_hero_l01_state_block.current_path_dist = 9999.0f;
    if (g_hero_l01_state_block.air_frames && cam_get_view_space_height(g_hero_l01_state_block.motion.velocity)<0) {
        if (g_hero_l01_state_block.pos_history_count != 32) goto history_done;
        vec_clear_128(sum);
        count = 8;
        for (i = 0;i<count;) {
            history_index = g_hero_l01_state_block.pos_history_index-i;
            first_index = (history_index+31)%32;
            second_index = (history_index+30)%32;
            FastVecSub(delta, ((unsigned char *)&g_hero_l01_state_block)+0x1D90+first_index*16, ((unsigned char *)&g_hero_l01_state_block)+0x1D90+second_index*16);
            i++;
            FastVecAdd(sum, sum, delta);
        }
        FastVecScale(sum, sum, 1.0f/(float)count);
        if (FastVecLength(sum)<0.016666668f) {
            g_hero_l01_state_block.still_frames++;
            goto history_done;
        }
    }
    g_hero_l01_state_block.still_frames = 0;
history_done:
    hero_update_landing_slide();
    {
        unsigned char *bodyCenter = g_hero_l01_state_block.motion.body_center;
        hero_build_relative_point(bodyCenter, 1, 0, 0, 0.7f);
        if (!(g_frame_counter_4&3)) {
            if (g_hero_reach_flag) {
                g_hero_l01_state_block.reach_distance = 14;
                g_hero_l01_state_block.reach_height = 4.5f;
            }
            else {
                g_hero_l01_state_block.reach_distance = 4.25f;
                g_hero_l01_state_block.reach_height = 2.25f;
            }
        }
    }
    if (g_hero_l01_state_block.ground_distance<4) {
        qcopy(g_hero_l01_state_block.motion.near_ground_point, g_hero_l01_state_block.ground_point);
        hero_apply_mode_transform_reversed(g_hero_l01_state_block.motion.near_ground_point, g_hero_l01_state_block.motion.near_ground_point, 0.5f);
    }
    else qcopy(g_hero_l01_state_block.motion.near_ground_point, g_hero_l01_state_block.motion.body_center);
    {
        Moby *heldMoby = g_hero_l01_state_block.lock_moby;
        if (heldMoby) {
            if (!(heldMoby->flags&0x1000) || heldMoby == g_hero_l01_state_block.ground_moby) g_hero_l01_state_block.lock_moby = 0;
            if (g_hero_l01_state_block.lock_moby && g_hero_l01_state_block.items[0].item_id != ITEM_TRACTOR_BEAM) g_hero_l01_state_block.lock_moby = 0;
        }
    }
    if (g_hero_l01_state_block.motion.pos[2]<1) hero_record_play_counters();
}
