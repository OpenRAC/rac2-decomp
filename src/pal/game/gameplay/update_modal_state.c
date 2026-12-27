#include "names.h"
/* UpdateModalState_pal, the PAL copy of UpdateModalState: the same C at 50 Hz timings, where
 * the mode 1 accept path also runs when g_save_menu_flags & (SAVE_FLAG_SAVED | SAVE_FLAG_AUTO_SAVE_OFF) and menu_get_pending_value_pal() hold,
 * and clears those flags with menu_take_pending_value_pal() before closing.
 * It needs its own unit: -O2 -G8 -ffunction-sections -frac2-zero-ti-por
 * (config/cflags.txt). g_spherical_world_center's sda declaration gives retail's repeated
 * lui/addiu; *(unsigned char *)g_hero.vehicle_mode, g_message_panel_flags and g_save_packet_buffer need absolute addressing;
 * g_last_map_index uses an incomplete sda view for its absolute store macro.
 * math_step_value_toward_target returns float; hud_set_slot_contents and UpdateSoundVoices_pal return int.
 * In USA v1.01 g_weapon_wheel_min_frames is 0x1A8A44 in the boot and 0x1A8D94 in every level, where
 * visibomb_missile_watcher_update uses the name g_underwater_alt for a different word at 0x1A8A44.
 */

#include "common.h"
#include "enums/message_mode.h"
#include "enums/save_screen.h"
#include "structs/usage_stat.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "enums/game_mode.h"
#include "structs/memcard.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/save.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/ui.h"
#include "structs/menu.h"
#include "game/particles.h"
#include "game/camera.h"
#include "game/render.h"
#include "globals/modal_state.h"
#include "pal_frames.h"

typedef struct CameraObject CameraObject;
struct CameraObject {
    char reserved00[0x64];
    void (*update)(CameraObject *);
    char reserved68[0x42];
    short kind;
    char reserved_ac[0x54];
};

extern ModalState g_modal_state;
extern int g_occl_fallback_mode;
extern int g_save_menu_screen;
extern int g_save_menu_flags;
extern int g_menu_panel_active;
extern int g_menu_panel_flag;
extern MenuSystem g_menu_system;
extern UsageStat g_subtitle_history[];
extern unsigned char g_render_flag_byte;
extern int g_level_is_over __attribute__((sda));
extern int g_last_map_index[] __attribute__((sda));
extern int g_modal_distance __attribute__((sda));
extern float g_modal_speed_scale __attribute__((sda));
extern CameraSystem g_camera;
extern float g_spherical_world_center[4] __attribute__((sda));
extern unsigned char g_cheat_mirrored_levels;
extern int g_current_map_index;
extern CameraObject *g_moby_pool_start;
extern CameraObject *g_moby_pool_end;
extern int g_modal_counter __attribute__((sda));
extern int g_weapon_wheel_min_frames __attribute__((sda));
extern int g_modal_clear_flag __attribute__((sda));
extern int g_modal_timer __attribute__((sda));
extern int g_widescreen_flag;

extern int UpdateSoundVoices_pal(void);
extern int menu_get_pending_value_pal(void);
extern int menu_take_pending_value_pal(void);
extern void save_load_game_data_reset_menu_pal(void);
extern void level_restart_keep_progress_pal(int);
extern void cam_update_follow_rotation_pal(char *, int);
extern void cam_apply_stick_roll_pal(float *);
extern void weapon_wheel_init(unsigned char *);
extern void UpdateRadialMenuSelection();
extern int DrawRadialSelectorPanel();
extern void resident_notice_timers_update(void);
extern void level_forward_value_b_pal(int);
extern void request_set_setting_b_pal(int);

/* Run the active modal dialog, camera return, or display-confirmation phase. */
void UpdateModalState_pal(void)
{
    float delta[4], target[4], transform[16];
    float distance;
    ModalState *phaseDialog;
    PadState *saveInput;

    UpdateSoundVoices_pal();
    g_occl_fallback_mode = g_modal_state.game_state;
    if (g_modal_state.countdown)
        --g_modal_state.countdown;
    if (g_modal_state.timer)
        --g_modal_state.timer;
    switch (g_modal_state.mode) {
    case MESSAGE_SAVING:
        ++g_modal_state.elapsed;
        if (g_modal_state.elapsed > PAL_FRAMES(90) && g_modal_state.input_delay)
            --g_modal_state.input_delay;
        if (g_save_menu_screen == SAVE_SCREEN_CARD_REMOVED) {
            game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_STAYS, MESSAGE_MEMORY_CARD, 0, 0);
            break;
        }
        if (g_modal_state.elapsed >= PAL_FRAMES(121) && (g_pad_state.pressed & PAD_CROSS)) {
            if (!g_subtitle_history[11].count)
                g_subtitle_history[11].count = 1;
            { game_mode_end(0, 0); break; }
        }
        break;
    case MESSAGE_SAVE_FAILED:
        ++g_modal_state.elapsed;
        if (g_modal_state.elapsed > PAL_FRAMES(30) && g_modal_state.input_delay)
            --g_modal_state.input_delay;
        if (!g_modal_state.input_delay && (g_pad_state.pressed & PAD_CROSS)) {
            g_save_menu_flags &= ~SAVE_FLAG_ERROR_SHOWN;
            g_memcard_state.save_requests = 0;
            { level_restart_keep_progress_pal(-1); load_data_and_setup_callback(); break; }
        }
        break;
    case MESSAGE_CARD_REMOVED:
        ++g_modal_state.elapsed;
        if (g_modal_state.elapsed > PAL_FRAMES(30) && g_modal_state.input_delay)
            --g_modal_state.input_delay;
        if (!g_modal_state.input_delay && (g_pad_state.pressed & PAD_CROSS)) {
            g_memcard_state.save_requests = 0;
            { level_restart_keep_progress_pal(-1); load_data_and_setup_callback(); break; }
        }
        break;
    case MESSAGE_60HZ:
        switch (g_modal_state.phase) {
        case 0:
            if (!g_modal_state.countdown)
                g_modal_state.phase = 1;
            break;
        case 1:
            if (g_pad_state.pressed & PAD_TRIANGLE)
                { game_mode_end(0, 0); break; }
            if (g_pad_state.pressed & PAD_CROSS) {
                FadeToBlack(4);
                g_render_flag_byte = 0;
                g_modal_state.phase = 2;
                g_modal_state.elapsed = PAL_FRAMES(600);
            }
            break;
        case 2:
            if (!g_modal_state.elapsed || --g_modal_state.elapsed == 0) {
                g_render_flag_byte = 1;
                g_modal_state.phase = 3;
                break;
            }
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                FadeToBlack(4);
                g_render_flag_byte = 1;
                { game_mode_end(0, 0); break; }
            } else if (g_pad_state.pressed & PAD_CROSS) {
                g_render_flag_byte = 0;
                { game_mode_end(0, 0); break; }
            }
            break;
        case 3:
            if (!(g_pad_state.pressed & PAD_CROSS))
                break;
        default:
            { game_mode_end(0, 0); break; }
        }
        break;
    case MESSAGE_MEMORY_CARD:
        ++g_modal_state.elapsed;
        if (g_modal_state.elapsed > PAL_FRAMES(30) && g_modal_state.input_delay)
            --g_modal_state.input_delay;
        if (flag_get_word() || ((g_save_menu_flags & (SAVE_FLAG_SAVED | SAVE_FLAG_AUTO_SAVE_OFF)) && menu_get_pending_value_pal())) {
            if (!(g_pad_state.pressed & PAD_CROSS))
                break;
            flag_clear_word();
            g_save_menu_flags &= ~(SAVE_FLAG_ERROR_SHOWN | SAVE_FLAG_SAVED | SAVE_FLAG_AUTO_SAVE_OFF);
            menu_take_pending_value_pal();
            menu_clear_counter();
            { game_mode_end(0, 0); break; }
        }
        switch (g_save_menu_screen) {
        case SAVE_SCREEN_CARD_REMOVED:
            if (!g_modal_state.input_delay && (g_pad_state.pressed & PAD_CROSS)) {
                g_modal_state.result = 2;
                g_save_menu_flags &= ~SAVE_FLAG_CARD_REMOVED;
                { game_mode_end(0, 0); break; }
            }
            break;
        case SAVE_SCREEN_ASK_FORMAT:
            if (!g_modal_state.input_delay && (g_pad_state.pressed & PAD_CIRCLE)) {
                g_save_menu_flags |= SAVE_FLAG_SAID_FORMAT;
                g_modal_state.result = 2;
                break;
            }
            if (g_modal_state.countdown || !(g_pad_state.pressed & PAD_TRIANGLE))
                break;
            if (g_menu_panel_flag) {
                g_modal_state.result = 2;
                { level_restart_keep_progress_pal(-1); load_data_and_setup_callback(); break; }
            }
            g_save_menu_flags |= SAVE_FLAG_SAID_NO;
            if (!menu_is_known_screen_active())
                g_save_menu_flags &= ~SAVE_FLAG_SAVE_PAGE;
            g_save_menu_flags &= ~SAVE_FLAG_LOAD_PAGE;
            g_modal_state.result = 1;
            if (!g_menu_panel_active) {
                game_mode_end(0, 0);
                break;
            }
            break;
        case SAVE_SCREEN_ASK_CREATE:
            if (!g_modal_state.input_delay && (g_pad_state.pressed & PAD_CIRCLE)) {
                g_save_menu_flags |= SAVE_FLAG_SAID_CREATE;
                g_modal_state.result = 2;
                break;
            }
            if (g_modal_state.countdown || !(g_pad_state.pressed & PAD_TRIANGLE))
                break;
            if (g_menu_panel_flag) {
                g_modal_state.result = 2;
                { level_restart_keep_progress_pal(-1); load_data_and_setup_callback(); break; }
            }
            g_save_menu_flags |= SAVE_FLAG_SAID_NO;
                g_save_menu_flags &= ~SAVE_FLAG_SAVE_PAGE;
                g_save_menu_flags &= ~SAVE_FLAG_LOAD_PAGE;
            g_modal_state.result = 1;
            if (!g_menu_panel_active)
                { game_mode_end(0, 0); break; }
            break;
        case SAVE_SCREEN_LOAD_FAILED:
            if (g_modal_state.input_delay || !(g_pad_state.pressed & PAD_CROSS))
                break;
            g_save_menu_flags &= ~SAVE_FLAG_ERROR_SHOWN;
                g_save_menu_flags &= ~SAVE_FLAG_AUTO_SAVE_OFF;
                g_save_menu_flags &= ~SAVE_FLAG_SAVE_PAGE;
                g_save_menu_flags &= ~SAVE_FLAG_LOAD_PAGE;
            g_modal_state.result = 2;
            if (!g_menu_panel_active) {
                if (menu_get_saved_value()) {
                    save_load_packet((int *)g_menu_system.unk_0F0);
                    game_mode_end(0, 0);
                } else {
                    g_memcard_state.save_requests = 0;
                    g_last_map_index[0] = -1;
                    g_level_is_over = 1;
                }
                break;
            }
            game_mode_end(0, 0);
            break;
        case SAVE_SCREEN_FORMAT_FAILED:
        case SAVE_SCREEN_CREATE_FAILED:
        case SAVE_SCREEN_SAVE_FAILED:
            if (g_modal_state.pending > 0) {
                if (--g_modal_state.pending <= 0) {
                    if (g_memcard_state.card[0].type == CARD_TYPE_PS2) {
                        if (!g_memcard_state.card[0].result) {
                            g_save_menu_screen = SAVE_SCREEN_CARD_FOUND;
                        } else if (g_memcard_state.card[0].result == MC_NEW_CARD) {
                            g_save_menu_screen = SAVE_SCREEN_CARD_FOUND;
                            g_memcard_state.card[0].result = 0;
                        } else if (g_memcard_state.card[0].result == MC_NO_FORMAT) {
                            g_save_menu_screen = SAVE_SCREEN_INSERT_GAME_CARD;
                        } else {
                            g_save_menu_screen = SAVE_SCREEN_NO_SAVE_FILE;
                        }
                        game_mode_end(0, 0);
                    } else {
                        g_modal_state.result = 2;
                        menu_clear_confirm_pending();
                        level_restart_keep_progress_pal(-1);
                        load_data_and_setup_callback();
                    }
                    break;
                }
            } else {
                if (g_modal_state.input_delay || !(g_pad_state.pressed & PAD_CROSS))
                    break;
                menu_clear_confirm_pending();
                if (g_menu_panel_flag) {
                    g_modal_state.pending = PAL_FRAMES(15);
                } else {
                    g_modal_state.result = 2;
                    g_save_menu_flags &= ~SAVE_FLAG_ERROR_SHOWN;
                    g_save_menu_flags &= ~SAVE_FLAG_AUTO_SAVE_OFF;
                    g_save_menu_flags &= ~SAVE_FLAG_SAVE_PAGE;
                    g_save_menu_flags &= ~SAVE_FLAG_LOAD_PAGE;
                    game_mode_end(0, 0);
                }
            }
            break;
        case SAVE_SCREEN_AUTO_SAVES:
        case SAVE_SCREEN_READY:
            game_mode_end(0, 0);
            g_menu_system.next = g_modal_state.selection;
            g_menu_system.return_page = g_modal_state.selection;
            break;
        case SAVE_SCREEN_NO_SAVE_FILE:
            if (!g_menu_system.is_loading)
                break;
        case SAVE_SCREEN_NO_CARD:
        case SAVE_SCREEN_INSERT_GAME_CARD:
            if (!g_modal_state.input_delay && (g_pad_state.pressed & PAD_TRIANGLE)) {
                g_modal_state.result = 1;
                g_save_menu_flags &= ~SAVE_FLAG_SAVE_PAGE;
                g_save_menu_flags &= ~SAVE_FLAG_LOAD_PAGE;
                { game_mode_end(0, 0); break; }
            }
            break;
        case SAVE_SCREEN_NO_SPACE:
            if (g_menu_panel_active && !g_menu_system.is_loading) {
                /* Set once, unlike a shared pointer, so alias analysis knows its
                 * base and the cancel arm's store has no tie to g_save_menu_flags. The
                 * accept body below merges with case 23's copy at jump2. */
                if (g_modal_state.input_delay)
                    break;
                if (g_pad_state.pressed & PAD_CROSS) {
                    save_load_game_data_reset_menu_pal();
                    g_modal_state.result = 2;
                    g_save_menu_flags &= ~SAVE_FLAG_SAVE_PAGE;
                    g_save_menu_flags &= ~SAVE_FLAG_LOAD_PAGE;
                    g_save_menu_flags |= SAVE_FLAG_SAID_NO;
                    load_data_and_setup_callback();
                    break;
                }
                if (!(g_pad_state.pressed & PAD_TRIANGLE))
                    break;
                g_modal_state.result = 1;
                g_save_menu_flags &= ~SAVE_FLAG_SAVE_PAGE;
                g_save_menu_flags &= ~SAVE_FLAG_LOAD_PAGE;
                { game_mode_end(0, 0); break; }
            }
            if (g_menu_panel_flag)
                goto accept_reload;
            if (g_modal_state.input_delay)
                break;
            if (!(g_pad_state.pressed & PAD_CROSS) || g_menu_system.is_loading) {
                if (!(g_pad_state.pressed & PAD_TRIANGLE) || !g_menu_system.is_loading)
                    break;
            }
            g_save_menu_flags &= ~SAVE_FLAG_SAVE_PAGE;
            g_save_menu_flags &= ~SAVE_FLAG_LOAD_PAGE;
            g_modal_state.result = 1;
            { game_mode_end(0, 0); break; }
        case SAVE_SCREEN_ASK_NO_FORMAT:
        case SAVE_SCREEN_ASK_NO_CREATE:
            if (g_modal_state.input_delay)
                break;
            if (g_pad_state.pressed & PAD_CROSS) {
                save_load_game_data_reset_menu_pal();
                g_modal_state.result = 2;
                g_save_menu_flags &= ~SAVE_FLAG_SAVE_PAGE;
                g_save_menu_flags &= ~SAVE_FLAG_LOAD_PAGE;
                g_save_menu_flags |= SAVE_FLAG_SAID_NO;
                load_data_and_setup_callback();
                break;
            }
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                g_modal_state.result = 1;
                g_save_menu_flags |= SAVE_FLAG_SAID_NO;
                { game_mode_end(0, 0); break; }
            }
            break;
        case SAVE_SCREEN_LOOKS_FOR_CARD:
            if (g_menu_panel_active) {
                if (!g_menu_system.is_loading) {
                    if (g_modal_state.input_delay)
                        break;
                    saveInput = (PadState *)&g_pad_state;
                    if (saveInput->pressed & PAD_CROSS) {
                        save_load_game_data_reset_menu_pal();
                        g_modal_state.result = 2;
                        g_save_menu_flags &= ~SAVE_FLAG_SAVE_PAGE;
                        g_save_menu_flags &= ~SAVE_FLAG_LOAD_PAGE;
                        load_data_and_setup_callback();
                    }
                    if (!g_modal_state.input_delay && (saveInput->pressed & PAD_TRIANGLE)) {
                        g_modal_state.result = 1;
                        g_save_menu_flags |= SAVE_FLAG_SAID_NO;
                        g_save_menu_flags &= ~SAVE_FLAG_SAVE_PAGE;
                        g_save_menu_flags &= ~SAVE_FLAG_LOAD_PAGE;
                        game_mode_end(0, 0);
                    }
                    break;
                }
            } else if (g_menu_panel_flag) {
accept_reload:
                if (!g_modal_state.input_delay && (g_pad_state.pressed & PAD_CROSS)) {
                    g_modal_state.result = 2;
                    level_restart_keep_progress_pal(-1);
                    load_data_and_setup_callback();
                }
                break;
            }
            if (!g_modal_state.input_delay && (g_pad_state.pressed & PAD_TRIANGLE)) {
                g_modal_state.result = 1;
                g_save_menu_flags |= SAVE_FLAG_SAID_NO;
                g_save_menu_flags &= ~SAVE_FLAG_SAVE_PAGE;
                g_save_menu_flags &= ~SAVE_FLAG_LOAD_PAGE;
                game_mode_end(0, 0);
            }
            break;
        case SAVE_SCREEN_CARD_FOUND:
            if (!(g_save_menu_flags & (SAVE_FLAG_SAVE_PAGE | SAVE_FLAG_LOAD_PAGE)))
                { game_mode_end(0, 0); break; }
            break;
        }
        break;
    case MESSAGE_LOOK_AROUND:
        switch (g_modal_state.phase) {
        case 0:
            qcopy(g_modal_state.camera_position, g_camera.pos);
            qcopy(g_modal_state.camera_angles, g_camera.rot);
            g_modal_state.phase = 1;
            break;
        case 1:
            g_occl_fallback_mode = 3;
            FastVecSub(delta, g_camera.pos, g_spherical_world_center);
            distance = FastVecLength(delta);
            math_step_value_toward_target(&distance, &g_modal_state.fraction, (float)g_modal_distance,
                    PAL_ACCEL(PER_SEC(2.5f)), PAL_ACCEL(PER_SEC(2.5f)), 6.0000005f);
            vec_scale_to_length(delta, delta, distance);
            FastVecAdd(g_camera.pos, delta, g_spherical_world_center);
            cam_update_follow_rotation_pal((char *)&g_modal_state.angle, 0);
            if ((float)g_modal_distance <= distance)
                g_modal_state.phase = 2;
            break;
        case 2:
            g_occl_fallback_mode = 3;
            if (g_pad_state.analog_unmasked[2] != 0.0f || g_pad_state.analog_unmasked[3] != 0.0f) {
                *(VecQuad *)target = 0;
                target[1] = g_pad_state.analog_unmasked[2];
                target[2] = g_pad_state.analog_unmasked[3];
                vec_copy(delta, target);
                matrix_mul_vec3(delta, delta, g_camera.matrix[0]);
                vec_clamp_length(delta, 1.0f);
                FastVecScale(delta, delta,
                        (float)-g_modal_distance * PAL_SPEED(DEG_PER_SEC(1)) * g_modal_speed_scale);
                cam_offset_direction((char *)delta);
            }
            cam_update_follow_rotation_pal((char *)&g_modal_state.angle, 1);
            cam_apply_stick_roll_pal(g_pad_state.analog);
            break;
        case 3: {
            float speed;
            g_occl_fallback_mode = 3;
            speed = (float)g_modal_distance * PAL_SPEED(DEG_PER_SEC(1)) * g_modal_speed_scale;
            FastVecSub(target, g_modal_state.camera_position, g_spherical_world_center);
            vec_scale_to_length(target, target, (float)g_modal_distance);
            FastVecAdd(target, target, g_spherical_world_center);
            FastVecSub(delta, target, g_camera.pos);
            matrix_from_basis_rows(transform, g_camera.matrix[0]);
            matrix_mul_vec3(delta, delta, transform);
            delta[0] = 0.0f;
            if (delta[1] == 0.0f && delta[2] == 0.0f)
                delta[1] = 1.0f;
            vec_clamp_length(delta, speed);
            matrix_mul_vec3(delta, delta, g_camera.matrix[0]);
            cam_offset_direction((char *)delta);
            cam_update_follow_rotation_pal((char *)&g_modal_state.angle, 1);
            if (FastVecLength(delta) < speed - 0.01f) {
                /* The transition publishes its separate state word before capturing the return pose. */
                { extern int g_occlusion_mode; g_occlusion_mode = 2; }
                qcopy(g_modal_state.return_position, g_camera.pos);
                if (g_cheat_mirrored_levels) {
                    FastVecScale(g_camera.matrix[1], g_camera.matrix[1], -1.0f);
                    mat_get_euler_angles(g_camera.matrix[0], g_modal_state.return_angles);
                    FastVecScale(g_camera.matrix[1], g_camera.matrix[1], -1.0f);
                } else {
                    mat_get_euler_angles(g_camera.matrix[0], g_modal_state.return_angles);
                }
                g_modal_state.phase = 4;
            }
            break;
        }
        case 4:
            g_occl_fallback_mode = 3;
            math_step_value_toward_target(&g_modal_state.fraction, &g_modal_state.angle,
                    1.0f, PAL_ACCEL(PER_SEC_SQ(2)), PAL_ACCEL(PER_SEC_SQ(2)), 0.030000001f);
            lerp_vector(g_camera.pos, g_modal_state.return_position,
                    g_modal_state.camera_position, g_modal_state.fraction);
            mat_build_rotation_from_angles(delta, g_modal_state.return_angles);
            mat_build_rotation_from_angles(target, g_modal_state.camera_angles);
            quaternion_nlerp(transform, delta, target, g_modal_state.fraction);
            quaternion_to_rotation_basis(transform, g_camera.matrix[0]);
            if (g_cheat_mirrored_levels)
                FastVecScale(g_camera.matrix[1], g_camera.matrix[1], -1.0f);
            if (g_modal_state.fraction >= 1.0f)
                game_mode_end(0, 0);
            break;
        }
        g_modal_state.camera_active = 1;
        if ((g_pad_state.pressed & (PAD_SELECT | PAD_R3)) && g_modal_state.phase == 2) {
            g_modal_state.fraction = 0.0f;
            g_modal_state.phase = 3;
            g_modal_state.angle = 0.0f;
        }
        if ((unsigned)(g_current_map_index - 22) < 2) {
            CameraObject *object = g_moby_pool_start;
            if (object < g_moby_pool_end) {
                do {
                    if (object->kind == MOBY_CLASS_BARRIER_PIECES && object->update)
                        object->update(object);
                    ++object;
                } while (object < g_moby_pool_end);
            }
        }
        break;
    case MESSAGE_WEAPON_SELECT:
        /* The weapon quick select's paused mode. level_hook_hero_button_hold_timers is the level's
         * hero_update_button_hold_timers (USA v2.00 level 0: 0x2CB4C0), so each of its phases
         * runs the hero's double-tap timers, which the hero's own update does not while it is up. */
        switch (g_modal_state.phase) {
        case 0:
            g_modal_state.camera_active = 1;
            g_modal_state.phase = 1;
            if (g_hero.vehicle_mode != HERO_AS_CLANK)
                level_hook_hero_button_hold_timers();
            g_modal_clear_flag = 0;
            g_modal_counter = g_weapon_wheel_min_frames;
            hud_request_letterbox_bars();
            menu_set_state_word_three();
            break;
        case 1:
            if (g_hero.vehicle_mode != HERO_AS_CLANK) {
                level_hook_hero_button_hold_timers();
                hud_set_slot_contents(0x23, 0, menu_init_panel_layout, weapon_wheel_update_select, weapon_wheel_draw, 0, 0);
            } else {
                hud_set_slot_contents(0x23, 0, weapon_wheel_init, UpdateRadialMenuSelection, DrawRadialSelectorPanel, 0, 0);
            }
            resident_notice_timers_update();
            level_forward_value_b_pal(300);
            level_forward_value(150);
            hud_request_letterbox_bars();
            {
                int remaining = g_modal_counter;
                if (remaining > 0) {
                    g_modal_counter = remaining - 1;
                    remaining = g_modal_counter;
                }
                g_modal_counter = remaining;
            }
            --g_modal_timer;
            if (g_modal_timer < 0)
                g_modal_timer = 0;
            if (!g_modal_timer)
                ++g_modal_state.phase;
            break;
        case 2:
            if (g_hero.vehicle_mode != HERO_AS_CLANK) {
                level_hook_hero_button_hold_timers();
                hud_set_slot_contents(0x23, 0, menu_init_panel_layout, weapon_wheel_update_select, weapon_wheel_draw, 0, 0);
            } else {
                hud_set_slot_contents(0x23, 0, weapon_wheel_init, UpdateRadialMenuSelection, DrawRadialSelectorPanel, 0, 0);
            }
            resident_notice_timers_update();
            level_forward_value_b_pal(300);
            level_forward_value(150);
            hud_request_letterbox_bars();
            {
                int remaining = g_modal_counter;
                if (remaining > 0) {
                    g_modal_counter = remaining - 1;
                    remaining = g_modal_counter;
                }
                g_modal_counter = remaining;
            }
            if (g_modal_counter <= 0) {
                g_modal_counter = 0;
                ++g_modal_state.phase;
            }
            break;
        case 3:
            if (g_hero.vehicle_mode != HERO_AS_CLANK)
                level_hook_hero_button_hold_timers();
            hud_clear_flag_b();
            hud_clear_flag_a();
            { game_mode_end(0, 0); break; }
        }
        break;
    case MESSAGE_OPENS_MENU:
        phaseDialog = &g_modal_state;
        if (phaseDialog->phase != 2) {
            if (phaseDialog->phase >= 3)
                break;
            if (phaseDialog->phase < 0)
                break;
            ++phaseDialog->phase;
            break;
        }
        game_mode_begin(GAME_MODE_MENU, GAME_MODE_STAYS, phaseDialog->selection, 0, 0);
        request_set_setting_b_pal(3);
        goto advance_modal_phase;
    case MESSAGE_QUESTION:
        phaseDialog = &g_modal_state;
        switch (phaseDialog->phase) {
        case 1:
            if (g_pad_state.pressed_unmasked & phaseDialog->accept_mask) {
                phaseDialog->result = 2;
                game_mode_end(0, 0);
            } else if (g_pad_state.held_unmasked & phaseDialog->cancel_mask) {
                phaseDialog->result = 1;
                game_mode_end(0, 0);
            }
            break;
        case 0:
            goto initialize_dialog;
        }
        break;
    case MESSAGE_NOTICE:
        phaseDialog = &g_modal_state;
        switch (phaseDialog->phase) {
        case 0:
initialize_dialog:
            menu_clear_counter();
advance_modal_phase:
            ++phaseDialog->phase;
            break;
        case 1:
            if (g_pad_state.pressed_unmasked & phaseDialog->accept_mask) {
                phaseDialog->result = 2;
                snd_play_from_global_bank(0x12, 0, 0);
                game_mode_end(0, 0);
            }
            break;
        default:
            break;
        }
        break;
    case MESSAGE_PROGRESSIVE:
        switch (g_modal_state.phase) {
        case 0:
            menu_clear_counter();
            ++g_modal_state.phase;
            if (g_widescreen_flag) {
                g_widescreen_flag = !g_widescreen_flag;
                gfx_apply_screen_aspect_mode();
                { game_mode_end(0, 0); break; }
            }
            break;
        case 1:
            if (g_pad_state.pressed_unmasked & PAD_CROSS) {
                g_modal_state.result = 2;
                ++g_modal_state.phase;
            } else if (g_pad_state.held_unmasked & PAD_TRIANGLE) {
                g_modal_state.result = 1;
                { game_mode_end(0, 0); break; }
            }
            break;
        case 2:
            g_modal_state.elapsed = PAL_FRAMES(900);
            g_modal_state.input_delay = 0;
            ++g_modal_state.phase;
            g_modal_state.result = 0;
            g_widescreen_flag = !g_widescreen_flag;
            gfx_apply_screen_aspect_mode();
            break;
        case 3:
            if (g_pad_state.pressed_unmasked & PAD_CROSS)
                g_modal_state.result = 2;
            else if (g_pad_state.pressed_unmasked & PAD_TRIANGLE)
                g_modal_state.result = 1;
            --g_modal_state.elapsed;
            if (g_modal_state.elapsed <= 0)
                goto advance_confirmation;
            if (!g_modal_state.result)
                break;
            goto advance_confirmation;
        case 4:
            if (g_modal_state.result < 0)
                goto advance_confirmation;
            if (g_modal_state.result < 2) {
                g_widescreen_flag = !g_widescreen_flag;
                gfx_apply_screen_aspect_mode();
            }
advance_confirmation:
            ++g_modal_state.phase;
            break;
        case 5:
            game_mode_end(0, 0);
            break;
        }
        break;
    }

}
