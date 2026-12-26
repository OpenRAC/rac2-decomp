/* func_PAL_L18_002DF168, the PAL copy of func_L18_002DEFF8: the same C, where func_L00_002B9380
   becomes func_PAL_L00_002B92F0; 0.0016666668f becomes 0.002f; func_L18_002E0070 becomes
   func_PAL_L18_002E01E0; 120 becomes 100; 0.016666668f becomes 0.020000001f; func_L00_002C3838
   becomes func_PAL_L00_002C39D8; func_L00_002B30E8 becomes func_PAL_L00_002B3000. */
#include "common.h"
#include "structs/hero.h"

extern int g_frame_l18_counter;

#define BS(p, o) (*(short *)((p)+(o)))
#define BU(p, o) (*(unsigned short *)((p)+(o)))
#define BP(p, o) (*(unsigned char **)((p)+(o)))

typedef struct {
    unsigned char pad[0x1A0];
    int held;
    int pressed;
    unsigned char pad1[0x2C];
    int no_direction;
} TimerPadState;

extern TimerPadState g_pad_state;
extern unsigned char *g_active_target_mobys[];
extern unsigned char g_item_timer_records[];
extern int D_L18_001A8F00_abs __asm__("D_L18_001A8F00");
extern float g_hero_l18_reach_timer_b, g_hero_l18_reach_timer_a;
extern unsigned char g_hero_event_flags[] __attribute__((sda));
extern void hero_ease_lean_to_upright_pal(void), hero_queue_glow_draw_routine(void), hero_update_landing_slide_pal(void), hero_record_play_counters_pal(void);
extern s32 hero_l18_set_move_state_pal(int, int);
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
 * src/overlays/shared/hero_vehicle_and_collision.c. */
/* Counts the player's timers up each frame, keeps the movement history and sets how far the player can reach (PAL: 50 Hz timings). */
void hero_update_timers_reach_pal(void) {
    unsigned char *moby, *moby_position, *hero_position;
    float sum[4], delta[4];
    int i, count, history_index, first_index, second_index;
    if (!g_hero.tilt_disabled) hero_ease_lean_to_upright_pal();
    {
        int state = g_hero.state_timer+1;
        int control = g_hero.control_mode_timer+1;
        int step = g_hero.step_frames+1;
        int animation = g_hero.anim_seq_frames+1;
        g_hero.state_timer = state;
        g_hero.control_mode_timer = control;
        g_hero.step_frames = step;
        g_hero.anim_seq_frames = animation;
    }
    FastDecTimer(&g_hero.move_lock_timer);
    FastDecTimer(&g_hero.invulnerable_frames);
    FastDecTimer(&g_hero.item_select_unlock_timer);
    FastDecTimer(&g_hero.long_jump_lockout);
    FastDecTimer(&g_hero.jump_lockout_timer);
    FastDecTimer(&g_hero.dive_lockout);
    fast_dec_word_timer(&g_hero.wall_jump_window);
    FastDecTimer(&g_hero.ledge_ahead_timer);
    FastDecTimer(&g_hero.ledge_probe_cooldown);
    FastDecTimer(&g_hero.rail_grab_lockout);
    FastDecTimer(&g_hero.rail_catch_grace);
    FastDecTimer(&g_hero.rail_grab_cooldown);
    FastDecTimer(&g_hero.grapple_lockout_timer);
    FastDecTimer(&g_hero.collision_off_frames);
    FastDecTimer(&g_hero.item_release_timer);
    FastDecTimer(&g_hero.jump_buffer_lockout);
    FastDecTimer(&g_hero.fidget_cooldown);
    FastDecTimer(&g_hero.slide_timer);
    FastDecTimer(&g_hero.hurt_glow_timer);
    FastDecTimer(&g_hero.wall_push_timer);
    FastDecTimer(&g_hero.carried_timer);
    FastDecTimer(&g_hero.jump_lock_timer);
    FastDecTimer(&g_hero.condition_anim_timer);
    FastDecTimer(&g_hero.path_push_timer);
    FastDecTimer(&g_hero.item_hold_up_timer);
    FastDecTimer(&g_hero.ground_tilt_timer);
    FastDecTimer(&g_hero.levitator_timer);
    FastDecTimer(&g_hero.unk_21A);
    FastDecTimer(&g_hero.glow_quads_timer);
    FastDecTimer(&g_hero.grab_lockout);
    FastDecTimer(&g_hero.unk_1E6);
    FastDecTimer(&g_hero.unk_222);
    FastDecTimer(&g_hero.charge_hit_timer);
    FastDecTimer(&g_hero.unk_226);

    if (!(g_pad_state.held&4)) g_hero.unk_20C = 0;
    if (g_hero.glow_quads_timer) hero_queue_glow_draw_routine();
    if (g_hero.item_anim_active) (g_hero.item_anim_frames)++;
    else g_hero.item_anim_frames = 0;
    if (g_pad_state.no_direction) {
        g_hero.stick_held_frames = 0;
        (g_hero.stick_idle_frames)++;
    }
    else {
        g_hero.stick_idle_frames = 0;
        (g_hero.stick_held_frames)++;
    }
    if (g_hero.gravity_mode && !g_hero.state.control_mode && g_hero.grounded_frames && g_hero.motion.full_speed<0.002f && g_hero.motion.platform_speed<0.002f) qcopy(g_hero.motion.pos, (char *)&g_hero+0x2030);
    if (g_hero.locked_on) g_hero.not_locked_on_frames = 0;
    else (g_hero.not_locked_on_frames)++;
    if (g_hero.health.hp && !D_L18_001A8F00_abs && g_hero.vehicle_mode == 4 && g_hero.state.current != HERO_STATE_STAND_STILL && (g_pad_state.pressed&0x10)) {
        g_hero.move_lock_timer = 0;
        g_hero.health.hp = 0;
        hero_l18_set_move_state_pal(HERO_STATE_DEATH_145, 1);
    }
    if (!D_L18_001A8F00_abs) {
        if (g_hero_l18_reach_timer_b>0) (g_hero.left_reach_frames)++;
        else g_hero.left_reach_frames = 0;
        if (g_hero.left_reach_frames>100) {
            g_hero_l18_reach_timer_b = 0;
            g_hero.left_reach_frames = 0;
        }
        if (g_hero_l18_reach_timer_a>0) (g_hero.right_reach_frames)++;
        else g_hero.right_reach_frames = 0;
        if (g_hero.right_reach_frames>100) {
            g_hero.right_reach_frames = 0;
            g_hero_l18_reach_timer_a = 0;
        }
    }
    if (g_hero.charge_hit_timer) {
        for (i = 0;(moby = g_active_target_mobys[i]) != 0;i++) {
            if (moby_is_in_special_class_range(moby) || (moby && BP(moby, 0x24) && BS(BP(moby, 0x24), 0x46) == 22)) {
                if ((g_frame_l18_counter&7) == (((int)moby>>8)&7) || !math_random_int_below(4)) {
                    hero_position = &g_hero.motion;
                    moby_position = moby+0x10;
                    if (fast_vec_dist(hero_position, moby_position)<15.37f) {
                        FastVecSub(sum, moby_position, hero_position);
                        vec_scale_to_length(sum, sum, 1.7f);
                        moby_queue_hit(moby, (int)g_hero.moby, 0x4000000, hero_position, sum, 1.0f);
                    }
                }
            }
        }
    }
    for (i = 0;i<4;i++) fast_dec_word_timer(g_item_timer_records+i*0x70);
    g_hero.current_path_dist = 9999.0f;
    if (g_hero.air_frames && cam_get_view_space_height((char *)&g_hero+0xF0)<0) {
        if (g_hero.pos_history_count != 32) goto history_done;
        vec_clear_128(sum);
        count = 8;
        for (i = 0;i<count;) {
            history_index = g_hero.pos_history_index-i;
            first_index = (history_index+31)%32;
            second_index = (history_index+30)%32;
            FastVecSub(delta, (char *)&g_hero+0x1D90+first_index*16, (char *)&g_hero+0x1D90+second_index*16);
            i++;
            FastVecAdd(sum, sum, delta);
        }
        FastVecScale(sum, sum, 1.0f/(float)count);
        if (FastVecLength(sum)<0.020000001f) {
            (g_hero.still_frames)++;
            goto history_done;
        }
    }
    g_hero.still_frames = 0;
history_done:
    hero_update_landing_slide_pal();
    if (g_hero.vehicle_mode == 4) hero_build_relative_point(g_hero.motion.body_center, 1, 0, 0, 0.4f);
    else hero_build_relative_point(g_hero.motion.body_center, 1, 0, 0, 0.7f);
    if (!(g_frame_l18_counter&3)) {
        if (g_hero.vehicle_mode == 4) {
            g_hero.reach_distance = 2.125f;
            g_hero.reach_height = 1.25f;
        }
        else if (g_hero_event_flags[0x8F]) {
            g_hero.reach_distance = 14;
            g_hero.reach_height = 4.5f;
        }
        else {
            g_hero.reach_distance = 4.25f;
            g_hero.reach_height = 2.25f;
        }
    }
    if (g_hero.ground_distance<4) {
        qcopy(g_hero.motion.near_ground_point, g_hero.ground_point);
        hero_apply_mode_transform_reversed(g_hero.motion.near_ground_point, g_hero.motion.near_ground_point, 0.5f);
    }
    else qcopy(g_hero.motion.near_ground_point, g_hero.motion.body_center);
    {
        unsigned char *heldMoby = g_hero.lock_moby;
        if (heldMoby) {
            if (!(BU(heldMoby, 0x34)&0x1000) || heldMoby == g_hero.ground_moby) g_hero.lock_moby = 0;
            if (g_hero.lock_moby && g_hero.items[0].item_id != 46) g_hero.lock_moby = 0;
        }
    }
    if (g_hero.motion.pos[2]<1) hero_record_play_counters_pal();
}
