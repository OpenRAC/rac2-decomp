/* func_PAL_00287018, the PAL copy of func_00286738: the same C at 50 Hz timings, where
 * the mode 1 accept path also runs when D_001A7424 & 0x600 and func_PAL_00299518() hold,
 * and clears those flags with func_PAL_00299520() before closing.
 * It needs its own unit: -O2 -G8 -ffunction-sections -frac2-zero-ti-por
 * (config/cflags.txt). D_001B17D0's sda declaration gives retail's repeated
 * lui/addiu; *(unsigned char *)g_hero.vehicle_mode, D_001F29A0 and D_001F2930 need absolute addressing;
 * D_001B1680 uses an incomplete sda view for its absolute store macro.
 * func_002AA548 returns float; func_0028B3D0 and func_PAL_002E5898 return int.
 * In USA v1.01 ref_00286738_00 is 0x1A8A44 in the boot and 0x1A8D94 in every level, where
 * func_L00_003A0C00 uses the name D_001A8A44 for a different word at 0x1A8A44.
 */

#include "common.h"
#include "structs/memcard.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"

/* Modal state observed by the menu and camera transition handlers. */
typedef struct {
    float camera_position[4];
    float camera_angles[4];
    float return_position[4];
    float return_angles[4];
    int mode;
    int countdown;
    char reserved48[12];
    int selection;
    int phase;
    int elapsed;
    int input_delay;
    int reserved64;
    int pending;
    float fraction;
    float angle;
    char reserved74[8];
    short timer;
    short camera_active;
    int saved_value;
    short result;
    short reserved86;
    int enabled;
    unsigned int accept_mask;
    unsigned int cancel_mask;
    int game_state;
} ModalState;

typedef struct {
    char reserved00[0x100];
    float roll;
    char reserved104[0x44];
    float horizontal;
    float vertical;
    char reserved150[0x54];
    unsigned int buttons;
    char reserved1A8[0x18];
    unsigned int held;
    unsigned int pressed;
} ModalInput;

typedef struct CameraObject CameraObject;
struct CameraObject {
    char reserved00[0x64];
    void (*update)(CameraObject *);
    char reserved68[0x42];
    short kind;
    char reserved_ac[0x54];
};

extern ModalState g_modal_state;
extern PadState g_pad_state;
extern int g_vis_fallback_mode;
extern int g_save_menu_screen;
extern int g_save_menu_flags;
extern int g_menu_panel_active;
extern int g_menu_panel_flag;
extern int g_message_panel_flags NOT_SDA;
typedef struct {
    char reserved00[0x18];
    int selection;
    char reserved1C[0xE4];
    int saved_selection;
} ModalSelection;
extern ModalSelection g_pause_menu_state;
extern int *g_save_packet_buffer NOT_SDA;
extern unsigned short g_subtitle_history[];
extern unsigned char g_render_flag_byte;
extern MemoryCardState g_memcard_state;
extern int g_modal_state_word[];
extern int g_frontend_done_flag __attribute__((sda));
extern int g_small_data_value[] __attribute__((sda));
extern int g_modal_distance __attribute__((sda));
extern float g_modal_speed_scale __attribute__((sda));
typedef struct {
    float position[4];
    float angles[4];
    char reserved20[0x210];
    float matrix[16];
} ModalCamera;
extern ModalCamera g_camera_eye_state;
extern float g_camera_vector_scratch[4] __attribute__((sda));
extern unsigned char g_cheat_flags;
extern int g_current_map_index;
extern CameraObject *g_moby_pool_start;
extern CameraObject *g_moby_pool_end;
extern int g_modal_counter __attribute__((sda));
extern int g_weapon_wheel_min_frames __attribute__((sda));
extern int g_modal_clear_flag __attribute__((sda));
extern int g_modal_timer __attribute__((sda));
extern int g_widescreen_flag;

extern int UpdateSoundVoices_pal(void);
extern int request_begin_slot(int, int, int, int, unsigned char *);
extern void FadeToBlack(int);
extern int flag_get_word(void);
extern void flag_clear_word(void);
extern int menu_get_pending_value_pal(void);
extern int menu_take_pending_value_pal(void);
extern void menu_clear_counter(void);
extern int menu_is_known_screen_active(void);
extern int menu_get_saved_value(void);
extern void save_load_packet(int *);
extern void menu_clear_confirm_pending(void);
extern int request_end_slot(int, int);
extern void save_load_game_data_reset_menu_pal(void);
extern void load_data_and_setup_callback(void);
extern void level_restart_keep_progress_pal(int);
extern void FastVecSub(void *, const void *, const void *);
extern float FastVecLength(void *);
extern float math_step_value_toward_target(float *, float *, float, float, float, float);
extern void vec_scale_to_length(void *, const void *, float);
extern void FastVecAdd(void *, const void *, const void *);
extern void cam_update_follow_rotation_pal(char *, int);
extern void matrix_mul_vec3(void *, const void *, const void *);
extern void vec_clamp_length(float *, float);
extern void FastVecScale(void *, const void *, float);
extern void cam_offset_direction(char *);
extern void cam_apply_stick_roll_pal(float *);
extern void matrix_from_basis_rows(void *, const void *);
extern void mat_get_euler_angles(float *, float *);
extern void lerp_vector(void *, const void *, const void *, float);
extern void mat_build_rotation_from_angles(void *, float *);
extern void quaternion_nlerp(void *, const void *, const void *, float);
extern void quaternion_to_rotation_basis(const void *, void *);
extern void level_hook_hero_button_hold_timers(void);
extern void hud_request_letterbox_bars(void);
extern void menu_set_state_word_three(void);
extern int hud_set_slot_contents(int, int, void (*)(unsigned char *), void (*)(), void (*)(), int, int);
extern void menu_init_panel_layout(unsigned char *);
extern void weapon_wheel_update_select();
extern int weapon_wheel_draw();
extern void weapon_wheel_init(unsigned char *);
extern void UpdateRadialMenuSelection();
extern int DrawRadialSelectorPanel();
extern void resident_notice_timers_update(void);
extern void level_forward_value_b_pal(int);
extern void level_forward_value(int);
extern void hud_clear_flag_b(void);
extern void hud_clear_flag_a(void);
extern void request_set_setting_b_pal(int);
extern int snd_play_from_global_bank(int, int, void *);
extern void gfx_apply_screen_aspect_mode(void);

/* Run the active modal dialog, camera return, or display-confirmation phase. */
void UpdateModalState_pal(void)
{
    float delta[4], target[4], transform[16];
    float distance;
    ModalState *load_dialog, *save_dialog, *phase_dialog;
    ModalInput *save_input;

    UpdateSoundVoices_pal();
    g_vis_fallback_mode = g_modal_state.game_state;
    if (g_modal_state.countdown)
        --g_modal_state.countdown;
    if (g_modal_state.timer)
        --g_modal_state.timer;
    switch (g_modal_state.mode) {
    case 2:
        ++g_modal_state.elapsed;
        if (g_modal_state.elapsed > 75 && g_modal_state.input_delay)
            --g_modal_state.input_delay;
        if (g_save_menu_screen == 2) {
            request_begin_slot(4, 2, 1, 0, 0);
            break;
        }
        if (g_modal_state.elapsed >= 101 && (g_pad_state.pressed & PAD_CROSS)) {
            if (!g_subtitle_history[0x84 / 2])
                g_subtitle_history[0x84 / 2] = 1;
            { request_end_slot(0, 0); break; }
        }
        break;
    case 5:
        ++g_modal_state.elapsed;
        if (g_modal_state.elapsed > 25 && g_modal_state.input_delay)
            --g_modal_state.input_delay;
        if (!g_modal_state.input_delay && (g_pad_state.pressed & PAD_CROSS)) {
            g_save_menu_flags &= ~0x40;
            g_modal_state_word[0] = 0;
            { level_restart_keep_progress_pal(-1); load_data_and_setup_callback(); break; }
        }
        break;
    case 4:
        ++g_modal_state.elapsed;
        if (g_modal_state.elapsed > 25 && g_modal_state.input_delay)
            --g_modal_state.input_delay;
        if (!g_modal_state.input_delay && (g_pad_state.pressed & PAD_CROSS)) {
            g_modal_state_word[0] = 0;
            { level_restart_keep_progress_pal(-1); load_data_and_setup_callback(); break; }
        }
        break;
    case 3:
        switch (g_modal_state.phase) {
        case 0:
            if (!g_modal_state.countdown)
                g_modal_state.phase = 1;
            break;
        case 1:
            if (g_pad_state.pressed & PAD_TRIANGLE)
                { request_end_slot(0, 0); break; }
            if (g_pad_state.pressed & PAD_CROSS) {
                FadeToBlack(4);
                g_render_flag_byte = 0;
                g_modal_state.phase = 2;
                g_modal_state.elapsed = 500;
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
                { request_end_slot(0, 0); break; }
            } else if (g_pad_state.pressed & PAD_CROSS) {
                g_render_flag_byte = 0;
                { request_end_slot(0, 0); break; }
            }
            break;
        case 3:
            if (!(g_pad_state.pressed & PAD_CROSS))
                break;
        default:
            { request_end_slot(0, 0); break; }
        }
        break;
    case 1:
        ++g_modal_state.elapsed;
        if (g_modal_state.elapsed > 25 && g_modal_state.input_delay)
            --g_modal_state.input_delay;
        if (flag_get_word() || ((g_save_menu_flags & 0x600) && menu_get_pending_value_pal())) {
            if (!(g_pad_state.pressed & PAD_CROSS))
                break;
            flag_clear_word();
            g_save_menu_flags &= ~0x640;
            menu_take_pending_value_pal();
            menu_clear_counter();
            { request_end_slot(0, 0); break; }
        }
        switch (g_save_menu_screen) {
        case 2:
            if (!g_modal_state.input_delay && (g_pad_state.pressed & PAD_CROSS)) {
                g_modal_state.result = 2;
                g_save_menu_flags &= ~1;
                { request_end_slot(0, 0); break; }
            }
            break;
        case 6:
            if (!g_modal_state.input_delay && (g_pad_state.pressed & PAD_CIRCLE)) {
                g_save_menu_flags |= 8;
                g_modal_state.result = 2;
                break;
            }
            if (g_modal_state.countdown || !(g_pad_state.pressed & PAD_TRIANGLE))
                break;
            if (g_menu_panel_flag) {
                g_modal_state.result = 2;
                { level_restart_keep_progress_pal(-1); load_data_and_setup_callback(); break; }
            }
            g_save_menu_flags |= 0x20;
            if (!menu_is_known_screen_active())
                g_save_menu_flags &= ~2;
            g_save_menu_flags &= ~4;
            g_modal_state.result = 1;
            if (!g_menu_panel_active) {
                request_end_slot(0, 0);
                break;
            }
            break;
        case 13:
            if (!g_modal_state.input_delay && (g_pad_state.pressed & PAD_CIRCLE)) {
                g_save_menu_flags |= 0x10;
                g_modal_state.result = 2;
                break;
            }
            if (g_modal_state.countdown || !(g_pad_state.pressed & PAD_TRIANGLE))
                break;
            if (g_menu_panel_flag) {
                g_modal_state.result = 2;
                { level_restart_keep_progress_pal(-1); load_data_and_setup_callback(); break; }
            }
            g_save_menu_flags |= 0x20;
                g_save_menu_flags &= ~2;
                g_save_menu_flags &= ~4;
            g_modal_state.result = 1;
            if (!g_menu_panel_active)
                { request_end_slot(0, 0); break; }
            break;
        case 20:
            if (g_modal_state.input_delay || !(g_pad_state.pressed & PAD_CROSS))
                break;
            g_save_menu_flags &= ~0x40;
                g_save_menu_flags &= ~0x400;
                g_save_menu_flags &= ~2;
                g_save_menu_flags &= ~4;
            g_modal_state.result = 2;
            if (!g_menu_panel_active) {
                if (menu_get_saved_value()) {
                    save_load_packet(g_save_packet_buffer);
                    request_end_slot(0, 0);
                } else {
                    g_modal_state_word[0] = 0;
                    g_small_data_value[0] = -1;
                    g_frontend_done_flag = 1;
                }
                break;
            }
            request_end_slot(0, 0);
            break;
        case 17:
        case 18:
        case 21:
            if (g_modal_state.pending > 0) {
                if (--g_modal_state.pending <= 0) {
                    if (g_memcard_state.card[0].type == CARD_TYPE_PS2) {
                        if (!g_memcard_state.card[0].result) {
                            g_save_menu_screen = 9;
                        } else if (g_memcard_state.card[0].result == MC_NEW_CARD) {
                            g_save_menu_screen = 9;
                            g_memcard_state.card[0].result = 0;
                        } else if (g_memcard_state.card[0].result == MC_NO_FORMAT) {
                            g_save_menu_screen = 5;
                        } else {
                            g_save_menu_screen = 12;
                        }
                        request_end_slot(0, 0);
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
                    g_modal_state.pending = 12;
                } else {
                    g_modal_state.result = 2;
                    g_save_menu_flags &= ~0x40;
                    g_save_menu_flags &= ~0x400;
                    g_save_menu_flags &= ~2;
                    g_save_menu_flags &= ~4;
                    request_end_slot(0, 0);
                }
            }
            break;
        case 1:
        case 16:
            request_end_slot(0, 0);
            g_pause_menu_state.selection = g_modal_state.selection;
            g_pause_menu_state.saved_selection = g_modal_state.selection;
            break;
        case 12:
            if (!g_message_panel_flags)
                break;
        case 3:
        case 5:
            if (!g_modal_state.input_delay && (g_pad_state.pressed & PAD_TRIANGLE)) {
                g_modal_state.result = 1;
                g_save_menu_flags &= ~2;
                g_save_menu_flags &= ~4;
                { request_end_slot(0, 0); break; }
            }
            break;
        case 19:
            if (g_menu_panel_active && !g_message_panel_flags) {
                /* Set once, unlike a shared pointer, so alias analysis knows its
                 * base and the cancel arm's store has no tie to D_001A7424. The
                 * accept body below merges with case 23's copy at jump2. */
                ModalState *pick_dialog = &g_modal_state;
                if (pick_dialog->input_delay)
                    break;
                if (g_pad_state.pressed & PAD_CROSS) {
                    save_load_game_data_reset_menu_pal();
                    pick_dialog->result = 2;
                    g_save_menu_flags &= ~2;
                    g_save_menu_flags &= ~4;
                    g_save_menu_flags |= 0x20;
                    load_data_and_setup_callback();
                    break;
                }
                if (!(g_pad_state.pressed & PAD_TRIANGLE))
                    break;
                pick_dialog->result = 1;
                g_save_menu_flags &= ~2;
                g_save_menu_flags &= ~4;
                { request_end_slot(0, 0); break; }
            }
            if (g_menu_panel_flag)
                goto accept_reload;
            {
                if (g_modal_state.input_delay)
                    break;
                if (!(g_pad_state.pressed & PAD_CROSS) || g_message_panel_flags) {
                    if (!(g_pad_state.pressed & PAD_TRIANGLE) || !g_message_panel_flags)
                        break;
                }
                g_save_menu_flags &= ~2;
                g_save_menu_flags &= ~4;
                g_modal_state.result = 1;
                { request_end_slot(0, 0); break; }
            }
        case 23:
        case 24:
            load_dialog = &g_modal_state;
            if (load_dialog->input_delay)
                break;
            if (g_pad_state.pressed & PAD_CROSS) {
                save_load_game_data_reset_menu_pal();
                load_dialog->result = 2;
                g_save_menu_flags &= ~2;
                g_save_menu_flags &= ~4;
                g_save_menu_flags |= 0x20;
                load_data_and_setup_callback();
                break;
            }
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                load_dialog->result = 1;
                g_save_menu_flags |= 0x20;
                { request_end_slot(0, 0); break; }
            }
            break;
        case 4:
            if (g_menu_panel_active) {
                if (!g_message_panel_flags) {
                    save_dialog = &g_modal_state;
                    if (save_dialog->input_delay)
                        break;
                    save_input = (ModalInput *)&g_pad_state;
                    if (save_input->buttons & 0x40) {
                        save_load_game_data_reset_menu_pal();
                        save_dialog->result = 2;
                        g_save_menu_flags &= ~2;
                        g_save_menu_flags &= ~4;
                        load_data_and_setup_callback();
                    }
                    if (!save_dialog->input_delay && (save_input->buttons & 0x10)) {
                        save_dialog->result = 1;
                        g_save_menu_flags |= 0x20;
                        g_save_menu_flags &= ~2;
                        g_save_menu_flags &= ~4;
                        request_end_slot(0, 0);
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
                g_save_menu_flags |= 0x20;
                g_save_menu_flags &= ~2;
                g_save_menu_flags &= ~4;
                request_end_slot(0, 0);
            }
            break;
        case 9:
            if (!(g_save_menu_flags & 6))
                { request_end_slot(0, 0); break; }
            break;
        }
        break;
    case 6:
        switch (g_modal_state.phase) {
        case 0:
            qcopy(g_modal_state.camera_position, g_camera_eye_state.position);
            qcopy(g_modal_state.camera_angles, g_camera_eye_state.angles);
            g_modal_state.phase = 1;
            break;
        case 1:
            g_vis_fallback_mode = 3;
            FastVecSub(delta, g_camera_eye_state.position, g_camera_vector_scratch);
            distance = FastVecLength(delta);
            math_step_value_toward_target(&distance, &g_modal_state.fraction, (float)g_modal_distance,
                    0.060000002f, 0.060000002f, 6.0000005f);
            vec_scale_to_length(delta, delta, distance);
            FastVecAdd(g_camera_eye_state.position, delta, g_camera_vector_scratch);
            cam_update_follow_rotation_pal((char *)&g_modal_state.angle, 0);
            if ((float)g_modal_distance <= distance)
                g_modal_state.phase = 2;
            break;
        case 2:
            g_vis_fallback_mode = 3;
            if (g_pad_state.analog_unmasked[2] != 0.0f || g_pad_state.analog_unmasked[3] != 0.0f) {
                *(VecQuad *)target = 0;
                target[1] = g_pad_state.analog_unmasked[2];
                target[2] = g_pad_state.analog_unmasked[3];
                *(VecQuad *)delta = *(VecQuad *)target;
                matrix_mul_vec3(delta, delta, g_camera_eye_state.matrix);
                vec_clamp_length(delta, 1.0f);
                FastVecScale(delta, delta,
                        (float)-g_modal_distance * 0.0003490659f * g_modal_speed_scale);
                cam_offset_direction((char *)delta);
            }
            cam_update_follow_rotation_pal((char *)&g_modal_state.angle, 1);
            cam_apply_stick_roll_pal(g_pad_state.analog);
            break;
        case 3: {
            float speed;
            g_vis_fallback_mode = 3;
            speed = (float)g_modal_distance * 0.0003490659f * g_modal_speed_scale;
            FastVecSub(target, g_modal_state.camera_position, g_camera_vector_scratch);
            vec_scale_to_length(target, target, (float)g_modal_distance);
            FastVecAdd(target, target, g_camera_vector_scratch);
            FastVecSub(delta, target, g_camera_eye_state.position);
            matrix_from_basis_rows(transform, g_camera_eye_state.matrix);
            matrix_mul_vec3(delta, delta, transform);
            delta[0] = 0.0f;
            if (delta[1] == 0.0f && delta[2] == 0.0f)
                delta[1] = 1.0f;
            vec_clamp_length(delta, speed);
            matrix_mul_vec3(delta, delta, g_camera_eye_state.matrix);
            cam_offset_direction((char *)delta);
            cam_update_follow_rotation_pal((char *)&g_modal_state.angle, 1);
            if (FastVecLength(delta) < speed - 0.01f) {
                /* The transition publishes its separate state word before capturing the return pose. */
                { extern int g_vis_update_mode; g_vis_update_mode = 2; }
                qcopy(g_modal_state.return_position, g_camera_eye_state.position);
                if (g_cheat_flags) {
                    FastVecScale(g_camera_eye_state.matrix + 4, g_camera_eye_state.matrix + 4, -1.0f);
                    mat_get_euler_angles(g_camera_eye_state.matrix, g_modal_state.return_angles);
                    FastVecScale(g_camera_eye_state.matrix + 4, g_camera_eye_state.matrix + 4, -1.0f);
                } else {
                    mat_get_euler_angles(g_camera_eye_state.matrix, g_modal_state.return_angles);
                }
                g_modal_state.phase = 4;
            }
            break;
        }
        case 4:
            g_vis_fallback_mode = 3;
            math_step_value_toward_target(&g_modal_state.fraction, &g_modal_state.angle,
                    1.0f, 0.00080000004f, 0.00080000004f, 0.030000001f);
            lerp_vector(g_camera_eye_state.position, g_modal_state.return_position,
                    g_modal_state.camera_position, g_modal_state.fraction);
            mat_build_rotation_from_angles(delta, g_modal_state.return_angles);
            mat_build_rotation_from_angles(target, g_modal_state.camera_angles);
            quaternion_nlerp(transform, delta, target, g_modal_state.fraction);
            quaternion_to_rotation_basis(transform, g_camera_eye_state.matrix);
            if (g_cheat_flags)
                FastVecScale(g_camera_eye_state.matrix + 4, g_camera_eye_state.matrix + 4, -1.0f);
            if (g_modal_state.fraction >= 1.0f)
                request_end_slot(0, 0);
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
                    if (object->kind == 0xD3D && object->update)
                        object->update(object);
                    ++object;
                } while (object < g_moby_pool_end);
            }
        }
        break;
    case 7:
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
            { request_end_slot(0, 0); break; }
        }
        break;
    case 8:
        phase_dialog = &g_modal_state;
        if (phase_dialog->phase != 2) {
            if (phase_dialog->phase >= 3)
                break;
            if (phase_dialog->phase < 0)
                break;
            ++phase_dialog->phase;
            break;
        }
        request_begin_slot(3, 2, phase_dialog->selection, 0, 0);
        request_set_setting_b_pal(3);
        goto advance_modal_phase;
    case 9:
        phase_dialog = &g_modal_state;
        switch (phase_dialog->phase) {
        case 1:
            if (g_pad_state.pressed_unmasked & phase_dialog->accept_mask) {
                phase_dialog->result = 2;
                request_end_slot(0, 0);
            } else if (g_pad_state.held_unmasked & phase_dialog->cancel_mask) {
                phase_dialog->result = 1;
                request_end_slot(0, 0);
            }
            break;
        case 0:
            goto initialize_dialog;
        }
        break;
    case 10:
        phase_dialog = &g_modal_state;
        switch (phase_dialog->phase) {
        case 0:
initialize_dialog:
            menu_clear_counter();
advance_modal_phase:
            ++phase_dialog->phase;
            break;
        case 1:
            if (g_pad_state.pressed_unmasked & phase_dialog->accept_mask) {
                phase_dialog->result = 2;
                snd_play_from_global_bank(0x12, 0, 0);
                request_end_slot(0, 0);
            }
            break;
        default:
            break;
        }
        break;
    case 11:
        switch (g_modal_state.phase) {
        case 0:
            menu_clear_counter();
            ++g_modal_state.phase;
            if (g_widescreen_flag) {
                g_widescreen_flag = !g_widescreen_flag;
                gfx_apply_screen_aspect_mode();
                { request_end_slot(0, 0); break; }
            }
            break;
        case 1:
            if (g_pad_state.pressed_unmasked & PAD_CROSS) {
                g_modal_state.result = 2;
                ++g_modal_state.phase;
            } else if (g_pad_state.held_unmasked & PAD_TRIANGLE) {
                g_modal_state.result = 1;
                { request_end_slot(0, 0); break; }
            }
            break;
        case 2:
            g_modal_state.elapsed = 750;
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
            request_end_slot(0, 0);
            break;
        }
        break;
    }

}
