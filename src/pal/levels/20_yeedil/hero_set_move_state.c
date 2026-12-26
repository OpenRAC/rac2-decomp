#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "enums/hero_state.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/usage_stat.h"
#include "enums/hero_anim.h"
#include "structs/moby_trail.h"
#include "pvars/swingshot_node.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/camera.h"
#include "structs/camera.h"

#include "enums/cheat.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "structs/hero_attack.h"
typedef VecQuad V4_F6a70b950;
typedef struct SmallSlotReset128Owner SmallSlotReset128Owner;
extern f32 g_hero_l20_action_float_table[][25];
extern u8 g_hero_l20_animation_remap[8] __attribute__((sda));
extern u8 g_hero_l20_state_data_bytes[8] __attribute__((sda));
extern HeroAttack g_hero_l20_action_table[];
extern s32 g_hero_special_map_flag;
extern s32 g_hero_l20_lock_flag_b __attribute__((sda));
extern f32 g_hero_l20_state_float_a __attribute__((sda));
extern f32 g_hero_l20_state_float_b __attribute__((sda));
extern f32 g_hero_l20_action_float_table[][25];
extern HeroAttack g_hero_l20_action_table[];
extern void cancel_hero_item_animation_pal(void);
extern void hero_load_state_by_game_mode(int);
extern void enemy_reset_timer_by_kind_pal(u8 *);
extern void anim_start_blended_pal(void *, int, int, int);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern void AdjustPlayerHealth_pal(int);
extern void hero_play_footstep_sound_dust_pal(int, int, int, int);
extern void part_emit_hero_dust_and_debris_pal(int, int, int);
extern void hero_create_item_slot_objects_pal(int, int);
extern void hero_setup_attached_object_transform_pal(void);
extern int hero_try_start_grab_pal(void);
extern void set_hero_animation_pal(int, int, f32);
extern s32 SelectHeroStateAnimation(int);
extern u32 g_frame_counter;
extern s32 g_is_pal_video;
extern u8 g_cheats[8];
extern u8 g_hero_l18_anim_index_table[8] __attribute__((sda));
extern u8 g_hero_l18_action_data_table[8] __attribute__((sda));
extern HeroAttack g_hero_l18_state_records[];
extern u8 *g_ripple_surface;
extern s32 g_ripple_surface_data;
extern u8 g_effect_color_table[] MACRO_ADDR;
extern u32 g_current_map_index;
extern UsageStat g_statistics_table[];
extern UsageStat g_progress_statistics[];
extern s32 g_hero_vehicle_mode;
extern s32 g_hero_l19_special_state_flag;
extern s32 g_hero_action_lock __attribute__((sda));
extern f32 g_hero_l18_action_float_a __attribute__((sda));
extern f32 g_hero_l18_action_float_b __attribute__((sda));
extern s32 g_hero_l20_animation_ids[2] __attribute__((sda));
extern f32 g_hero_l20_action_float_table[][25];
extern u8 g_hero_l20_action_data[];
extern CameraSystem g_camera_l20_state;

/* Changes the player's action, initializes its movement parameters and selects animation. */
s32 hero_l20_set_move_state_pal(s32 action, s32 animate) {
    f32 dir[4];
    Moby *object_snapshot;
    u8 *hit_52;
    SwingshotNodeVars *hit_29;
    Moby *hit_45;
    Moby *hit_44;
    Moby *hit_10;
    s32 old_step;
    u8 was_gliding;
    u8 old_weapon;
    s32 current, mode, index;
    f32 angle_13;
    u32 animation_13;
    u32 animation_14;
    s32 selected_13;
    s32 selected_14;
    s32 selected_15;
    s32 selected_83;
    s32 selected_8, selected_9, selected_18, selected_21, selected_22, selected_52;
    u32 animation_16, animation_21, animation_22, animation_41, animation_43, animation_53;
    f32 frames;
    f32 angle_53;
    f32 value_18, value_21, value_22, value_37;
    if (g_hero.state.control_mode == HERO_MODE_DYING && (action != HERO_STATE_CUTSCENE || animate != 2)) return 0;
    if ((g_hero_vehicle_mode == 2 || g_hero_vehicle_mode == 6) && animate != 2) return 0;
    if (g_hero.health.hp == 0 && (g_hero.state.control_mode == HERO_MODE_FALL || g_hero.state.control_mode == HERO_MODE_HURT)) {
        if (action != HERO_STATE_FALL && action != HERO_STATE_DYING && action != HERO_STATE_CLANK_DYING && action != HERO_STATE_RECEIVER_BOT_DYING &&
            action != HERO_STATE_GIANT_CLANK_DYING && action != HERO_STATE_FATAL_FALL && action != HERO_STATE_DEADLY_GROUND_SINK && action != HERO_STATE_BURN_DEATH &&
            action != HERO_STATE_FREEZE_IN_WATER && action != HERO_STATE_DROWN && action != HERO_STATE_ELECTRIC_DEATH && action != HERO_STATE_DYING_UNDERWATER) return 0;
    }
    object_snapshot = g_hero.moby;
    old_step = g_hero.state.step;
    was_gliding = g_hero.item_select_blocked;
    g_hero.state.prev2 = g_hero.state.prev;
    g_hero.state.prev2_control_mode = g_hero.state.prev_control_mode;
    g_hero.state.prev_timer = g_hero.state_timer;
    g_hero.state.prev = g_hero.state.current;
    g_hero.state.prev_control_mode = g_hero.state.control_mode;
    g_hero.state.current = action;
    g_hero.state.step = 0;
    if (g_hero.hide_hero == 1) g_hero.hide_hero = 0;
    g_hero.item_use_locked = 0;
    if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
        g_hero.moby->ray_collision = 0;
        g_hero.tilt_disabled = 0;
        g_hero.item_select_blocked = 0;
        g_hero.quick_drops = 0;
        g_hero.hide_item = 0;
        g_hero.glow_pulse_level = 0;
        moby_trail_end((SmallSlotReset128Owner *)(&g_hero.trail));
    }
    /* A change of action stops the vibration, but not while 0x1FA counts down: the 50 ticks
     * after the wrench slam's rumble starts as it strikes the ground. */
    if (g_hero.item_hold_up_timer == 0) actuator_stop_all();
    hero_create_item_slot_objects_pal(g_hero.state.prev, g_hero.state.current);
    g_hero.blink_range = 0;
    switch (action) {
    case HERO_STATE_IDLE:
        g_hero.state.control_mode = HERO_MODE_IDLE;
        g_hero.camera_id = HERO_CAMERA_FOLLOW;
        if (g_hero.items[0].item_id == ITEM_BLITZ_GUN) cancel_hero_item_animation_pal();
        g_hero.hover_active = 0;
        g_hero.idle_look_timer = math_random_int_range(42, 83);
        hero_clear_slot_records();
        if (g_hero.vehicle_mode) { hero_load_state_by_game_mode(0); return 1; }
        vec_copy(g_hero.motion.momentum, g_hero.motion.resolved_velocity);
        if (g_hero.on_ice_ground && vec_length_xy(g_hero.motion.momentum) > PAL_SPEED(PER_SEC_SQ(30))) { hero_l20_set_move_state_pal(HERO_STATE_ICE_RUN, 1); return 0; }
        if (g_hero.on_slip_ground && g_hero.frames_off_ground == 0) { hero_l20_set_move_state_pal(HERO_STATE_SLIP, 1); return 0; }
        g_hero.blink_range = 0x68;
        if (!animate) break;
        if (SelectHeroStateAnimation(0) == HERO_ANIM_IDLE_HURT) set_hero_animation_pal(SelectHeroStateAnimation(0), 0, 15.0f); else set_hero_animation_pal(SelectHeroStateAnimation(0), 0, -1.0f);
        break;
    case HERO_STATE_AT_TARGET_POSE:
        g_hero.state.control_mode = HERO_MODE_IDLE; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        vec_clear_128((VecQuad *)g_hero.motion.momentum); g_hero.blink_range = 0x68;
        if (!animate) break;
        if (SelectHeroStateAnimation(0) == HERO_ANIM_IDLE_HURT) set_hero_animation_pal(SelectHeroStateAnimation(0), 0, 15.0f); else set_hero_animation_pal(SelectHeroStateAnimation(0), 0, -1.0f);
        break;
    case HERO_STATE_FIDGET_END:
        set_hero_animation_pal(SelectHeroStateAnimation(0), 0, 7.0f);
        if (g_hero.fidget_moby) anim_start_blended_pal(g_hero.fidget_moby, 0, 0, 7);
        break;
    case HERO_STATE_DYING:
        g_hero.state.control_mode = HERO_MODE_DYING; g_hero.camera_id = HERO_CAMERA_FOLLOW; vec_copy(g_hero.motion.momentum, g_hero.motion.resolved_velocity);
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_DYING, 0, PAL_TO_USA_SPEED(12.0f)); break;
    case HERO_STATE_ELECTRIC_DEATH:
        g_hero.state.control_mode = HERO_MODE_DYING; g_hero.camera_id = HERO_CAMERA_FOLLOW; g_hero.health.hp = 0; vec_copy(g_hero.motion.momentum, g_hero.motion.resolved_velocity);
        vec_clamp_length(g_hero.motion.momentum, PAL_SPEED(PER_SEC(3.5f)));
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_ELECTRIC_DEATH, 0, PAL_TO_USA_SPEED(12.0f)); break;
    case HERO_STATE_FREEZE_IN_WATER:
        g_hero.state.control_mode = HERO_MODE_DYING; g_hero.collision_off_frames = 10000; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        g_hero.surface_z = g_hero.water_surface_z - 0.37f; g_hero.health.hp = 0;
        g_hero.surface_bob_vel = g_hero.motion.displacement[2] * 0.2f;
        if (g_hero.surface_bob_vel < -PAL_SPEED(PER_SEC(7))) g_hero.surface_bob_vel = -PAL_SPEED(PER_SEC(7));
        g_hero.item_select_blocked = 1; g_hero.surface_bob = g_hero.motion.pos[2] - g_hero.surface_z; g_hero.surface_z_vel = 0;
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_FREEZE_IN_WATER, 0, 9.0f); break;
    case HERO_STATE_SWIM: {
        s32 n;
        g_hero.state.control_mode = HERO_MODE_SWIM; g_hero.camera_id = HERO_CAMERA_SWIM; g_hero.item_select_blocked = 1; g_hero.water_spring_vel = 0;
        if (g_hero.state.prev_control_mode == HERO_MODE_WATER_SURFACE) { hero_play_sound(3, 0); g_hero.state.step = 1; }
        else g_hero.swim_enter_timer = 37;
        g_hero.blink_range = 0x68; g_hero.swim_enter_frames = 0;
        n = 10;
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_SWIM, 0, n); break; }
    case HERO_STATE_HYDRO_PACK_DASH: {
        s32 f;
        g_hero.state.control_mode = HERO_MODE_SWIM; g_hero.camera_id = HERO_CAMERA_SWIM; g_hero.item_select_blocked = 1; g_hero.swim_enter_timer = 50;
        if (g_hero.state.prev_control_mode == HERO_MODE_WATER_SURFACE) { hero_play_sound(3, 0); g_hero.state.step = 1; }
        g_hero.blink_range = 0x68; g_hero.swim_enter_frames = 0;
        f = g_hero.state.prev == HERO_STATE_SWIM ? 12 : 9;
        if (animate) set_hero_animation_pal(HERO_ANIM_HYDRO_PACK_DASH, 0, f);
        break;
    }
    case HERO_STATE_SWIM_IDLE:
        g_hero.state.control_mode = HERO_MODE_SWIM; g_hero.camera_id = HERO_CAMERA_SWIM; g_hero.item_select_blocked = 1;
        vec_copy(g_hero.motion.momentum, g_hero.motion.resolved_velocity); g_hero.blink_range = 0x68;
        selected_8 = g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH ? -2 : 29;
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_SWIM_IDLE, 0, (f32)selected_8); break;
    case HERO_STATE_WATER_SURFACE_ENTRY:
        g_hero.state.control_mode = HERO_MODE_WATER_SURFACE; g_hero.item_select_blocked = 1; g_hero.camera_id = HERO_CAMERA_FOLLOW; g_hero.splash_effect_timer = 0;
        if (g_hero.state.prev_control_mode == HERO_MODE_SWIM) {
            part_emit_hero_dust_and_debris_pal(3, 10, 0);
            if (g_ripple_surface) RippleDisturb(g_ripple_surface, g_ripple_surface_data, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, 0.3f);
        } else if (g_hero.motion.displacement[2] < -PAL_SPEED(PER_SEC_SQ(30))) {
            selected_9 = FloatToInt(math_fabs(g_hero.motion.displacement[2]) * 300.0f);
            if (selected_9 > 40) selected_9 = 40;
            part_emit_hero_dust_and_debris_pal(3, selected_9, 1);
            if (g_ripple_surface) RippleDisturb(g_ripple_surface, g_ripple_surface_data, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.5f, -0.4f);
            g_hero.splash_effect_timer = 62;
        }
        g_hero.surface_bob_vel = g_hero.motion.displacement[2] * 0.37f; g_hero.surface_still_timer = 0;
        if (g_hero.surface_bob_vel < -PAL_SPEED(PER_SEC(7))) g_hero.surface_bob_vel = -PAL_SPEED(PER_SEC(7));
        g_hero.surface_z = g_hero.water_surface_z; g_hero.surface_z_vel = 0;
        g_hero.surface_bob = (g_hero.motion.pos[2] - g_hero.water_surface_z) - -0.12f;
        vec_copy(g_hero.motion.momentum, g_hero.motion.resolved_velocity); g_hero.motion.momentum[2] = 0;
        vec_clamp_length(g_hero.motion.momentum, PAL_SPEED(PER_SEC(5.5f)));
        g_hero.blink_range = 0x68;
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_WATER_SURFACE_ENTRY, 0, 18.0f); break;
    case HERO_STATE_WATER_SURFACE_HURT: case HERO_STATE_SWIM_HURT:
        g_hero.state.control_mode = HERO_MODE_HURT; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        hero_scale_saved_vectors(0.5f); g_hero.item_select_blocked = 1; vec_copy(g_hero.motion.velocity, g_hero.motion.displacement);
        hit_10 = moby_get_hit(g_hero.moby, 1, 0);
        if (hit_10) AdjustPlayerHealth_pal(FloatToInt(hit_10->scale));
        else AdjustPlayerHealth_pal(1);
        g_hero.invulnerable_frames = 64;
        if (animate) {
            if (g_hero.state.current == HERO_STATE_WATER_SURFACE_HURT) set_hero_animation_pal(HERO_ANIM_WATER_SURFACE_HURT, 3, -3.0f);
            else set_hero_animation_pal(HERO_ANIM_SWIM_HURT, 3, -3.0f);
            g_hero.moby->anim_time = g_hero_l20_action_float_table[g_hero.anim_blend_curve][g_hero.anim_blend_step++];
            break;
        }
        break;
    case HERO_STATE_WATER_SURFACE_MOVE:
        g_hero.camera_id = HERO_CAMERA_FOLLOW; g_hero.state.control_mode = HERO_MODE_WATER_SURFACE; g_hero.water_spring_vel = 0;
        g_hero.item_select_blocked = 1; g_hero.surface_still_timer = 37; g_hero.blink_range = 0x68;
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_WATER_SURFACE_MOVE, 0, 14.0f); break;
    case HERO_STATE_DROWN:
        g_hero.state.control_mode = HERO_MODE_DYING; g_hero.item_select_blocked = 1; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        if ((s16)g_hero.jump_button_frames > 42 && g_progress_statistics[12].count < 0xFFFF) g_progress_statistics[12].count++;
        if (g_progress_statistics[12].last_time < PAL_FRAMES(g_frame_counter)) g_progress_statistics[12].last_time = PAL_FRAMES(g_frame_counter);
        g_progress_statistics[12].level_mask = (g_progress_statistics[12].level_mask | (1u << g_current_map_index)) | 0x80000000u;
        if (g_hero.swim_cross_tap_count > 2 && g_progress_statistics[29].count < 0xFFFF) g_progress_statistics[29].count++;
        if (g_progress_statistics[29].last_time < PAL_FRAMES(g_frame_counter)) g_progress_statistics[29].last_time = PAL_FRAMES(g_frame_counter);
        g_progress_statistics[29].level_mask = (g_progress_statistics[29].level_mask | (1u << g_current_map_index)) | 0x80000000u;
        vec_copy(g_hero.motion.momentum, g_hero.motion.resolved_velocity);
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_DROWN, 0, 8.0f); break;
    case HERO_STATE_DYING_UNDERWATER:
        g_hero.state.control_mode = HERO_MODE_DYING; g_hero.item_select_blocked = 1; g_hero.camera_id = HERO_CAMERA_FOLLOW; vec_copy(g_hero.motion.momentum, g_hero.motion.resolved_velocity);
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_DYING_UNDERWATER, 0, 8.0f); break;
    case HERO_STATE_BIKE_85:
        g_hero.state.control_mode = HERO_MODE_VEHICLE; g_hero.camera_id = HERO_CAMERA_BIKE; g_hero.item_select_blocked = 1; g_hero.quick_drops = 1;
        if (animate) set_hero_animation_pal(HERO_ANIM_BIKE_RIDE, 0, 4.0f);
        g_hero.motion.rot[2] = g_hero.ship_moby->rot[2];
        vec_copy(&g_hero.motion, g_hero.ship_moby->position);
        vec_clear_128((VecQuad *)g_hero.motion.velocity); break;
    case HERO_STATE_BIKE_RACE:
        g_hero.state.control_mode = HERO_MODE_VEHICLE; g_hero.camera_id = HERO_CAMERA_BIKE; g_hero.item_select_blocked = 1; g_hero.quick_drops = 1;
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_BIKE_RIDE, 0, 4.0f); break;
    case HERO_STATE_LOOK:
        g_hero.camera_id = HERO_CAMERA_LOOK;
        g_hero.state.control_mode = HERO_MODE_IDLE;
        if (g_hero.item_anim_held) break;
        animation_16 = SelectHeroStateAnimation(1);
        if (g_hero.moby->next_seq == animation_16 || !animate) break;
        set_hero_animation_pal(animation_16, 0, 15.0f); break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:
        g_hero.state.control_mode = HERO_MODE_ITEM_RELEASE_WAIT; g_hero.camera_id = HERO_CAMERA_FOLLOW; vec_copy(g_hero.motion.momentum, g_hero.motion.displacement);
        set_hero_animation_pal(SelectHeroStateAnimation(0), 0, 4.0f); g_hero.item_release_timer = 6;
        break;
    case HERO_STATE_RUN: case HERO_STATE_ICE_RUN: case HERO_STATE_WADE:
        g_hero.state.control_mode = HERO_MODE_RUN;
        g_hero.camera_id = HERO_CAMERA_FOLLOW;
        if (g_hero.state.prev_control_mode != HERO_MODE_JUMP && g_hero.state.prev2_control_mode != HERO_MODE_JUMP) g_hero.ground_speed = cam_get_view_space_vector_length(g_hero.motion.resolved_velocity);
        vec_copy(g_hero.run_start_dir, g_hero.rot_matrix);
        g_hero.run_dir_held = 0;
        g_hero.run_yaw = g_hero.motion.rot[2];
        if (g_hero.ground_speed > PAL_SPEED(PER_SEC(7))) g_hero.ground_speed = PAL_SPEED(PER_SEC(7));
        g_hero.run_quick_turn = 0;
        hero_resolve_stick_direction(0, 1.0f);
        value_18 = FastDiffRots(g_hero.motion.rot[2], g_hero.motion.move_yaw);
        if (value_18 > DEG(90) &&
            (g_hero.state.prev_control_mode == HERO_MODE_JUMP || g_hero.state.prev == HERO_STATE_STOP || g_hero.state.prev2 == HERO_STATE_STOP)) g_hero.ground_speed = 0;
        g_hero.blink_range = 0x68;
        if (g_hero.on_slip_ground) {
            if (g_hero.frames_off_ground == 0 || g_hero.ground_distance < 0.3f) { hero_l20_set_move_state_pal(HERO_STATE_SLIP, 1); return 0; }
        }
        if (g_hero.on_ice_ground || g_hero.state.current == HERO_STATE_ICE_RUN) {
            if (g_hero.ground_speed > 0.15400001f) g_hero.ground_speed = 0.15400001f;
            g_hero.motion.velocity[2] = 0;
            vec_clamp_length(g_hero.motion.velocity, 0.15400001f);
            g_hero.state.current = HERO_STATE_ICE_RUN; g_hero.ice_ground_pitch = 0;
            set_hero_animation_pal(HERO_ANIM_ICE_RUN, 0, 7.0f); break;
        }
        if (g_hero.wading || g_hero.state.current == HERO_STATE_WADE) {
            g_hero.state.current = HERO_STATE_WADE; set_hero_animation_pal(HERO_ANIM_WADE, 0, 7.0f); break;
        }
        g_hero.state.step = 0;
        g_hero.run_turning = 0; g_hero.run_start_blending = 0;
        if (!animate) break;
        selected_18 = g_hero.health.hp == 1 ? 10 : 7;
        if (g_hero.state.prev2 == HERO_STATE_GLOVE_THROW || g_hero.state.prev == HERO_STATE_GLOVE_THROW) selected_18 = 12;
        if (g_hero.state.prev2 == HERO_STATE_AIMED_ATTACK || g_hero.state.prev == HERO_STATE_AIMED_ATTACK) selected_18 = 12;
        if (g_hero.state.prev == HERO_STATE_WRENCH_COMBO) selected_18 = 11;
        if (g_hero.state.prev2 == HERO_STATE_FALL || g_hero.state.prev2 == HERO_STATE_GRAPPLE_SWING_FALL) selected_18 = 15;
        if (g_hero.state.prev2_control_mode == HERO_MODE_JUMP && g_hero.frames_since_landing > 4) selected_18 = 11;
        set_hero_animation_pal(g_hero.state.step + HERO_ANIM_WALK, g_hero_l20_animation_ids[g_hero.state.step], (f32)selected_18); break;
    case HERO_STATE_CHARGE_BOOTS: {
        s32 n = -2;
        g_hero.state.control_mode = HERO_MODE_CHARGE_BOOTS; g_hero.blink_range = 0x68; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        vec_copy(g_hero.motion.velocity, g_hero.motion.displacement);
        if (g_hero.items[1].item_id != ITEM_CHARGE_BOOTS) { g_hero.saved_item[1] = g_hero.items[1].item_id; g_hero.pending_item[1] = ITEM_CHARGE_BOOTS; }
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_CHARGE_BOOTS, 0, n); break; }
    case HERO_STATE_APPROACH_TARGET_POSE:
        g_hero.state.control_mode = HERO_MODE_RUN; g_hero.camera_id = HERO_CAMERA_FOLLOW; g_hero.ground_speed = vec_length_xy(g_hero.motion.resolved_velocity);
        g_hero.item_use_locked = 1;
        if (!g_hero.vehicle_mode) cancel_hero_item_animation_pal();
        if (!animate) break;
        if (g_hero.vehicle_mode == HERO_AS_CLANK) { set_hero_animation_pal(CLANK_ANIM_WALK, 0, 7.0f); break; }
        if (g_hero.vehicle_mode != HERO_AS_RATCHET) break;
        set_hero_animation_pal(g_hero.state.step + HERO_ANIM_WALK, g_hero_l20_animation_ids[g_hero.state.step], 7.0f); break;
    case HERO_STATE_SLIDE:
        g_hero.state.control_mode = HERO_MODE_SLIDE; g_hero.camera_id = HERO_CAMERA_RAIL; g_hero.item_select_blocked = 1;
        FastMemSet((unsigned int *)&g_hero.slide_yaw, 0, 0x20);
        vec_copy(g_hero.motion.momentum, g_hero.motion.displacement);
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_SLIDE, 0, 12.0f); break;
    case HERO_STATE_STOP:
        g_hero.state.control_mode = HERO_MODE_RUN; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        vec_copy(g_hero.motion.momentum, g_hero.motion.resolved_velocity);
        if (g_hero.on_ice_ground) { hero_l20_set_move_state_pal(HERO_STATE_ICE_RUN, 1); return 0; }
        if (g_hero.on_slip_ground && g_hero.frames_off_ground == 0) { hero_l20_set_move_state_pal(HERO_STATE_SLIP, 1); return 0; }
        if (hero_try_start_grab_pal()) return 0;
        if (SelectHeroStateAnimation(0) == HERO_ANIM_IDLE_HURT) {
            if (!animate) break;
            if (hero_l20_set_move_state_pal(HERO_STATE_IDLE, 0)) set_hero_animation_pal(SelectHeroStateAnimation(0), 0, 15.0f);
            return 0;
        }
        if (!animate) break;
        animation_21 = object_snapshot->seq;
        {
            value_21 = g_hero.anim_frame; selected_21 = 6;
            if (math_l00_return_argument(animation_21) == 4 && value_21 > 3.0f && value_21 < 16.0f) selected_21 = 5;
            set_hero_animation_pal(selected_21, 4, 7.0f);
            break;
        }
    case HERO_STATE_BRAKE_AT_TARGET_POSITION:
        g_hero.state.control_mode = HERO_MODE_RUN; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        g_hero.ground_speed = cam_get_view_space_vector_length(g_hero.motion.resolved_velocity); vec_copy(g_hero.motion.momentum, g_hero.motion.resolved_velocity);
        if (!animate) break;
        animation_22 = object_snapshot->seq; {
            value_22 = g_hero.anim_frame; selected_22 = 6;
            if (math_l00_return_argument(animation_22) == 4 && value_22 > 3.0f && value_22 < 16.0f) selected_22 = 5;
            set_hero_animation_pal(selected_22, 4, 7.0f);
            break;
        }
    case HERO_STATE_CROUCH:
        g_hero.state.control_mode = HERO_MODE_CROUCH; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        g_hero.ground_speed = vec_length_xy(g_hero.motion.resolved_velocity);
        if (g_hero.ground_speed > PAL_SPEED(PER_SEC(7))) g_hero.ground_speed = PAL_SPEED(PER_SEC(7));
        if (g_hero.on_slip_ground && g_hero.frames_off_ground == 0) { hero_l20_set_move_state_pal(HERO_STATE_SLIP, 1); return 0; }
        g_hero.blink_range = 0x68;
        vec_copy(g_hero.motion.momentum, g_hero.motion.resolved_velocity);
        vec_clamp_length(g_hero.motion.momentum, PAL_SPEED(PER_SEC(7)));
        if (g_hero.motion.forward_speed > PAL_SPEED(PER_SEC(3.5f))) hero_play_sound(9, 0);
        if (animate) {
            if (g_hero.moby->seq == SelectHeroStateAnimation(0)) set_hero_animation_pal(HERO_ANIM_CROUCH, 2, 7.0f);
            else set_hero_animation_pal(HERO_ANIM_CROUCH, 2, 12.0f);
            hero_select_anim_frame(3, 18);
        }
        break;
    case HERO_STATE_PULL_SHOOT:
        g_hero.state.control_mode = HERO_MODE_PULL; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        if (g_statistics_table[13].count < 0xFFFF) g_statistics_table[13].count++;
        if (g_statistics_table[13].last_time < PAL_FRAMES(g_frame_counter)) g_statistics_table[13].last_time = PAL_FRAMES(g_frame_counter);
        g_statistics_table[13].level_mask = (g_statistics_table[13].level_mask | (1u << g_current_map_index)) | 0x80000000u;
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.pull_target->position[0] - g_hero.motion.pos[0],
                                    g_hero.pull_target->position[1] - g_hero.motion.pos[1]);
        g_hero.pull_hook_landed = 0; { if (animate) { set_hero_animation_pal(HERO_ANIM_GRAPPLE_ENTRY, 2, 4.0f); hero_select_anim_frame(10, 14); } break; }
    case HERO_STATE_PULL:
        g_hero.state.control_mode = HERO_MODE_PULL; g_hero.item_use_locked = 1; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        break;
    case HERO_STATE_GRAPPLE_SHOOT:
        g_hero.state.control_mode = HERO_MODE_GRAPPLE; g_hero.camera_id = HERO_CAMERA_SWINGSHOT;
        if (g_statistics_table[13].count < 0xFFFF) g_statistics_table[13].count++;
        if (g_statistics_table[13].last_time < PAL_FRAMES(g_frame_counter)) g_statistics_table[13].last_time = PAL_FRAMES(g_frame_counter);
        g_statistics_table[13].level_mask = (g_statistics_table[13].level_mask | (1u << g_current_map_index)) | 0x80000000u;
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.grapple_target->position[0] - g_hero.motion.pos[0],
                                    g_hero.grapple_target->position[1] - g_hero.motion.pos[1]);
        if (g_hero.state.prev == HERO_STATE_GRIND_JUMP) vec_copy(g_hero.motion.momentum, g_hero.motion.velocity);
        { if (animate) { set_hero_animation_pal(HERO_ANIM_GRAPPLE_ENTRY, 2, 4.0f); hero_select_anim_frame(10, 14); } break; }
    case HERO_STATE_GRAPPLE_PULL:
        g_hero.state.control_mode = HERO_MODE_GRAPPLE; g_hero.camera_id = HERO_CAMERA_SWINGSHOT; g_hero.grapple_pull_speed = 0;
        g_hero.grapple_pull_ending = 0; g_hero.item_use_locked = 1;
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_GRAPPLE, 1, 8.0f); break;
    case HERO_STATE_GRAPPLE_HANG:
        g_hero.state.control_mode = HERO_MODE_GRAPPLE; g_hero.camera_id = HERO_CAMERA_SWINGSHOT; g_hero.item_use_locked = 1;
        g_hero.grapple_pull_speed = 0; g_hero.grapple_pull_ending = 0;
        g_hero.tether_radius = fast_vec_dist(g_hero.motion.pos, g_hero.grapple_target->position);
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_GRAPPLE, 1, 4.0f); break;
    case HERO_STATE_GRAPPLE_SWING:
        g_hero.state.control_mode = HERO_MODE_GRAPPLE_SWING; g_hero.camera_id = HERO_CAMERA_SWINGSHOT;
        if (g_statistics_table[13].count < 0xFFFF) g_statistics_table[13].count++;
        if (g_statistics_table[13].last_time < PAL_FRAMES(g_frame_counter)) g_statistics_table[13].last_time = PAL_FRAMES(g_frame_counter);
        g_statistics_table[13].level_mask = (g_statistics_table[13].level_mask | (1u << g_current_map_index)) | 0x80000000u; g_hero.swing_entry_push = 1;
        g_hero.swing_length_vel = 0; g_hero.item_use_locked = 1; g_hero.swing_target_moby = g_hero.swing_target;
        g_hero.swing_hooked = 0; g_hero.swing_anim_dir = 0; g_hero.swing_push_speed = 0; g_hero.swing_yaw_vel = 0;
        hit_29 = g_hero.swing_target->pvars;
        g_hero.swing_rest_length = hit_29->length;
        if (hit_29->first_max_speed == g_hero.swing_length_vel) hit_29->swing_max_speed = hit_29->max_speed;
        else hit_29->swing_max_speed = hit_29->first_max_speed;
        g_hero.swing_rope_spring_k = PAL_ACCEL(0.025f); g_hero.swing_rope_damping = PAL_ACCEL(0.33f); g_hero.swing_rope_max_speed = PAL_SPEED(PER_SEC(11));
        vec_clear_128((VecQuad *)g_hero.motion.rot_spring_vel); g_hero.grapple_lockout_timer = 33;
        if (hit_29->rope_spring != 0.0f) g_hero.swing_rope_spring_k = hit_29->rope_spring;
        if (hit_29->rope_damping != 0.0f) g_hero.swing_rope_damping = hit_29->rope_damping;
        if (hit_29->rope_max_speed != 0.0f) g_hero.swing_rope_max_speed = hit_29->rope_max_speed;
        g_hero.swing_yaw = fast_arc_tan(g_hero.swing_target_moby->position[0] - g_hero.motion.pos[0],
                                    g_hero.swing_target_moby->position[1] - g_hero.motion.pos[1]);
        g_hero.swing_length = fast_vec_dist(g_hero.motion.pos, g_hero.swing_target_moby->position);
        g_hero.swing_gravity = 0.0108f;
        if (g_hero.state.prev_control_mode == HERO_MODE_JUMP) g_hero.swing_gravity = g_hero.jump_gravity;
        else if (g_hero.state.prev_control_mode == HERO_MODE_FALL) g_hero.swing_gravity = g_hero.fall_state_gravity;
        if (animate) { set_hero_animation_pal(HERO_ANIM_SWING, 0, 9.0f); g_hero.anim_speed = 0.7f; }
        break;
    case HERO_STATE_GRAPPLE_SWING_FALL:
        g_hero.state.control_mode = HERO_MODE_FALL; g_hero.camera_id = HERO_CAMERA_SWINGSHOT;
        vec_clear_128((VecQuad *)g_hero.motion.rot_spring_vel); vec_copy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_FALL, 0, 12.0f); break;
    case HERO_STATE_GRIND: {
        f32 pos[4];
        s32 count;
        f32 value;
        f32 start;
        g_hero.state.control_mode = HERO_MODE_GRIND; g_hero.camera_id = HERO_CAMERA_RAIL; g_hero.blink_range = 0x68; g_hero.grind_direction = 1; g_hero.grind_yaw_offset = -DEG(90); g_hero.rail_off_frames = 0; g_hero.rail_drop_frames = 0; g_hero.grind_anim_variant = 0;
        if (g_hero.state.prev_control_mode != HERO_MODE_GRIND) { g_hero.grind_slope_speed = 0; g_hero.grind_pose = -1; g_hero.grind_base_speed = 0.0f; }
        start = g_hero.rail_seg_frac; g_hero.grind_roll = 0; g_hero.unk_6B4 = 0; g_hero.unk_6BE = 0; g_hero.grind_hook_flying = 0; g_hero.rail_gap_ahead = 0; g_hero.rail_gap_reached = 0; g_hero.rail_jump_queued = 0; count = g_hero.rail_segment; value = start;
        Spline_AdvanceByDistance((s32)g_hero.rail_spline, pos, &count, &value, g_hero.rail_spline_loops, 1.0f);
        FastVecSub(dir, pos, g_hero.motion.pos);
        if (FastVecLength(dir) > 0.001f) {
            vec_scale_to_length(dir, dir, 1.0f);
            if (g_hero.state.prev_control_mode != HERO_MODE_GRIND) g_hero.grind_base_speed = FastVecDot(g_hero.motion.displacement, dir);
        }
        if (g_hero.grind_look_moby) {
            f32 toward = fast_arc_tan(g_hero.grind_look_moby->position[0] - g_hero.motion.pos[0], g_hero.grind_look_moby->position[1] - g_hero.motion.pos[1]);
            if (FastDiffRots(toward, FastAddRotations(g_hero.grind_yaw_offset, fast_arc_tan(dir[0], dir[1]))) > DEG(90)) {
                g_hero.grind_yaw_offset = DEG(90); g_hero.grind_anim_variant = 1;
            }
        }
        if (!animate) break;
        set_hero_animation_pal(g_hero.grind_anim_variant + HERO_ANIM_GRIND, 0, PAL_TO_USA_SPEED(6.0f)); break; }
    case HERO_STATE_LEDGE_HANG_ENTRY:
        g_hero.state.control_mode = HERO_MODE_LEDGE; g_hero.camera_id = HERO_CAMERA_LEDGE;
        g_hero.ledge_pull_gravity = 0.0088f; g_hero.ledge_smoothed_z = g_hero.motion.pos[2];
        if (g_hero.state.prev_control_mode == HERO_MODE_JUMP) { g_hero.ledge_pull_gravity = g_hero.jump_gravity; g_hero.ledge_smoothed_z = g_hero.smoothed_ground_z; }
        g_hero.hide_item = 1; g_hero.item_use_locked = 1;
        if (!animate) break;
        if (g_hero.motion.flat_speed > PAL_SPEED(PER_SEC(3.5f))) set_hero_animation_pal(HERO_ANIM_LEDGE_HANG_ENTRY, 0, 7.0f);
        else set_hero_animation_pal(HERO_ANIM_LEDGE_HANG_ENTRY, 1, 9.0f);
        break;
    case HERO_STATE_LEDGE_HANG:
        g_hero.state.control_mode = HERO_MODE_LEDGE; g_hero.hide_item = 1; g_hero.camera_id = HERO_CAMERA_LEDGE;
        g_hero.item_use_locked = 1; g_hero.blink_range = 0x68;
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_LEDGE_HANG, 0, PAL_TO_USA_SPEED(6.0f)); break;
    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW:
        g_hero.state.control_mode = HERO_MODE_LEDGE; g_hero.camera_id = HERO_CAMERA_LEDGE; g_hero.hide_item = 1; g_hero.item_use_locked = 1;
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_LEDGE_SHIMMY_POSITIVE_YAW, 0, PAL_TO_USA_SPEED(6.0f)); break;
    case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:
        g_hero.state.control_mode = HERO_MODE_LEDGE; g_hero.camera_id = HERO_CAMERA_LEDGE; g_hero.hide_item = 1; g_hero.item_use_locked = 1;
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_LEDGE_SHIMMY_NEGATIVE_YAW, 0, PAL_TO_USA_SPEED(6.0f)); break;
    case HERO_STATE_SLIP:
        g_hero.state.control_mode = HERO_MODE_FALL; g_hero.camera_id = HERO_CAMERA_FOLLOW; vec_copy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_FALL, 0, PAL_TO_USA_SPEED(12.0f)); break;
    case HERO_STATE_FALL: case HERO_STATE_FATAL_FALL:
        g_hero.state.control_mode = HERO_MODE_FALL; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        if (g_hero.state.current == HERO_STATE_FATAL_FALL) {
            g_hero.state.control_mode = HERO_MODE_DYING;
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                if (g_current_map_index == LEVEL_ENDAKO) snd_start_in_slot(17, 0, (s32)g_hero.moby);
                else if (g_current_map_index == LEVEL_ARANOS_PRISON) snd_start_in_slot(21, 0, (s32)g_hero.moby);
            }
        }
        g_hero.fall_state_gravity = 0.0088f;
        g_hero.stickless_decel = PAL_ACCEL(PER_SEC_SQ(7));
        if (g_hero.state.current == HERO_STATE_FATAL_FALL) {
            if (!g_hero.vehicle_mode) g_hero.health.fall_voice_slot = hero_play_sound(14, 0x20);
            g_hero.pivot_rot_x_target = math_random_signed_float_range(PAL_SPEED(PER_SEC(DEG(180))), 0.08726648f);
            g_hero.fatal_fall_tumble_target_y = math_random_signed_float_range(PAL_SPEED(PER_SEC(DEG(180))), 0.08726648f);
        }
        g_hero.blink_range = 0x68; g_hero.state.step = 0;
        vec_copy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
        if (!animate) break;
        if (g_hero.vehicle_mode == HERO_AS_CLANK) { set_hero_animation_pal(CLANK_ANIM_FALL, 0, 7.0f); return 1; }
        if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT) { set_hero_animation_pal(9, 0, 7.0f); return 1; }
        if (g_hero.ground_distance > 1.75f) { set_hero_animation_pal(HERO_ANIM_FALL, 0, PAL_TO_USA_SPEED(12.0f)); g_hero.state.step = 1; break; }
        set_hero_animation_pal(HERO_ANIM_FALL_LOW, 0, 8.0f); break;
    case HERO_STATE_LEVITATOR: {
        s32 n = -2;
        g_hero.state.control_mode = HERO_MODE_LEVITATOR; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        if (g_hero.state.prev != HERO_STATE_HURT) {
            value_37 = g_hero.levitator_next_power; g_hero.levitator_power = 50.0f;
            if (value_37 != 0.0f) { g_hero.levitator_power = value_37; g_hero.levitator_next_power = 0; }
        }
        g_hero.hover_active = 1; g_hero.blink_range = 0x68; g_hero.bob_phase = 0;
        g_hero.levitator_low_frames = 0; g_hero.unk_5A8 = 0; g_hero.unk_5A4 = 0;
        vec_copy(g_hero.motion.velocity, g_hero.motion.displacement); g_hero.levitator_start_frames = 6;
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_PACK_GLIDE, 0, n); break; }
    case HERO_STATE_PACK_GLIDE: {
        s32 n = -2;
        g_hero.state.control_mode = HERO_MODE_GLIDE; g_hero.blink_range = 0x68; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        if (g_hero.motion.full_speed > PAL_SPEED(0.075f)) hero_scale_saved_vectors(PAL_SPEED(0.075f) / g_hero.motion.full_speed);
        g_hero.glide_boost = 0; vec_copy(g_hero.motion.velocity, g_hero.motion.displacement);
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_PACK_GLIDE, 0, n); break; }
    case HERO_STATE_JUMP: case HERO_STATE_RUN_JUMP: case HERO_STATE_PACK_JUMP: case HERO_STATE_HIGH_JUMP: case HERO_STATE_JUMP_12: case HERO_STATE_THRUSTER_JUMP: case HERO_STATE_DOUBLE_JUMP: case HERO_STATE_HELI_JUMP: case HERO_STATE_PACK_LONG_JUMP: case HERO_STATE_WALL_JUMP:
    case HERO_STATE_WATER_JUMP: case HERO_STATE_LEDGE_JUMP: case HERO_STATE_GRIND_JUMP: case HERO_STATE_GRIND_RAIL_TRANSFER: case HERO_STATE_BURN_JUMP: case HERO_STATE_CLANK_JUMP: case HERO_STATE_CLANK_LEDGE_JUMP: case HERO_STATE_GIANT_CLANK_JUMP: case HERO_STATE_QUICKSAND_JUMP:
    case HERO_STATE_MAGNET_JUMP: case HERO_STATE_BOUNCE_JUMP: case HERO_STATE_JUMP_137: case HERO_STATE_JUMP_146:
        if (g_hero.state.current != HERO_STATE_BOUNCE_JUMP && g_hero.ground_moby &&
            (g_hero.ground_moby->oclass == 0x9B9 || g_hero.ground_moby->oclass == 0xF05)) {
            hero_l20_set_move_state_pal(HERO_STATE_BOUNCE_JUMP, 1); return 0;
        }
        if (g_hero.state.current != HERO_STATE_MAGNET_JUMP && g_hero.magnet_mode == 1 && action != HERO_STATE_DOUBLE_JUMP &&
            action != HERO_STATE_BURN_JUMP && !g_hero_l20_lock_flag_b) { hero_l20_set_move_state_pal(HERO_STATE_MAGNET_JUMP, 1); return 0; }
        if (g_hero.state.prev == HERO_STATE_WALL_JUMP && !g_hero.low_wall_jumps) g_hero.wall_jump_count++;
        else g_hero.wall_jump_count = 0;
        if (g_hero.levitator_timer) { hero_l20_set_move_state_pal(HERO_STATE_LEVITATOR, 1); return 0; }
        if (g_hero.jump_lock_timer) {
            g_hero.state.current = g_hero.state.prev; g_hero.state.step = old_step; g_hero.state_timer = g_hero.state.prev_timer;
            return 0;
        }
        g_hero.state.control_mode = HERO_MODE_JUMP;
        if ((u32)(action - 0x28) < 2) g_hero.camera_id = HERO_CAMERA_RAIL; else g_hero.camera_id = HERO_CAMERA_JUMP;
        if (g_hero.state.current == HERO_STATE_JUMP || g_hero.state.current == HERO_STATE_HELI_JUMP || g_hero.state.current == HERO_STATE_THRUSTER_JUMP ||
            (g_hero.state.current == HERO_STATE_HIGH_JUMP && g_hero.state.prev_control_mode != HERO_MODE_JUMP)) {
            old_weapon = g_hero.ground_sound_class;
            hero_play_footstep_sound_dust_pal(old_weapon, 0, 0, 30);
            hero_play_footstep_sound_dust_pal(old_weapon, 1, 0, 30);
        }
        vec_copy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
        if (g_hero.state.current != HERO_STATE_WATER_JUMP && g_hero.in_water && g_hero.motion.pos[2] < g_hero.water_surface_z + 0.5f)
            part_emit_hero_dust_and_debris_pal(3, 0x10, 0);
        if (g_hero.state.current == HERO_STATE_QUICKSAND_JUMP) hero_play_sound(8, 0);
        {
        f32 c510, c514, c4A4;
        g_hero.smoothed_ground_z = g_hero.motion.pos[2];
        g_hero.jump_gravity = 0.011880001f;
        g_hero.velocity_key = -1;
        g_hero.air_speed_step_up = PAL_ACCEL(PER_SEC_SQ(20));
        g_hero.jump_decel = 0.0044f;
        c510 = 2.5f;
        g_hero.jump_from_ice = g_hero.on_ice_ground;
        c514 = 0.5f;
        c4A4 = 0.119f;
        g_hero.jump_max_frames = 67; g_hero.fall_delay_frames = 58; g_hero.air_turn_rate = 0.30019668f;
        g_hero.max_fall_speed = PAL_SPEED(PER_SEC(50)); g_hero.past_jump_apex = 0; g_hero.frames_since_landing = 0;
        g_hero.jump_push = 0;
        g_hero.jump_push_total = 0; g_hero.velocity_keys_active = 0; g_hero.fall_start_distance = c510; g_hero.jump_blocked_ahead = 0; g_hero.jump_allows_items = 0;
        g_hero.can_chain_high_jump = 0; g_hero.can_double_jump = 0;
        g_hero.glide_min_frames = 0; g_hero.jump_anim_retime_scale = c514; g_hero.air_stick_speed = c4A4;
        g_hero.fall_gravity = 0.0f; g_hero.jump_blocks_items = 0;
        g_hero.jump_blocks_grab = 0; g_hero.wall_jump_used = 0;
        }

        if (g_hero.state.current == HERO_STATE_JUMP) {
            g_hero.takeoff_frame = 4; g_hero.jump_capsule_bottom = 0.6f; g_hero.apex_anim_frame = 18.0f; g_hero.target_anim_frame = 30.0f; g_hero.jump_land_anim_frame = 12.0f; g_hero.jump_height_max = 2.3f; g_hero.jump_height = 1.28f; g_hero.jump_height_start = 1.28f; g_hero.jump_allows_items = 1; g_hero.can_chain_high_jump = 1; g_hero.jump_rise_frames = 12; g_hero.can_double_jump = 1; g_hero.fall_gravity = PAL_ACCEL(0.0096525f);

        }
        else if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            g_hero.takeoff_frame = 4; g_hero.jump_capsule_bottom = 0.6f; g_hero.apex_anim_frame = 18.0f; g_hero.target_anim_frame = 30.0f; g_hero.jump_land_anim_frame = 12.0f; g_hero.jump_height = g_hero_l20_state_float_a; g_hero.jump_height_max = g_hero_l20_state_float_a + 0.5f; g_hero.jump_height_start = g_hero_l20_state_float_a; g_hero.jump_rise_frames = 12; g_hero.jump_max_frames = 333; g_hero.fall_start_distance = 300.0f; g_hero.jump_gravity = g_hero_l20_state_float_b * PAL_ACCEL(PER_SEC_SQ(1)); g_hero.glide_min_frames = 1000; g_hero.fall_delay_frames = 1000; g_hero.air_stick_speed = PAL_SPEED(PER_SEC(7));
            if (g_current_map_index == LEVEL_SNIVELAK) g_hero.air_stick_speed = 0.0f;
            moby_trail_start(g_hero.moby, (char *)(&g_hero.trail));
            moby_trail_add_copy((MobyTrail *)(&g_hero.trail), 70, 2, 0.0f);
            moby_trail_add_copy((MobyTrail *)(&g_hero.trail), 35, 4, 0.0f);
            moby_trail_add_copy((MobyTrail *)(&g_hero.trail), 17, 6, 0.0f);

        }
        else if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
            f32 frames18;
            g_hero.takeoff_frame = 2; g_hero.jump_capsule_bottom = 0.6f; g_hero.jump_height = 0.1f; frames18 = 18.0f; g_hero.apex_anim_frame = frames18; g_hero.target_anim_frame = 28.0f; g_hero.jump_land_anim_frame = 14.0f; g_hero.jump_height_max = 0.2f; g_hero.jump_height_start = 0.1f; g_hero.jump_rise_frames = 8;
            if (g_hero.water_depth < 1.25f) {
                g_hero.takeoff_frame = 12; g_hero.jump_height_max = 1.98f;
                g_hero.jump_height_start = 1.95f; g_hero.jump_height = 1.95f;
            } else {
                f32 step = g_hero.jump_push;
                cam_set_view_space_height((V4_F6a70b950 *)g_hero.motion.velocity, (V4_F6a70b950 *)g_hero.motion.velocity, step);
                g_hero.velocity_keys_active = 1; g_hero.velocity_keys_start_frame = 2;
                g_hero.velocity_keys_end_frame = 0x1F; g_hero.keyed_move_target_frame = step; g_hero.keyed_apex_anim_frame = frames18;
                g_hero.keyed_anim_target_frame = 0x21; g_hero.velocity_keys = g_hero_l20_action_data;
            }
            g_hero.jump_blocks_items = 1; g_hero.item_select_blocked = 1;
        }
        else if (g_hero.state.current == HERO_STATE_BURN_JUMP) {
            g_hero.takeoff_frame = 4; g_hero.jump_capsule_bottom = 0.6f;
            g_hero.apex_anim_frame = 18.0f; g_hero.target_anim_frame = 26.0f; g_hero.jump_land_anim_frame = 13.0f;
            g_hero.jump_height_max = 5.55f; g_hero.jump_height = 5.5f;
            g_hero.jump_height_start = 5.5f; g_hero.jump_rise_frames = 2; g_hero.jump_max_frames = 100; g_hero.jump_blocks_items = 1;
            AdjustPlayerHealth_pal(1);
            if (g_hero.state.prev == HERO_STATE_BURN_JUMP || g_hero.state.prev2 == HERO_STATE_BURN_JUMP || g_hero.health.hp == 0) {
                g_hero.sink_jump_count++;
                if (g_hero.sink_jump_count > 2 || g_hero.health.hp == 0) {
                    if (g_current_map_index == LEVEL_MAKTAR_NEBULA && g_hero_special_map_flag) hero_l20_set_move_state_pal(HERO_STATE_ELECTRIC_DEATH, 1);
                    else if (*(s32 *)(((u8 *)g_hero.moby->pclass) + 0x1F0) != 0) hero_l20_set_move_state_pal(HERO_STATE_BURN_DEATH, 1);
                    else hero_l20_set_move_state_pal(HERO_STATE_DYING, 1);
                    return 0;
                }
            } else g_hero.sink_jump_count = 0;
            g_hero.fall_delay_frames = 125; g_hero.jump_gravity = 0.006f;
            g_hero.foot_smoke_timer = 4; g_hero.foot_spark_timer = 3;

        }
        else if (g_hero.state.current == HERO_STATE_QUICKSAND_JUMP) {
            f32 height;
            g_hero.state.control_mode = HERO_MODE_QUICKSAND;
            if (g_hero.motion.pos[2] < g_hero.sink_surface_z) height = g_hero.sink_surface_z - g_hero.motion.pos[2]; else height = g_hero.jump_push;
            g_hero.jump_height = height + 1.7f; g_hero.takeoff_frame = 4; g_hero.jump_capsule_bottom = 0.6f; g_hero.apex_anim_frame = 18.0f; g_hero.target_anim_frame = 30.0f; g_hero.jump_land_anim_frame = 12.0f; g_hero.jump_height_max = height + 1.75f; g_hero.jump_height_start = height + 1.7f; g_hero.jump_rise_frames = 16; g_hero.jump_blocks_items = 1;
        }
        else if (g_hero.state.current == HERO_STATE_GRIND_JUMP) {
            g_hero.takeoff_frame = 4; g_hero.jump_capsule_bottom = 0.8f; g_hero.apex_anim_frame = 18.0f; g_hero.target_anim_frame = 28.0f; g_hero.jump_land_anim_frame = 14.0f; g_hero.jump_height = 2.4f; g_hero.jump_height_max = 2.45f; g_hero.jump_height_start = 2.4f; g_hero.jump_rise_frames = 14; g_hero.state.control_mode = HERO_MODE_GRIND; g_hero.jump_gravity = 0.0108f; g_hero.rail_gap_jump = 0;
            if (g_hero.on_jump_boost_ground) {
                *(VecQuad *)dir = 0;
                g_hero.jump_height = 7.1f; g_hero.jump_height_start = 7.1f; g_hero.jump_height_max = 7.1499996f; g_hero.jump_gravity = PAL_ACCEL(PER_SEC_SQ(14));
                dir[0] = 331.0f; dir[1] = 104.0f; dir[2] = 145.0f;
                if (fast_vec_dist(g_hero.motion.pos, dir) < 10.0f) {
                    g_hero.jump_height += 0.7f; g_hero.jump_height_start += 0.7f; g_hero.jump_height_max += 0.7f;
                }
            }
        }
        else if (g_hero.state.current == HERO_STATE_GRIND_RAIL_TRANSFER) {
            g_hero.jump_height = 2.5f; g_hero.takeoff_frame = 2; g_hero.jump_capsule_bottom = 0.8f; g_hero.apex_anim_frame = 18.0f; g_hero.target_anim_frame = 31.0f; g_hero.jump_land_anim_frame = 14.0f; g_hero.jump_height_max = 2.55f; g_hero.jump_height_start = 2.5f; g_hero.jump_rise_frames = 8; g_hero.state.control_mode = HERO_MODE_GRIND; g_hero.jump_gravity = 0.0096f; g_hero.rail_gap_jump = 0;
        }
        else if (g_hero.state.current == HERO_STATE_RUN_JUMP) {
            g_hero.takeoff_frame = 4; g_hero.jump_capsule_bottom = 0.6f; g_hero.jump_height = 1.0f; g_hero.apex_anim_frame = 18.0f; g_hero.target_anim_frame = 29.0f; g_hero.jump_land_anim_frame = 11.0f; g_hero.jump_height_max = 2.7f; g_hero.jump_height_start = 1.0f; g_hero.jump_rise_frames = 12; g_hero.air_stick_speed = 0.119f; g_hero.jump_allows_items = 1; g_hero.can_chain_high_jump = 1; g_hero.can_double_jump = 1;

        }
        else if (g_hero.state.current == HERO_STATE_MAGNET_JUMP) {
            g_hero.jump_height = 2.7f; g_hero.takeoff_frame = 4; g_hero.jump_allows_items = 1; g_hero.jump_capsule_bottom = 0.6f; g_hero.apex_anim_frame = 18.0f; g_hero.target_anim_frame = 30.0f; g_hero.jump_land_anim_frame = 12.0f; g_hero.jump_height_max = 2.75f; g_hero.jump_height_start = 2.7f; g_hero.jump_rise_frames = 4; g_hero.jump_blocks_items = 1; g_hero.can_chain_high_jump = 0; g_hero.can_double_jump = 0; g_hero.air_stick_speed = 0.13923f;

        }
        else if (g_hero.state.current == HERO_STATE_CLANK_JUMP) {
            g_hero.jump_height = 1.3f; g_hero.takeoff_frame = 2; g_hero.jump_capsule_bottom = 0.6f; g_hero.apex_anim_frame = 15.0f; g_hero.target_anim_frame = 24.0f; g_hero.jump_land_anim_frame = 12.0f; g_hero.jump_height_max = 1.35f; g_hero.jump_height_start = 1.3f; g_hero.jump_rise_frames = 12; g_hero.jump_gravity = PAL_SPEED(PER_SEC_SQ(30)); g_hero.jump_decel = PAL_ACCEL(PER_SEC_SQ(50)); g_hero.air_stick_speed = PAL_SPEED(PER_SEC(2));
        }
        else if (g_hero.state.current == HERO_STATE_JUMP_146) {
            g_hero.jump_height = 2.05f; g_hero.takeoff_frame = 6; g_hero.jump_capsule_bottom = PER_SEC(27);
            switch (g_hero.moby->oclass) {
            case 0xEC0: g_hero.apex_anim_frame = 32.0f; g_hero.target_anim_frame = 37.0f; g_hero.jump_land_anim_frame = 21.0f; break;
            case 0xED4: g_hero.apex_anim_frame = 4.25f; g_hero.target_anim_frame = 8.0f; g_hero.jump_land_anim_frame = 3.5f; break;
            case MOBY_CLASS_RECEIVER_BOT: g_hero.apex_anim_frame = 12.0f; g_hero.target_anim_frame = 17.0f; g_hero.jump_land_anim_frame = 11.0f; break;
            }
            g_hero.jump_height_max = 2.55f; g_hero.jump_height_start = 2.05f;
            g_hero.jump_rise_frames = 4; g_hero.jump_gravity = PAL_SPEED(PER_SEC_SQ(30)); g_hero.jump_decel = PAL_ACCEL(PER_SEC_SQ(37));
            g_hero.air_stick_speed = 0.120000005f;

        }
        else if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
            g_hero.jump_height = 1.9f; g_hero.takeoff_frame = 4; g_hero.jump_capsule_bottom = 0.6f;
            g_hero.apex_anim_frame = 18.0f; g_hero.target_anim_frame = 29.0f; g_hero.jump_land_anim_frame = 10.0f;
            g_hero.jump_height_max = 1.95f; g_hero.jump_height_start = 1.9f; g_hero.jump_rise_frames = 12;
            g_hero.jump_gravity = 0.0044f; g_hero.can_chain_high_jump = 1;
            g_hero.jump_max_frames = 100; g_hero.fall_delay_frames = 75; g_hero.glide_min_frames = 58;

        }
        else if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            g_hero.apex_anim_frame = 18.0f; g_hero.takeoff_frame = 4; g_hero.jump_capsule_bottom = 0.8f;
            g_hero.target_anim_frame = 30.0f; g_hero.jump_land_anim_frame = 11.0f; g_hero.jump_height = 1.5f;
            g_hero.jump_height_max = 1.55f; g_hero.jump_height_start = 1.5f; g_hero.jump_rise_frames = 1;
            actuator_play_pattern(20);
            g_hero.jump_height_max = 0.9f; g_hero.jump_height = 0.4f; g_hero.jump_height_start = 0.4f;
            if (g_hero.motion.platform_speed < PAL_SPEED(PER_SEC(20))) {
                moby_trail_start(g_hero.moby, (char *)(&g_hero.trail));
                moby_trail_add_copy((MobyTrail *)(&g_hero.trail), 40, 2, 0.0f);
                moby_trail_add_copy((MobyTrail *)(&g_hero.trail), 20, 4, 0.0f);
                moby_trail_add_copy((MobyTrail *)(&g_hero.trail), 10, 6, 0.0f);
            }
            g_hero.can_chain_high_jump = 1; g_hero.long_jump_speed = PAL_SPEED(PER_SEC(11.5f));
            if (g_hero.ground_distance > 1.4f) g_hero.long_jump_speed = 0.11400001f;
            g_hero.jump_gravity = 0.0034000003f; g_hero.air_speed_step_up = 0.0176f; g_hero.jump_decel = PAL_ACCEL(PER_SEC_SQ(50));

        }
        else if (g_hero.state.current == HERO_STATE_LEDGE_JUMP) {
            g_hero.takeoff_frame = 8; g_hero.jump_height = 2.0f; g_hero.jump_capsule_bottom = 0.85f;
            g_hero.apex_anim_frame = 20.0f; g_hero.target_anim_frame = 29.0f; g_hero.jump_land_anim_frame = 19.0f;
            g_hero.jump_height_max = 2.05f; g_hero.jump_height_start = 2.0f; g_hero.jump_anim_retime_scale = 1.0f;
            g_hero.jump_gravity = PAL_ACCEL(PER_SEC_SQ(25)); g_hero.jump_rise_frames = 1; g_hero.ledge_jump_speed = 0;
            g_hero.jump_blocks_items = 1; g_hero.hide_item = 1; g_hero.item_use_locked = 1; g_hero.can_chain_high_jump = 1;

        }
        else if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_JUMP) {
            g_hero.takeoff_frame = 11; g_hero.jump_height = 1.55f; g_hero.jump_capsule_bottom = 0.85f; g_hero.apex_anim_frame = 8.0f; g_hero.target_anim_frame = 14.0f; g_hero.jump_land_anim_frame = 14.0f; g_hero.jump_height_max = 1.59f; g_hero.jump_height_start = 1.55f; g_hero.jump_rise_frames = 1; g_hero.ledge_jump_speed = 0; g_hero.jump_gravity = PAL_ACCEL(PER_SEC_SQ(28));
        }
        else if (g_hero.state.current == HERO_STATE_WALL_JUMP) {
            g_hero.takeoff_frame = 7; g_hero.jump_capsule_bottom = 0.6f;
            g_hero.apex_anim_frame = 12.0f; g_hero.target_anim_frame = 20.0f; g_hero.jump_land_anim_frame = 10.0f; g_hero.jump_rise_frames = 10;
            if (g_hero.low_wall_jumps) { g_hero.wall_jump_speed = PAL_SPEED(PER_SEC(4.9f)); g_hero.jump_height_max = 3.35f; g_hero.jump_height_start = 3.3f; }
            else { g_hero.wall_jump_speed = 0.034f; g_hero.jump_height_max = 1.85f; g_hero.jump_height_start = 1.8f; }
            g_hero.jump_blocks_items = 1; g_hero.jump_height = g_hero.jump_height_start; actuator_play_pattern(27);
            g_hero.fall_delay_frames = 67; g_hero.jump_gravity = PAL_ACCEL(PER_SEC_SQ(29));
            vec_copy(g_hero.wall_jump_plane, g_hero.wall_plane); g_hero.wall_jump_used = 1; g_hero.item_select_blocked = 1; g_hero.jump_allows_items = 1;

        }
        else if (g_hero.state.current == HERO_STATE_THRUSTER_JUMP) {
            g_hero.jump_height = 4.0f; g_hero.apex_anim_frame = 26.0f; g_hero.takeoff_frame = 7;
            g_hero.jump_capsule_bottom = 0.6f; g_hero.target_anim_frame = 38.0f; g_hero.jump_land_anim_frame = 18.0f;
            g_hero.jump_height_max = 4.07f; g_hero.jump_height_start = 4.0f; g_hero.jump_rise_frames = 12;
            actuator_play_pattern(20); g_hero.fall_start_distance = 4.5f; g_hero.jump_max_frames = 100;
            g_hero.air_stick_speed = PAL_SPEED(PER_SEC_SQ(114)); g_hero.glide_min_frames = 31;
            if (g_hero.motion.platform_speed < PAL_SPEED(PER_SEC(20))) {
                moby_trail_start(g_hero.moby, (char *)(&g_hero.trail));
                moby_trail_add_copy((MobyTrail *)(&g_hero.trail), 40, 3, 0.0f);
                moby_trail_add_copy((MobyTrail *)(&g_hero.trail), 20, 5, 0.0f);
            }
            g_hero.can_chain_high_jump = 1;

        }
        else if (g_hero.state.current == HERO_STATE_HELI_JUMP) {
            g_hero.jump_height = 1.65f; g_hero.takeoff_frame = 7;
            g_hero.jump_capsule_bottom = 0.6f; g_hero.apex_anim_frame = 50.0f; g_hero.target_anim_frame = 64.0f;
            g_hero.jump_land_anim_frame = 28.0f; g_hero.jump_height_max = 1.7f; g_hero.jump_height_start = 1.65f;
            g_hero.jump_rise_frames = 4; g_hero.fall_start_distance = 4.5f; g_hero.jump_max_frames = 108;
            g_hero.air_stick_speed = PAL_SPEED(PER_SEC(3.3f)); g_hero.glide_min_frames = 71; g_hero.ledge_probe_cooldown = 58; g_hero.velocity_keys_active = 1;
            if (g_is_pal_video) g_hero.velocity_keys_start_frame = 28; else g_hero.velocity_keys_start_frame = 29;
            g_hero.velocity_keys_end_frame = g_hero.velocity_keys_start_frame + 30; g_hero.keyed_move_target_frame = 29.0f;
            g_hero.keyed_apex_anim_frame = 50.0f; g_hero.keyed_anim_target_frame = 72; g_hero.velocity_keys = (u8 *)g_hero_l20_state_data_bytes;
            g_hero.can_chain_high_jump = 1;

        }
        else if (g_hero.state.current == HERO_STATE_DOUBLE_JUMP) {
            f32 run = 0.7f;
            if (g_hero.ground_distance < 2.0f) run = (2.5f - g_hero.ground_distance) * 0.5f + 0.7f;
            g_hero.takeoff_frame = -1; g_hero.jump_capsule_bottom = 0.6f;
            g_hero.apex_anim_frame = 32.0f; g_hero.target_anim_frame = 43.0f; g_hero.jump_land_anim_frame = 19.0f; g_hero.jump_height = run;
            g_hero.jump_height_max = run + 0.05f; g_hero.jump_height_start = run;
            g_hero.jump_rise_frames = 12; g_hero.jump_anim_retime_scale = 1.0f; g_hero.air_stick_speed = 0.095000006f; g_hero.glide_min_frames = 25;

        }
        else if (g_hero.state.current == HERO_STATE_HIGH_JUMP) {
            g_hero.takeoff_frame = 4; g_hero.jump_capsule_bottom = 0.6f; g_hero.apex_anim_frame = 18.0f;
            g_hero.jump_height = 3.2f; g_hero.target_anim_frame = 31.0f; g_hero.jump_land_anim_frame = 24.0f;
            g_hero.jump_height_max = 3.25f; g_hero.jump_height_start = 3.2f; g_hero.jump_rise_frames = 12;
            g_hero.fall_start_distance = 4.5f; g_hero.fall_delay_frames = 42; g_hero.jump_anim_retime_scale = 1.0f; g_hero.jump_blocks_items = 1;
            g_hero.takeoff_yaw = hero_get_recent_float(8); vec_copy(g_hero.takeoff_forward, g_hero.rot_matrix);
            g_hero.high_jump_dir = hero_classify_input_direction(); g_hero.high_jump_drift_yaw = g_hero.motion.move_yaw; vec_copy(g_hero.high_jump_dir_vec, g_hero.motion.move_dir);
            if (g_hero.motion.flat_speed > 0.030000001f) g_hero.air_target_speed = g_hero.motion.flat_speed; else g_hero.air_target_speed = 0.0f;
            g_hero.high_jump_drift_speed = 0.0f; g_hero.jump_allows_items = 1;
            if (g_hero.locked_on && g_hero.stick_magnitude > 0.3f) {
                g_hero.high_jump_drift_yaw = g_hero.lock_yaw; vec_copy(g_hero.high_jump_dir_vec, g_hero.lock_dir);
                g_hero.high_jump_strafes = 1; g_hero.high_jump_drift_speed = PAL_SPEED(PER_SEC(5));
            } else g_hero.high_jump_strafes = 0;
            g_hero.can_chain_high_jump = 1;

        }
        if (g_hero.fall_start_distance == 0.0f) g_hero.fall_start_distance = g_hero.jump_height * 1.5f;
        if (!animate) break;
        if (g_hero.state.current == HERO_STATE_JUMP) { set_hero_animation_pal(HERO_ANIM_JUMP, 0, 4.0f); break; }
        else if (g_hero.state.current == HERO_STATE_MAGNET_JUMP) { set_hero_animation_pal(HERO_ANIM_JUMP, 0, 4.0f); break; }
        else if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) { set_hero_animation_pal(HERO_ANIM_JUMP, 0, 4.0f); break; }
        else if (g_hero.state.current == HERO_STATE_WATER_JUMP) { set_hero_animation_pal(HERO_ANIM_WATER_JUMP, 1, -1.0f); break; }
        else if (g_hero.state.current == HERO_STATE_BURN_JUMP) { set_hero_animation_pal(HERO_ANIM_BURN_JUMP, 0, 3.0f); break; }
        else if (g_hero.state.current == HERO_STATE_QUICKSAND_JUMP) { set_hero_animation_pal(HERO_ANIM_JUMP, 0, 4.0f); break; }
        else if (g_hero.state.current == HERO_STATE_GRIND_JUMP) { set_hero_animation_pal(HERO_ANIM_GRIND_JUMP, 4, 4.0f); break; }
        else if (g_hero.state.current == HERO_STATE_GRIND_RAIL_TRANSFER) {
            s32 turn = 0x1E;
            if (FastDiffRots(g_hero.motion.rot[2], fast_arc_tan(g_hero.rail_point[0] - g_hero.prev_rail_point[0], g_hero.rail_point[1] - g_hero.prev_rail_point[1])) > DEG(90)) turn = 0x1F;
            set_hero_animation_pal(turn, 0, 4.0f); break;
        }
        else if (g_hero.state.current == HERO_STATE_RUN_JUMP) {
            animation_41 = HERO_ANIM_RUN_JUMP; index = FloatToInt(g_hero.anim_frame);
            if (math_l00_return_argument(object_snapshot->seq) == 4) animation_41 = g_hero_l20_animation_remap[index];
            set_hero_animation_pal(animation_41, 0, 4.0f); break;
        }
        else if (g_hero.state.current == HERO_STATE_CLANK_JUMP) { set_hero_animation_pal(CLANK_ANIM_JUMP, 5, 4.0f); break; }
        else if (g_hero.state.current == HERO_STATE_JUMP_146) { frames = 4.0f; animation_41 = 6; { set_hero_animation_pal(animation_41, 5, frames); break; } }
        else if (g_hero.state.current == HERO_STATE_PACK_JUMP) { set_hero_animation_pal(HERO_ANIM_PACK_JUMP, 0, 4.0f); break; }
        else if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state.prev_control_mode == HERO_MODE_JUMP || (g_hero.state.prev == HERO_STATE_CROUCH && g_hero.state_timer < 6)) {
                set_hero_animation_pal(HERO_ANIM_PACK_LONG_JUMP, 0, 7.0f); g_hero.takeoff_frame += 2; break;
            }
            set_hero_animation_pal(HERO_ANIM_PACK_LONG_JUMP, 0, 4.0f); break;
        } else if (g_hero.state.current == HERO_STATE_LEDGE_JUMP) { set_hero_animation_pal(HERO_ANIM_LEDGE_JUMP, 0, 3.0f); break; }
        else if (g_hero.state.current == HERO_STATE_JUMP_137) { set_hero_animation_pal(0x7D, 11, 7.0f); break; }
        else if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_JUMP) { set_hero_animation_pal(CLANK_ANIM_LEDGE_JUMP, 0, 3.0f); break; }
        else if (g_hero.state.current == HERO_STATE_WALL_JUMP) { frames = 6.0f; animation_41 = HERO_ANIM_WALL_JUMP; { set_hero_animation_pal(animation_41, 2, frames); break; } }
        else if (g_hero.state.current == HERO_STATE_THRUSTER_JUMP) { set_hero_animation_pal(HERO_ANIM_THRUSTER_JUMP, 0, 4.0f); break; }
        else if (g_hero.state.current == HERO_STATE_DOUBLE_JUMP) { set_hero_animation_pal(HERO_ANIM_DOUBLE_JUMP, 3, 6.0f); g_hero.anim_speed = PAL_SPEED(0.8f); break; }
        else if (g_hero.state.current == HERO_STATE_HELI_JUMP) { set_hero_animation_pal(HERO_ANIM_HELI_JUMP, 0, 4.0f); break; }
        else if (g_hero.state.current == HERO_STATE_HIGH_JUMP) {
            s32 anim = g_hero.high_jump_dir + 28;
            if (g_cheats[CHEAT_MIRRORED_HERO]) { if (anim == 28) anim = HERO_ANIM_HIGH_JUMP + 1; else if (anim == HERO_ANIM_HIGH_JUMP + 1) anim = HERO_ANIM_HIGH_JUMP; }
            if (g_hero.state.prev_control_mode == HERO_MODE_JUMP) { set_hero_animation_pal(anim, 1, 3.0f); g_hero.takeoff_frame = 1; break; }
            set_hero_animation_pal(anim, 0, 4.0f); break;
        }
        break;
    case HERO_STATE_WRENCH_COMBO: case HERO_STATE_WRENCH_SLAM: case HERO_STATE_WRENCH_THROW: case HERO_STATE_WALLOPER_ATTACK: case HERO_STATE_GLOVE_THROW: case HERO_STATE_CLANK_ATTACK: case HERO_STATE_AIMED_ATTACK: case HERO_STATE_ATTACK_147:
        g_hero.state.control_mode = HERO_MODE_ATTACK;
        if (g_hero.item_mode && (u32)(g_hero.state.current - 0x13) < 3) {
            if (g_progress_statistics[1].count < 0xFFFF) g_progress_statistics[1].count++;
            if (g_progress_statistics[1].last_time < PAL_FRAMES(g_frame_counter)) g_progress_statistics[1].last_time = PAL_FRAMES(g_frame_counter);
            g_progress_statistics[1].level_mask = (g_progress_statistics[1].level_mask | (1u << g_current_map_index)) | 0x80000000u;
            if (g_statistics_table[56].count < 0xFFFF) g_statistics_table[56].count++;
            if (g_statistics_table[56].last_time < PAL_FRAMES(g_frame_counter)) g_statistics_table[56].last_time = PAL_FRAMES(g_frame_counter);
            g_statistics_table[56].level_mask = (g_statistics_table[56].level_mask | (1u << g_current_map_index)) | 0x80000000u;
            hero_setup_attached_object_transform_pal(); g_hero.state.current = g_hero.state.prev; g_hero.state.control_mode = g_hero.state.prev_control_mode;
            break;
        }
        if (action != HERO_STATE_AIMED_ATTACK) g_hero.camera_id = HERO_CAMERA_FOLLOW;
        g_hero.speed_scale = 1.0f; g_hero.heading_locked = 0; g_hero.melee_target = 0; g_hero.wrench_hit_latch = 0;
        switch (g_hero.state.current) {
        case HERO_STATE_WRENCH_SLAM:
            if (g_progress_statistics[0].count < 0xFFFF) g_progress_statistics[0].count++;
            if (g_progress_statistics[0].last_time < PAL_FRAMES(g_frame_counter)) g_progress_statistics[0].last_time = PAL_FRAMES(g_frame_counter);
            g_progress_statistics[0].level_mask = (g_progress_statistics[0].level_mask | (1u << g_current_map_index)) | 0x80000000u;
            g_hero.camera_id = HERO_CAMERA_JUMP; g_hero.attack_record = 4; g_hero.saved_item[0] = 0;
            hero_l00_select_aim_target(8.0f, DEG(60), -1.0f); g_hero.slam_descending = 0;
            if (animate) {
                selected_14 = g_hero.state.prev == HERO_STATE_HIGH_JUMP && g_hero.state.prev_timer < 35 ? 14 : 9;
                set_hero_animation_pal(HERO_ANIM_WRENCH_SLAM, 4, (f32)selected_14);
                animation_14 = hero_get_slot_object(0);
                if (moby_is_class_71((u8 *)animation_14)) anim_start_blended_pal((u8 *)animation_14, 10, 4, selected_14 + 2);
            }
            break;
        case HERO_STATE_WRENCH_THROW:
            if (g_progress_statistics[1].count < 0xFFFF) g_progress_statistics[1].count++;
            if (g_progress_statistics[1].last_time < PAL_FRAMES(g_frame_counter)) g_progress_statistics[1].last_time = PAL_FRAMES(g_frame_counter);
            g_progress_statistics[1].level_mask = (g_progress_statistics[1].level_mask | (1u << g_current_map_index)) | 0x80000000u;
            if (g_statistics_table[56].count < 0xFFFF) g_statistics_table[56].count++;
            if (g_statistics_table[56].last_time < PAL_FRAMES(g_frame_counter)) g_statistics_table[56].last_time = PAL_FRAMES(g_frame_counter);
            g_statistics_table[56].level_mask = (g_statistics_table[56].level_mask | (1u << g_current_map_index)) | 0x80000000u;
            g_hero.attack_record = 3; g_hero.saved_item[0] = 0;
            hero_l00_select_aim_target(14.0f, DEG(30), -1.0f);
            g_hero.wrench_throw_flip = g_hero.wrench_throw_flip == 0;
            if (animate) {
                selected_15 = g_hero.moby->next_seq == HERO_ANIM_WRENCH_THROW ? 2 : 8;
                if (g_hero.state.prev == HERO_STATE_LOOK) selected_15 = 14;
                set_hero_animation_pal(HERO_ANIM_WRENCH_THROW, 0, (f32)selected_15); hero_select_anim_frame(6, 21);
            }
            break;
        case HERO_STATE_AIMED_ATTACK:
            g_hero.attack_record = 3;
            UpdateHeroAimTarget(64.0f, DEG(10), DEG(20));
            if (animate) {
                selected_83 = g_hero.moby->next_seq == HERO_ANIM_WRENCH_THROW ? 2 : 8;
                if (g_hero.state.prev == HERO_STATE_LOOK) selected_83 = 14;
                set_hero_animation_pal(HERO_ANIM_WRENCH_THROW, 0, (f32)selected_83);
            }
            break;
        case HERO_STATE_WALLOPER_ATTACK:
            if ((s32)g_hero.items[0].moby) {
                actuator_play_pattern(19);
                if (animate) {
                    set_hero_animation_pal(HERO_ANIM_WALLOPER_ATTACK, 4, -1.0f);
                    anim_start_blended_pal(g_hero.items[0].moby, 3, 4, -1);
                }
                hero_l00_select_aim_target(11.0f, DEG(50), -1.0f);
            }
            break;
        case HERO_STATE_WRENCH_COMBO:
        if (g_statistics_table[10].count < 0xFFFF) g_statistics_table[10].count++;
        if (g_statistics_table[10].last_time < PAL_FRAMES(g_frame_counter)) g_statistics_table[10].last_time = PAL_FRAMES(g_frame_counter);
        g_statistics_table[10].level_mask = (g_statistics_table[10].level_mask | (1u << g_current_map_index)) | 0x80000000u;
        {
        HeroAttack *entry = &g_hero_l20_action_table[g_hero.attack_record];
        mode = 0; g_hero.saved_item[0] = 0;
        if ((g_hero.state.prev == HERO_STATE_WRENCH_COMBO && (f32)entry->chain_frame > g_hero.anim_frame) ||
            (g_hero.state.prev2 == HERO_STATE_WRENCH_COMBO && g_hero.state_timer + g_hero.state.prev_timer < 22)) mode = (entry->swing + 1) % 3;
        }
        g_hero.attack_record = mode;
        hero_l00_select_aim_target(5.0f, DEG(45), DEG(45));
        if (animate) {
            current = 0;
            if (mode == 0) selected_13 = 4;
            else if (mode == 1) { current = 2; selected_13 = 6; }
            else { current = 4; selected_13 = 6; }
            if (g_hero.heading_locked && mode < 2) {
                if (g_hero.gravity_mode) angle_13 = hero_get_direction_angle_delta(g_hero.melee_target_dir, 0);
                else angle_13 = FastDiffRots(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                selected_13 += FloatToInt(angle_13 * 1.5f);
            }
            current /= 2;
            set_hero_animation_pal(mode + HERO_ANIM_WRENCH_COMBO, current, (f32)selected_13);
            animation_13 = hero_get_slot_object(0);
            if (moby_is_class_71((u8 *)animation_13)) anim_start_blended_pal((u8 *)animation_13, mode + 3, current, selected_13);
        }
        break;
        case HERO_STATE_CLANK_ATTACK: {
            s32 m4d;
            f32 rate = 5.0f;
            HeroAttack *row = &g_hero_l20_action_table[g_hero.attack_record];
            m4d = 0;
            if ((g_hero.state.prev_control_mode == HERO_MODE_ATTACK || (g_hero.state.prev2_control_mode == HERO_MODE_ATTACK && (u32)(g_hero.moby->next_seq - 15) < 2)) &&
                row->kind == 0 && (f32)row->chain_frame > g_hero.anim_frame) m4d = (row->swing + 1) % 2;
            g_hero.attack_record = m4d + 7;
            hero_l00_select_aim_target(5.0f, DEG(45), DEG(45));
            if (animate) set_hero_animation_pal(m4d + CLANK_ANIM_ATTACK, 1, 4.0f);
            break; }
        case HERO_STATE_GLOVE_THROW:
            if (animate) set_hero_animation_pal(HERO_ANIM_GLOVE_THROW, 7, 7.0f);
            if (g_hero.items[0].item_id == ITEM_BOMB_GLOVE && g_hero.throw_target) {
                g_hero.heading_locked = 1;
                g_hero.attack_target_yaw = fast_arc_tan(g_hero.throw_target->position[0] - g_hero.motion.pos[0],
                                            g_hero.throw_target->position[1] - g_hero.motion.pos[1]);
                FastVecSub(g_hero.melee_target_dir, g_hero.throw_target->position, g_hero.motion.pos);
            }
            break;
        case HERO_STATE_ATTACK_147:
            if (g_hero.vehicle_moby->oclass != 0xEC0) break;
            enemy_reset_timer_by_kind_pal(g_hero.moby); set_hero_animation_pal(10, 1, 4.0f);
        }
        break;
    case HERO_STATE_MAGNET_ATTACK:
        g_hero.state.control_mode = HERO_MODE_ATTACK; g_hero.wrench_hit_latch = 0;
        if (g_hero.state.prev == HERO_STATE_MAGNET_ATTACK) g_hero.attack_record = g_hero_l20_action_table[g_hero.attack_record].swing == 0 ? 6 : 5;
        else g_hero.attack_record = 5;
        {
            s32 kind = g_hero_l20_action_table[g_hero.attack_record].swing;
            s32 still;
            u32 object;
            if (!animate) break;
            still = kind == 0;
            set_hero_animation_pal(kind + HERO_ANIM_WRENCH_COMBO, still, 4.0f);
            object = hero_get_slot_object(0);
            if (moby_is_class_71((u8 *)object)) anim_start_blended_pal((u8 *)object, kind + 0xC, still, 4);
        }
        break;
    case HERO_STATE_GRIND_ATTACK:
        g_hero.state.control_mode = HERO_MODE_GRIND; g_hero.wrench_hit_latch = 0;
        if (g_hero.state.prev == HERO_STATE_GRIND_ATTACK) g_hero.attack_record = g_hero.attack_record == 0; else g_hero.attack_record = 0;
        if (!animate) break;
        set_hero_animation_pal(g_hero.attack_record + HERO_ANIM_GRIND_ATTACK, 0, 3.0f);
        {
            u32 object = hero_get_slot_object(0);
            if (moby_is_class_71((u8 *)object)) anim_start_blended_pal((u8 *)object, g_hero.attack_record + 0xC, 0, 3);
        }
        break;
    case HERO_STATE_WALL_BONK:
        g_hero.state.control_mode = HERO_MODE_PUSHBACK; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        g_hero.pushback_yaw = FastAddRotations(g_hero.motion.rot[2], DEG(180));
        FastVecScale(g_hero.pushback_dir, g_hero.rot_matrix, -1.0f); g_hero.ground_speed = PAL_SPEED(0.15f);
        if (!animate) break;
        frames = 7.0f; animation_43 = HERO_ANIM_WALL_BONK; { set_hero_animation_pal(animation_43, 5, frames); break; }
    case HERO_STATE_HURT:
        g_hero.state.control_mode = HERO_MODE_HURT; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        hero_scale_saved_vectors(0.5f); actuator_play_pattern(18); g_hero.hurt_glow_timer = 37;
        vec_copy(g_hero.motion.velocity, g_hero.motion.resolved_velocity); vec_clamp_length(g_hero.motion.velocity, PAL_SPEED(PER_SEC(7)));
        hit_44 = moby_get_hit(g_hero.moby, 1, 0);
        if (hit_44) AdjustPlayerHealth_pal(FloatToInt(hit_44->scale));
        else AdjustPlayerHealth_pal(1);
        g_hero.invulnerable_frames = 64;
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_HURT, 3, -3.0f);
        g_hero.moby->anim_time = g_hero_l20_action_float_table[g_hero.anim_blend_curve][g_hero.anim_blend_step++];
        break;
    case HERO_STATE_SURFACE_HURT:
        g_hero.state.control_mode = HERO_MODE_HURT; g_hero.camera_id = HERO_CAMERA_FOLLOW; hero_scale_saved_vectors(0.5f);
        g_hero.item_use_locked = 1; actuator_play_pattern(18);
        hit_45 = moby_get_hit(g_hero.moby, 8, 0);
        if (hit_45) AdjustPlayerHealth_pal(FloatToInt(hit_45->scale));
        else AdjustPlayerHealth_pal(1);
        g_hero.invulnerable_frames = 64;
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_SURFACE_HURT, 1, -3.0f);
        g_hero.moby->anim_time = g_hero_l20_action_float_table[g_hero.anim_blend_curve][g_hero.anim_blend_step++];
        break;
    case HERO_STATE_QUICKSAND_STUCK:
        g_hero.state.control_mode = HERO_MODE_QUICKSAND; g_hero.camera_id = HERO_CAMERA_FOLLOW; g_hero.sink_jump_count++;
        hero_play_sound(7, 0);
        g_hero.platform_moby = 0; g_hero.target_speed = 0; g_hero.ground_speed = 0; g_hero.blink_range = 0x68;
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_QUICKSAND, 0, 7.0f); break;
    case HERO_STATE_DEADLY_GROUND_SINK:
        g_hero.state.control_mode = HERO_MODE_QUICKSAND; g_hero.collision_off_frames = 10000; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        hero_play_sound(7, 0);
        g_hero.blink_range = 0x68;
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_QUICKSAND, 0, 7.0f); break;
    case HERO_STATE_BURN_DEATH:
        g_hero.state.control_mode = HERO_MODE_DYING; g_hero.sink_surface_z = g_hero.ground_z; g_hero.collision_off_frames = 10000;
        g_hero.health.hp = 0; g_hero.camera_id = HERO_CAMERA_FOLLOW; hero_play_sound(7, 0);
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_QUICKSAND, 0, 7.0f); break;
    case HERO_STATE_CLANK_BURN_DEATH:
        g_hero.state.control_mode = HERO_MODE_DYING; g_hero.collision_off_frames = 10000; g_hero.sink_surface_z = g_hero.ground_z;
        g_hero.camera_id = HERO_CAMERA_FOLLOW; g_hero.health.hp = 0;
        { Moby *moby = g_hero.own_moby; vec_copy(moby->position, &g_hero.motion);
        PlayMobySound(7, 0, moby); }
        if (!animate) break;
        set_hero_animation_pal(CLANK_ANIM_BURN_DEATH, 0, 7.0f); break;
    case HERO_STATE_CLANK_IDLE:
        g_hero.state.control_mode = HERO_MODE_IDLE; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        if (g_hero.on_slip_ground && g_hero.frames_off_ground == 0) { hero_l20_set_move_state_pal(HERO_STATE_CLANK_SLIP, 1); return 0; }
        if (!animate) break;
        set_hero_animation_pal(CLANK_ANIM_IDLE, 0, 7.0f); break;
    case HERO_STATE_CLANK_GLIDE:
        g_hero.state.control_mode = HERO_MODE_GLIDE; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        if (g_hero.motion.full_speed > PAL_SPEED(0.075f)) hero_scale_saved_vectors(PAL_SPEED(0.075f) / g_hero.motion.full_speed);
        vec_copy(g_hero.motion.velocity, g_hero.motion.displacement);
        if (!animate) break;
        set_hero_animation_pal(CLANK_ANIM_GLIDE, 0, PAL_TO_USA_SPEED(12.0f)); break;
    case HERO_STATE_CLANK_FALL:
        g_hero.state.control_mode = HERO_MODE_FALL; g_hero.stickless_decel = PAL_ACCEL(PER_SEC_SQ(7)); g_hero.camera_id = HERO_CAMERA_FOLLOW;
        vec_copy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
        if (!animate) break;
        set_hero_animation_pal(CLANK_ANIM_FALL, 0, 7.0f); break;
    case 0x44:
        g_hero.state.control_mode = HERO_MODE_FALL; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_RUN, 0, 7.0f); break;
    case HERO_STATE_CLANK_SLIP:
        g_hero.state.control_mode = HERO_MODE_FALL; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        vec_copy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
        if (!animate) break;
        set_hero_animation_pal(CLANK_ANIM_FALL, 0, PAL_TO_USA_SPEED(12.0f)); break;
    case HERO_STATE_CLANK_HURT:
        g_hero.state.control_mode = HERO_MODE_HURT; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        hero_scale_saved_vectors(0.5f);
        vec_copy(g_hero.motion.velocity, g_hero.motion.resolved_velocity); vec_clamp_length(g_hero.motion.velocity, PAL_SPEED(PER_SEC(5)));
        AdjustPlayerHealth_pal(1);
        g_hero.hurt_glow_timer = 37; g_hero.invulnerable_frames = 42;
        if (!animate) break;
        set_hero_animation_pal(CLANK_ANIM_HURT, 3, -3.0f);
        g_hero.moby->anim_time = g_hero_l20_action_float_table[g_hero.anim_blend_curve][g_hero.anim_blend_step++];
        break;
    case HERO_STATE_CLANK_RUN:
        if (g_hero.on_slip_ground && g_hero.frames_off_ground == 0) { hero_l20_set_move_state_pal(HERO_STATE_CLANK_SLIP, 1); return 0; }
        g_hero.state.control_mode = HERO_MODE_RUN; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        g_hero.ground_speed = vec_length_xy(g_hero.motion.resolved_velocity);
        if (g_hero.state.prev == HERO_STATE_STOP) g_hero.ground_speed = 0;
        if (g_hero.state.prev_control_mode == HERO_MODE_IDLE) g_hero.ground_speed = vec_length_xy(g_hero.motion.momentum);
        g_hero.run_turning = 0; g_hero.run_quick_turn = 0;
        if (!animate) break;
        set_hero_animation_pal(CLANK_ANIM_WALK, 0, 7.0f); break;
    case HERO_STATE_CLANK_DYING:
        g_hero.state.control_mode = HERO_MODE_DYING; g_hero.camera_id = HERO_CAMERA_FOLLOW; g_hero.health.hp = 0;
        vec_copy(g_hero.motion.momentum, g_hero.motion.resolved_velocity);
        if (!animate) break;
        set_hero_animation_pal(CLANK_ANIM_DYING, 0, PAL_TO_USA_SPEED(12.0f)); break;
    case HERO_STATE_CLANK_LEDGE_HANG_ENTRY:
        g_hero.state.control_mode = HERO_MODE_LEDGE; g_hero.camera_id = HERO_CAMERA_LEDGE;
        g_hero.ledge_pull_gravity = PAL_ACCEL(0.0033333334f); g_hero.ledge_smoothed_z = g_hero.motion.pos[2];
        if (g_hero.state.prev_control_mode == HERO_MODE_JUMP) { g_hero.ledge_pull_gravity = g_hero.jump_gravity; g_hero.ledge_smoothed_z = g_hero.smoothed_ground_z; }
        if (!animate) break;
        set_hero_animation_pal(CLANK_ANIM_LEDGE_HANG_ENTRY, 14, 6.0f); break;
    case HERO_STATE_CLANK_LEDGE_HANG:
        g_hero.state.control_mode = HERO_MODE_LEDGE; g_hero.camera_id = HERO_CAMERA_LEDGE;
        if (!animate) break;
        set_hero_animation_pal(CLANK_ANIM_LEDGE_HANG, 0, PAL_TO_USA_SPEED(6.0f)); break;
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90:
        g_hero.state.control_mode = HERO_MODE_LEDGE; g_hero.camera_id = HERO_CAMERA_LEDGE;
        if (!animate) break;
        set_hero_animation_pal(CLANK_ANIM_LEDGE_SHIMMY_YAW_PLUS_90, 0, PAL_TO_USA_SPEED(6.0f)); break;
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_MINUS_90:
        g_hero.state.control_mode = HERO_MODE_LEDGE; g_hero.camera_id = HERO_CAMERA_LEDGE;
        if (!animate) break;
        set_hero_animation_pal(CLANK_ANIM_LEDGE_SHIMMY_YAW_MINUS_90, 0, PAL_TO_USA_SPEED(6.0f)); break;
    case 0x8D:
        g_hero.state.control_mode = HERO_MODE_IDLE; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        if (g_hero.on_slip_ground && g_hero.frames_off_ground == 0) { hero_l20_set_move_state_pal(HERO_STATE_RECEIVER_BOT_SLIP, 1); return 0; }
        if (!animate) break;
        set_hero_animation_pal(13, 0, 7.0f); break;
    case 0x8F:
        g_hero.state.control_mode = HERO_MODE_FALL; g_hero.stickless_decel = PAL_ACCEL(PER_SEC_SQ(7)); g_hero.camera_id = HERO_CAMERA_FOLLOW;
        vec_copy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
        if (!animate) break;
        set_hero_animation_pal(9, 0, 7.0f); break;
    case 0x94:
        g_hero.state.control_mode = HERO_MODE_FALL; g_hero.camera_id = HERO_CAMERA_FOLLOW; vec_copy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
        if (!animate) break;
        set_hero_animation_pal(9, 0, PAL_TO_USA_SPEED(12.0f)); break;
    case 0x90:
        g_hero.state.control_mode = HERO_MODE_HURT; g_hero.camera_id = HERO_CAMERA_FOLLOW; hero_scale_saved_vectors(0.5f);
        vec_copy(g_hero.motion.velocity, g_hero.motion.resolved_velocity); vec_clamp_length(g_hero.motion.velocity, PER_SEC(6)); g_hero.invulnerable_frames = 42;
        if (!animate) break;
        set_hero_animation_pal(7, 3, -3.0f);
        g_hero.anim_speed = 2.0f;
        g_hero.moby->anim_time = g_hero_l20_action_float_table[g_hero.anim_blend_curve][g_hero.anim_blend_step++];
        break;
    case 0x8E:
        if (g_hero.on_slip_ground && g_hero.frames_off_ground == 0) { hero_l20_set_move_state_pal(HERO_STATE_RECEIVER_BOT_SLIP, 1); return 0; }
        g_hero.state.control_mode = HERO_MODE_RUN; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        g_hero.ground_speed = vec_length_xy(g_hero.motion.resolved_velocity); g_hero.run_turning = 0; g_hero.run_quick_turn = 0;
        if (g_hero.state.prev_control_mode == HERO_MODE_IDLE) g_hero.ground_speed = vec_length_xy(g_hero.motion.momentum);
        if (!animate) break;
        set_hero_animation_pal(14, 0, 7.0f); break;
    case HERO_STATE_RECEIVER_BOT_DYING:
        g_hero.state.control_mode = HERO_MODE_DYING; g_hero.camera_id = HERO_CAMERA_FOLLOW; hero_reset_speeds_and_vectors();
        if (g_hero.move_lock_timer == 0 && g_hero.state.prev != HERO_STATE_RECEIVER_BOT_DYING) {
            hit_52 = g_hero.moby->pvars; g_hero.move_lock_timer = 37;
            selected_52 = enemy_get_kind_index(object_snapshot);
            SpawnExplosionEffects_pal(object_snapshot, g_effect_color_table, 0, 2.0f, (f32)hit_52[0x35], 5, 2, 9,
                          6.0f, 4.0f, 9.0f, 1.1f, selected_52, 0.0f, 1, 1, -2, 0, 0x00850001);
            g_hero.hide_hero = 1;
        }
        break;
    case HERO_STATE_GRIND_HURT:
        g_hero.state.control_mode = HERO_MODE_GRIND; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        if (!g_hero.rail_off_frames) {
            if (g_hero.hurt_moby) { AdjustPlayerHealth_pal(FloatToInt(g_hero.hurt_moby->scale)); g_hero.hurt_moby = 0; }
            else AdjustPlayerHealth_pal(1);
        }
        hero_play_sound(20, 0);
        if (g_hero.health.hp < 1) {
            angle_53 = FastAddRotations(fast_arc_tan(g_hero.motion.velocity[0], g_hero.motion.velocity[1]), DEG(180));
            angle_53 = FastAddRotations(angle_53, math_random_signed_float_range(DEG(30), DEG(35)));
            g_hero.motion.resolved_velocity[0] = FastCos(angle_53) * g_hero.grind_speed * 0.7f;
            g_hero.motion.resolved_velocity[1] = FastSin(angle_53) * g_hero.grind_speed * 0.7f; g_hero.motion.resolved_velocity[2] = 0.09f;
            if (g_hero.rail_off_frames > 12 && g_hero.health.hp < 2) g_hero.health.hp = 2;
            g_hero.moby->hit_slot = 255; hero_l20_set_move_state_pal(HERO_STATE_HURT, 1); g_hero.rail_grab_lockout = 125; g_hero.ledge_probe_cooldown = 58;
            return 0;
        }
        g_hero.invulnerable_frames = 64; g_hero.grind_recoil_speed = PAL_SPEED(PER_SEC(2.5f));
        if (g_hero.grind_base_speed > PAL_SPEED(PER_SEC(2.5f))) g_hero.grind_base_speed = PAL_SPEED(PER_SEC(2.5f));
        g_hero.grind_slope_speed = 0; vec_clear_128((VecQuad *)g_hero.motion.velocity); vec_clear_128((VecQuad *)g_hero.motion.displacement);
        g_hero.motion.resolved_velocity[2] = g_hero.motion.velocity[2] = PAL_SPEED(PER_SEC(11));
        if (!animate) break;
        frames = -3.0f; animation_53 = HERO_ANIM_HURT; { set_hero_animation_pal(animation_53, 2, frames); break; }
    case HERO_STATE_VISIBOMB:
        g_hero.state.control_mode = HERO_MODE_NO_CONTROL; g_hero.item_use_locked = 1; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        set_hero_animation_pal(SelectHeroStateAnimation(0), 0, 8.0f); break;
    case HERO_STATE_LOOK_WITH_WEAPON:
        g_hero.camera_id = HERO_CAMERA_LOOK_WITH_WEAPON; g_hero.state.control_mode = HERO_MODE_IDLE;
        if (math_l00_return_argument(g_hero.moby->seq) == SelectHeroStateAnimation(0)) break;
        set_hero_animation_pal(SelectHeroStateAnimation(0), 0, 4.0f); break;
    case HERO_STATE_STAND_STILL_30:
        g_hero.state.control_mode = HERO_MODE_NO_CONTROL; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        set_hero_animation_pal(SelectHeroStateAnimation(0), 0, 8.0f); break;
    case HERO_STATE_STAND_STILL:
        g_hero.state.control_mode = HERO_MODE_NO_CONTROL; g_hero.item_use_locked = 1; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        cancel_hero_item_animation_pal();
        if (!animate) break;
        set_hero_animation_pal(SelectHeroStateAnimation(0), 0, 8.0f); break;
    case HERO_STATE_ITEM_RELEASE_WAIT_38:
        g_hero.state.control_mode = HERO_MODE_ITEM_RELEASE_WAIT; g_hero.camera_id = HERO_CAMERA_FOLLOW;
        set_hero_animation_pal(SelectHeroStateAnimation(0), 0, 8.0f); break;
    case HERO_STATE_RIDE:
        g_hero.state.control_mode = HERO_MODE_NO_CONTROL; g_hero.camera_id = HERO_CAMERA_FOLLOW; g_hero.item_select_blocked = 1;
        g_hero.tilt_disabled = 1; g_hero.item_use_locked = 1; moby_trail_end((SmallSlotReset128Owner *)(&g_hero.wrench_trail));
        if (!animate) break;
        set_hero_animation_pal(SelectHeroStateAnimation(0), 0, -1.0f); break;
    case HERO_STATE_BEAM_HELD:
        g_hero.state.control_mode = HERO_MODE_NO_CONTROL; g_hero.camera_id = HERO_CAMERA_FOLLOW; g_hero.item_select_blocked = 1; g_hero.item_use_locked = 1;
        vec_clear_128((VecQuad *)g_hero.motion.velocity);
        if (!animate) break;
        set_hero_animation_pal(HERO_ANIM_FALL, 0, -1.0f); break;
    case HERO_STATE_CRANK:
        g_hero.state.control_mode = HERO_MODE_NO_CONTROL; g_hero.item_select_blocked = 1; g_hero.item_use_locked = 1;
        set_hero_animation_pal(HERO_ANIM_CRANK, 2, 7.0f);
        {
            u8 *held = g_hero.items[0].moby;
            if (moby_is_class_71(held)) anim_start_blended_pal(held, 11, 2, 11);
        }
        break;
    case 0x60: case HERO_STATE_CUTSCENE:
        g_hero.state.control_mode = HERO_MODE_CUTSCENE; g_hero.item_use_locked = 1;
        moby_trail_end((SmallSlotReset128Owner *)(&g_hero.wrench_trail)); cancel_hero_item_animation_pal();
        if (animate) set_hero_animation_pal(SelectHeroStateAnimation(0), 0, -1.0f);
        break;
    default:
        break;
    }
    if (was_gliding && !g_hero.item_select_blocked) g_hero.restore_item[0] = ITEM_PLAIN_PACK;
    if (g_hero.magnet_mode == 0 && g_hero.items[1].item_id == ITEM_GRAVITY_BOOTS && g_hero.saved_item[1]) g_hero.restore_item[1] = ITEM_PLAIN_PACK;
    if ((u32)(g_hero.state.control_mode - 13) > 2 && (g_hero.state.current != HERO_STATE_FALL || g_hero.state.prev != HERO_STATE_GRAPPLE_PULL) &&
        g_hero.items[1].item_id == ITEM_GRINDBOOTS && g_hero.saved_item[1]) g_hero.restore_item[1] = ITEM_PLAIN_PACK;
    if (g_hero.state.control_mode == HERO_MODE_DYING) { cancel_hero_item_animation_pal(); g_hero.item_use_locked = 1; }
    if ((!hero_is_in_special_kind_or_mode() || g_hero.state.control_mode == HERO_MODE_WATER_SURFACE) &&
        (g_hero.water_surface_z < g_camera_l20_state.pos[2] || g_hero.state.control_mode == HERO_MODE_IDLE)) g_camera_l20_state.in_water = 0;
    if (g_hero.state.control_mode != g_hero.state.prev_control_mode) hero_clear_tracked_slots();
    g_hero.state_timer = 0;
    g_hero.step_frames = 0;
    if (g_hero.state.control_mode != g_hero.state.prev_control_mode) g_hero.control_mode_timer = 0;
    g_hero.anim_seq_frames = 0;
    return 1;
}
