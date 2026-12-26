#include "names.h"
/* func_L04_00419918, the hoverbike race controller of Barlow and Joba. Its own -G8 unit,
 * built with -g (config/cflags.txt): the line notes give retail's nop pair before case 2's div.s. */
#include "common.h"
#include "pvars/hoverbike_racer.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef int Quad __attribute__((mode(TI)));

extern SoundVoices g_sound_state;
extern int g_pad_pressed_flags NOT_SDA;
extern int g_pad_held_flags NOT_SDA;
extern int g_current_map_index MACRO_ADDR;
extern int g_arena_state_flag MACRO_ADDR;
extern unsigned char g_item_owned_flags[] MACRO_ADDR;
extern int g_race_init_flag MACRO_ADDR;
extern float g_race_float_param MACRO_ADDR;
extern int g_race_state_value MACRO_ADDR;
extern int g_race_state_flags MACRO_ADDR;
/* The race flag words; [5] is the flag func_L04_00402D90 sets. */
extern int D_L04_001A8ED0_flags[] __asm__("D_L04_001A8ED0") MACRO_ADDR;
extern int g_game_l04_mode MACRO_ADDR;
extern int g_game_mode_alt MACRO_ADDR;
extern int g_current_lap MACRO_ADDR;
extern int g_race_time_ticks MACRO_ADDR;
extern void *g_race_callback_a MACRO_ADDR;
extern void *g_race_callback_b MACRO_ADDR;
extern void *g_race_callback_c MACRO_ADDR;
extern void *g_race_callback_d MACRO_ADDR;
extern u8 *g_race_bike_child_moby __attribute__((sda));
extern int g_race_bike_mode __attribute__((sda));
extern int g_race_extra_ticks __attribute__((sda));
extern int g_race_voice_busy_flag __attribute__((sda));
extern int g_race_voice_state __attribute__((sda));
extern int g_race_state_request __attribute__((sda));
extern int g_current_race_index __attribute__((sda));
/* D_L04_001B0910 in Barlow; in Joba that name is bound to another variable. */
extern int g_race_end_request __attribute__((sda));
extern u8 *g_race_controller __attribute__((sda));
extern int g_race_progress_counter __attribute__((sda));
extern int g_race_banner_timer __attribute__((sda));
extern int g_race_voice_pending __attribute__((sda));
extern int g_race_mode_active_flag __attribute__((sda));
extern int g_race_l04_state_flag_c_2 __attribute__((sda));
extern int g_race_state_flag_d __attribute__((sda));
extern int g_race_trick_state __attribute__((sda));
extern int g_level_l04_event_flag __attribute__((sda));
extern int g_race_mode_started_flag __attribute__((sda));
extern float g_level_float_setting __attribute__((sda));
extern int g_game_tick_counter __attribute__((sda));
extern u8 *g_moby_l04_pool MACRO_ADDR;
extern u8 *g_linked_record_table MACRO_ADDR;
extern int g_race_warning_stage MACRO_ADDR;
extern char g_route_frame_delta[] MACRO_ADDR;
extern char g_camera_l04_state[];
extern char g_camera_l04_position[];
extern Quad g_collision_quad;
extern float g_projection_scale_float NOT_SDA;
extern void hero_record_play_counters(void);
extern void hero_reset_position_and_direction(void *, void *, int, int);
extern int hero_l04_set_move_state(int, int);
extern void cam_set_transition_frames(float);
extern int coll_test_point(void *, int, void *, float);
extern void UpdateViewContext(void);
extern void gfx_add_draw_callback_third(void *, void *);
extern void FadeToBlack(int);
extern int fast_dec_word_timer(void *);
extern float fast_vec_dist(void *, void *);
extern float FastCos(float);
extern float FastSin(float);
extern void set_identity_rotation_rows(void *);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern void help_unlock_entry(int);
extern int subtitle_request_voice_line(int, int);
extern void load_scene_chunk(int, int);
extern void level_store_value_pair(int, void *);
extern void DeleteMoby(void *);
extern void AttachManipulator(void *, int, void *);
extern void func_002A05A8(void *);
extern void func_002A0F48(void *);
extern void anim_start_immediate(void *, int, int);
extern float math_random_float_range(float, float);
extern void mat_build_rotation_from_angles(void *, float *);
extern void moby_update_ground_check(void *);
extern void moby_mark_flag_and_append_to_list(int);
extern int TryClaimNotice(int, int, int);
extern int level_release_matching_resource(int);
extern int flag_is_third_pending_set(void *);
extern void script_queue_keyed_request(int, int);
extern void anim_sample_key_track(float, float, void *, void *, void *, void *);
extern void level_capture_checkpoint_state(void *, void *);
extern int UpdateSoundVoices(void);
extern int snd_is_voice_playing_for_owner(void *, int);
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, void *);
extern int snd_play_from_global_bank(int, int, void *);
extern int snd_start_in_slot(int, int, void *);
extern int snd_set_slot_field(int, int);
extern void state_set_flag_one(void);
extern int FindNearestRoutePointIndex(void *, void *, int);
extern int race_get_course_win_count(int);
extern int race_get_course_finish_count(int);
extern void part_refresh_active_records(void *);
extern void racer_reset_state(void *, int);
extern void racer_activate_linked(void *);
extern void race_reset_controller(void *, int);
extern void racer_release_link_state(void *, void *);
extern void UpdateRaceSelectionMenu(void *, void *);
extern void racer_release_sound_handles(void *, void *);
extern void race_recompute_branch_route_links(void *);
extern void FindNearestRoutePoint(void *, void *, void *, void *, void *, int);
extern int racer_is_in_jump_window(int, int, float);
extern int race_update_player_progress(void *, void *);
extern void math_step_angle_offset(void *, void *, float, float);
extern void trail_clear_by_owner(void *);
extern s32 hud_draw_race_ruler(void);
extern void hoverbike_update_rider_entry_state(void *, void *);
extern void hoverbike_update_rail_grind_trick(void *, void *);
extern void hoverbike_init_race_course(void *);
extern void barlow_init_animation_paths(void);
extern void race_set_state_flags_a(void);
/* func_L04_0040AC98 in Barlow; Joba places its copy elsewhere. */
extern void ref_L04_00419918_00(void);
extern void race_set_state_flags_c(void);
extern int race_draw_results_panel(void);
extern void racer_draw_glow_effects(void);
extern s32 DrawRaceStandingsHud(void);
extern void snd_ContinueAllSoundsInGroup(int);
extern int snd_Pump(void);

#define M_(p, t, o) (((struct { u8 pad[o]; t v; } *)(p))->v)
#define I(p, o) M_(p, int, o)
#define F(p, o) M_(p, float, o)
#define H(p, o) M_(p, unsigned short, o)
#define P(p, o) M_(p, u8 *, o)
#define Q(p, o) M_(p, Quad, o)
typedef struct { u8 b[0x100]; } MobyRec;
typedef struct { int v[1]; } IdList;
typedef struct { u8 b[0x80]; } NodeRec;
#define MOBY(i) (((MobyRec *)D_L04_001B24DC)[i].b)
#define NODE(i) (((NodeRec *)D_L04_001B25CC)[i].b)

/* The hoverbike race controller of Barlow and Joba: spawns the bikes and the course, waits for
   the hero to mount, runs the countdown, the race and the finish, and puts everything back. */
void UpdateHoverbikeRace(Moby *self)
{
    Vector temp_position;
    Vector temp_rotation;
    u8 *pvars = P(self, 0x68);
    u8 *bike_moby;
    int k, ready, scene_chunk;
    IdList *node_ids;
    float *random_values;
    int index;
    float hero_distance;

    if (self->in_view != 0 && fast_vec_dist(self->position, g_camera_l04_position) < 24.0f) {
        moby_update_ground_check(self);
        self->shadow_range = 22;
    }
    if ((g_game_mode_alt == 2 || g_game_l04_mode == 2) && g_race_mode_started_flag == 0 && g_current_map_index != 11) {
        H(self, 0x34) = (H(self, 0x34) | 0x41) & ~0x1000;
        I(self, 0x98) = 0;
        g_race_mode_started_flag = 1;
        return;
    }
    if (g_game_mode_alt != 2 && g_game_l04_mode != 2 && g_race_mode_started_flag != 0) {
        H(self, 0x34) = (H(self, 0x34) & ~0x41) | 0x1000;
        I(self, 0x98) = I(P(self, 0x24), 0x10);
        g_race_mode_started_flag = 0;
    }
    switch (self->state) {
    case 0:
        ((HoverbikeRacerVars *)pvars)->unk_748 = -1;
        ((HoverbikeRacerVars *)pvars)->unk_74C = -1;
        ((HoverbikeRacerVars *)pvars)->crash_effect = -1;
        ((HoverbikeRacerVars *)pvars)->unk_3BC = -1;
        ((HoverbikeRacerVars *)pvars)->unk_328 = -1;
        ((HoverbikeRacerVars *)pvars)->sound = -1;
        ((HoverbikeRacerVars *)pvars)->unk_334 = -1;
        g_race_callback_a = race_set_state_flags_a;
        g_race_callback_b = ref_L04_00419918_00;
        g_race_callback_c = race_set_state_flags_c;
        g_race_callback_d = ref_L04_00419918_00;
        set_identity_rotation_rows(g_route_frame_delta);
        g_race_controller = self;
        barlow_init_animation_paths();
        self->update_dist = 0x40;
        H(self, 0x32) = 0x40;
        self->state = 1;
        race_recompute_branch_route_links(self);
        H(self, 0x34) |= 0x400;
        if (g_arena_state_flag == 3) {
            g_race_voice_busy_flag = 1;
            hero_reset_position_and_direction(NODE(I(pvars, 0x19C)) + 0x30, NODE(I(pvars, 0x19C)) + 0x70, 0, 1);
            g_arena_state_flag = 0;
            state_set_flag_one();
        } else {
            g_race_voice_busy_flag = 0;
        }
        *(Quad *)((HoverbikeRacerVars *)pvars)->unk_2D0 = Q(self, 0x10);
        *(Quad *)((HoverbikeRacerVars *)pvars)->unk_2E0 = Q(self, 0xF0);
        qzero(pvars + 0x290);
        qzero(pvars + 0x2A0);
        ((HoverbikeRacerVars *)pvars)->anim_id = -1;
        ((HoverbikeRacerVars *)pvars)->unk_494 = -1;
        ((HoverbikeRacerVars *)pvars)->unk_660 = 0.01f;
        ((HoverbikeRacerVars *)pvars)->unk_664 = 0.02f;
        ((HoverbikeRacerVars *)pvars)->unk_668 = 0.03f;
        ((HoverbikeRacerVars *)pvars)->unk_66C = 0.04f;
        ((HoverbikeRacerVars *)pvars)->anim_frame = 0;
        ((HoverbikeRacerVars *)pvars)->unk_498 = 0;
        ((HoverbikeRacerVars *)pvars)->unk_640 = 0;
        if (g_current_map_index == 4) {
            ((HoverbikeRacerVars *)pvars)->unk_648 = 0x48;
            ((HoverbikeRacerVars *)pvars)->unk_644 = 0x4D;
        } else {
            ((HoverbikeRacerVars *)pvars)->unk_648 = 0x41;
            ((HoverbikeRacerVars *)pvars)->unk_644 = 0x42;
        }
        ((HoverbikeRacerVars *)pvars)->unk_768 = 0;
        ((HoverbikeRacerVars *)pvars)->unk_764 = 40;
        random_values = (float *)(pvars + 0x370);
        for (k = 0; k < 21; k++) {
            int index = ((int *)(pvars + 0x1E4))[k];

            if (index != -1) {
                u8 *rider = P(MOBY(index), 0x68);

                I(rider, 0x120) = -1;
                I(rider, 0x124) = 0;
                I(rider, 0x1C4) = -1;
                I(rider, 0x1C8) = 0;
            }
        }
        ((HoverbikeRacerVars *)pvars)->finish_count = 0;
        ((HoverbikeRacerVars *)pvars)->win_count = 0;
        for (k = 0; k < 5; k++) {
            ((HoverbikeRacerVars *)pvars)->win_count += race_get_course_win_count(k);
            ((HoverbikeRacerVars *)pvars)->finish_count += race_get_course_finish_count(k);
        }
        for (k = 0; k < 6; k++) {
            random_values[k] = math_random_float_range(0.0f, 1.0f);
        }
        if (g_current_map_index == 11 && race_get_course_win_count(0) > 0 && g_item_owned_flags[ITEM_CHARGE_BOOTS] == 0) {
            help_unlock_entry(0x36);
        } else if (g_current_map_index == 4 && race_get_course_win_count(0) > 0) {
            moby_mark_flag_and_append_to_list(5);
        }
        if (((HoverbikeRacerVars *)pvars)->in_air == 0) {
            AttachManipulator(self, 5, pvars + 0x440);
        }
        return;
    case 1:
        ready = g_race_voice_busy_flag != 0;
        if (((HoverbikeRacerVars *)pvars)->finish_moby == -1 || flag_is_third_pending_set(MOBY(I(pvars, 0x238))) != 0) {
            math_step_angle_offset(self, pvars, 0.02f, 0.00029f);
            ready = 1;
            F(self, 0x18) = ((HoverbikeRacerVars *)pvars)->unk_2D0[2] + FastSin(((HoverbikeRacerVars *)pvars)->angle) * 0.04f;
            qzero_nc(temp_position);
            temp_position[0] = ((HoverbikeRacerVars *)pvars)->angle;
            mat_build_rotation_from_angles(pvars + 0x450, temp_position);
            if (((HoverbikeRacerVars *)pvars)->finish_moby != -1) {
                u8 *m = MOBY(I(pvars, 0x238));

                I(m, 0x98) = 0;
                H(m, 0x34) |= 0x43;
                if (((HoverbikeRacerVars *)pvars)->third_moby != -1) {
                    m = MOBY(I(pvars, 0x1E0));
                    I(m, 0x98) = 0;
                    H(m, 0x34) |= 0x43;
                }
            }
        }
        hero_distance = fast_vec_dist(g_hero.motion.pos, self->position);
        if (g_race_voice_busy_flag == 0) {
            if (!ready || !(hero_distance < 5.5f) || g_game_tick_counter < 4) {
                return;
            }
            if (I((char *)&g_hero, 0x229C) == 0x1F || I((char *)&g_hero, 0x2294) == 0x1D
                || I((char *)&g_hero, 0x2294) == 0x1C || I((char *)&g_hero, 0x2294) == 1
                || g_game_l04_mode == 2 || g_game_mode_alt == 2) {
                return;
            }
            if (g_race_voice_pending == 0 && snd_is_voice_playing_for_owner(self, ((HoverbikeRacerVars *)pvars)->sound) == 0) {
                ((HoverbikeRacerVars *)pvars)->sound = snd_start_in_slot(g_current_map_index == 4 ? 0x16 : 0x1A, 5, self);
                snd_set_slot_field(((HoverbikeRacerVars *)pvars)->sound, FloatToInt(IntToFloat(0x400) * 0.75f));
            }
        }
        TryClaimNotice(4, 0x27A1, 1);
        if (g_race_voice_busy_flag == 0 && g_race_voice_pending == 0 && !(g_pad_held_flags & 0x10)) {
            return;
        }
        {
            int sound = ((HoverbikeRacerVars *)pvars)->sound;

            if (sound != -1) {
                VoicePoolRow *slot = VOICE_ROW(sound);

                if ((char *)slot->voice.moby == (char *)self && slot->voice.state) {
                    snd_stop_voice(sound);
                }
            }
            ((HoverbikeRacerVars *)pvars)->sound = -1;
        }
        if (g_current_map_index == 0xCE) {
            hero_l04_set_move_state(HERO_STATE_BIKE_RACE, 1);
        } else {
            if (((HoverbikeRacerVars *)pvars)->start_moby != -1) {
                if (((HoverbikeRacerVars *)pvars)->second_moby != -1) {
                    level_capture_checkpoint_state(NODE(I(pvars, 0x19C)) + 0x30, NODE(I(pvars, 0x19C)) + 0x70);
                } else {
                    level_capture_checkpoint_state(self->position, self->rot);
                }
                FadeToBlack(0x10);
                hero_reset_position_and_direction(NODE(I(pvars, 0x198)) + 0x30, NODE(I(pvars, 0x198)) + 0x70, 0x31, 1);
                Q(self, 0x10) = Q(NODE(I(pvars, 0x198)), 0x30);
                Q(self, 0xF0) = Q(NODE(I(pvars, 0x198)), 0x70);
            }
            hero_l04_set_move_state(HERO_STATE_RIDE, 1);
            load_scene_chunk(1, ((HoverbikeRacerVars *)pvars)->request_key);
            ((HoverbikeRacerVars *)pvars)->move.flags |= 1;
            ((HoverbikeRacerVars *)pvars)->finish_count = 0;
            ((HoverbikeRacerVars *)pvars)->move.max_step_up = 2.0f;
            *(int *)&((HoverbikeRacerVars *)pvars)->move.arrive_distance = 0;
            ((HoverbikeRacerVars *)pvars)->move.accel = 0.008333334f;
            ((HoverbikeRacerVars *)pvars)->move.clearance = 0.1f;
            ((HoverbikeRacerVars *)pvars)->move.radius = 0.25f;
            ((HoverbikeRacerVars *)pvars)->move.max_step_down = 2.0f;
            ((HoverbikeRacerVars *)pvars)->move.max_slope = 1.0f;
            ((HoverbikeRacerVars *)pvars)->move.braking = 0.008333334f;
            ((HoverbikeRacerVars *)pvars)->move.max_speed = 0.5f;
            ((HoverbikeRacerVars *)pvars)->move.gravity = 0.0033333334f;
            ((HoverbikeRacerVars *)pvars)->node = 0;
            g_current_lap = 0;
            g_race_time_ticks = 0;
            g_race_progress_counter = 0;
            ((HoverbikeRacerVars *)pvars)->unk_31C = 0;
        }
        H(self, 0x34) |= 0x41;
        {
            u8 *m = 0;

            if (((HoverbikeRacerVars *)pvars)->linked_moby != -1) {
                m = MOBY(I(pvars, 0x1DC));
            }
            if (m != 0) {
                H(m, 0x34) |= 0x41;
                if (g_race_bike_child_moby != 0) {
                    H(g_race_bike_child_moby, 0x34) |= 0x41;
                }
            }
        }
        self->state = 2;
        if (g_race_voice_pending != 0) {
            self->command = 2;
        } else {
            level_store_value_pair(0, race_draw_results_panel);
            self->command = 0;
        }
        g_race_voice_busy_flag = 0;
        ((HoverbikeRacerVars *)pvars)->race_frames = 150;
        self->update_dist = 0xFF;
        level_release_matching_resource(4);
        g_hero.hide_hero = 1;
        I(P((char *)&g_hero, 0x2290), 0x98) = 0;
        script_queue_keyed_request(((HoverbikeRacerVars *)pvars)->request_key, -1);
        return;
    case 2:
        if (I((char *)&g_hero, 0x2294) == 0x86) {
            u8 *bike = P((char *)&g_hero, 0x2290);
            float ratio = F(bike, 0x2C) / F(P(bike, 0x24), 0x24);

            F(self, 0x2C) = F(P(self, 0x24), 0x24) * ratio;
            return;
        }
        if (g_race_state_request != 0) {
            g_race_state_flags = 2;
            UpdateSoundVoices();
            FadeToBlack(0x10);
            if (g_race_state_request == 2) {
                race_reset_controller(self, 1);
            } else {
                race_reset_controller(self, 0);
            }
            g_race_state_request = 0;
            return;
        }
        if (g_race_end_request != 0) {
            g_race_state_flags = 1;
            H(self, 0x34) &= ~0x41;
            racer_release_link_state(self, pvars);
            ((HoverbikeRacerVars *)pvars)->unk_320 = -1;
            self->state = 4;
            g_race_end_request = 0;
            return;
        }
        switch (self->command) {
        case 0:
            g_level_l04_event_flag = 0;
            UpdateRaceSelectionMenu(self, pvars);
            level_store_value_pair(0, race_draw_results_panel);
            return;
        case 1:
            hoverbike_update_rider_entry_state(self, pvars);
            if (*(u8 *)&g_pad_held_flags != 0) {
                snd_play_from_global_bank(4, 0, 0);
                self->command = 3;
            }
            return;
        case 2:
            g_race_state_flags = 0;
            bike_moby = 0;
            if (((HoverbikeRacerVars *)pvars)->linked_moby != -1) {
                bike_moby = MOBY(I(pvars, 0x1DC));
            }
            if (bike_moby != 0) {
                H(bike_moby, 0x34) &= ~0x41;
                if (g_race_bike_child_moby != 0) {
                    H(g_race_bike_child_moby, 0x34) &= ~0x41;
                }
                Q(bike_moby, 0x10) = Q(self, 0x10);
                Q(bike_moby, 0xF0) = Q(self, 0xF0);
                bike_moby[0x30] = 0;
                anim_start_immediate(bike_moby, 0, 0);
                func_002A05A8(bike_moby);
                func_002A0F48(bike_moby);
            }
            H(self, 0x34) &= ~0x41;
            g_race_banner_timer = 0;
            g_race_warning_stage = 0;
            level_store_value_pair(0, hud_draw_race_ruler);
            g_race_l04_state_flag_c_2 = 0;
            g_race_trick_state = 0;
            trail_clear_by_owner(0);
            g_race_bike_mode = 0;
            hoverbike_init_race_course(self);
            g_hero.hide_hero = 1;
            I(P((char *)&g_hero, 0x2290), 0x98) = 0;
            if (g_race_voice_pending != 0) {
                self->command = 1;
                H(self, 0x96) = 120;
                g_race_voice_pending = 0;
                return;
            }
            self->command = 3;
        case 3:
            g_race_mode_active_flag = 0;
            racer_activate_linked(self);
            part_refresh_active_records(self);
            self->command = 4;
        case 4:
            hoverbike_update_rider_entry_state(self, pvars);
            if (((HoverbikeRacerVars *)pvars)->race_frames < 120 && g_race_warning_stage == 0) {
                PlayMobySound(0xD, 0, self);
                g_race_warning_stage++;
            } else if (((HoverbikeRacerVars *)pvars)->race_frames < 90 && g_race_warning_stage == 1) {
                PlayMobySound(0xD, 0, self);
                g_race_warning_stage++;
            } else if (((HoverbikeRacerVars *)pvars)->race_frames < 60 && g_race_warning_stage == 2) {
                PlayMobySound(0xD, 0, self);
                g_race_warning_stage++;
            } else if (((HoverbikeRacerVars *)pvars)->race_frames < 30 && g_race_warning_stage == 3) {
                PlayMobySound(0xD, 0, self);
                g_race_warning_stage++;
            }
            fast_dec_word_timer(&((HoverbikeRacerVars *)pvars)->race_frames);
            if (((HoverbikeRacerVars *)pvars)->race_frames != 0) {
                return;
            }
            PlayMobySound(0xE, 0, self);
            self->command = 5;
            if (g_pad_pressed_flags & 0x40) {
                g_race_l04_state_flag_c_2 = 0;
            } else {
                g_race_l04_state_flag_c_2 = 1;
            }
            return;
        case 5:
            hoverbike_update_rider_entry_state(self, pvars);
            if (g_race_state_flag_d != 0) {
                subtitle_request_voice_line(0xA26, 0x7D);
                g_race_state_flag_d = 0;
            }
            if (race_update_player_progress(self, pvars) != 0) {
                return;
            }
            hoverbike_update_rail_grind_trick(self, pvars);
            gfx_add_draw_callback_third(racer_draw_glow_effects, self);
            if (F(self, 0x18) < ((HoverbikeRacerVars *)pvars)->bounce_z || racer_is_in_jump_window(((HoverbikeRacerVars *)pvars)->anim_id, ((HoverbikeRacerVars *)pvars)->anim_frame, F(self, 0x18)) != 0) {
                racer_release_sound_handles(self, pvars);
                self->command = 6;
                H(self, 0x96) = 1;
            }
            if (g_race_voice_state == 0) {
                return;
            }
            FadeToBlack(0x10);
            race_reset_controller(self, 1);
            ((HoverbikeRacerVars *)pvars)->finish_count = 0;
            g_race_voice_state = 0;
            return;
        case 6:
            if (((HoverbikeRacerVars *)pvars)->bomb != 0) {
                I(P(P(pvars, 0x4C4), 0x68), 0x1C0) = 0;
                ((HoverbikeRacerVars *)pvars)->bomb = 0;
            }
            if (((HoverbikeRacerVars *)pvars)->has_crashed != 0) {
                ((HoverbikeRacerVars *)pvars)->has_crashed = 0;
            }
            ((HoverbikeRacerVars *)pvars)->is_drifting = 0;
            gfx_add_draw_callback_third(racer_draw_glow_effects, self);
            bike_moby = 0;
            ((HoverbikeRacerVars *)pvars)->unk_30C = 0;
            ((HoverbikeRacerVars *)pvars)->unk_27C = 0;
            if (((HoverbikeRacerVars *)pvars)->linked_moby != -1) {
                bike_moby = MOBY(I(pvars, 0x1DC));
            }
            racer_release_sound_handles(self, pvars);
            if (bike_moby != 0) {
                H(bike_moby, 0x34) |= 0x41;
                if (g_race_bike_child_moby != 0) {
                    H(g_race_bike_child_moby, 0x34) |= 0x41;
                }
                F(bike_moby, 0x2C) = F(P(bike_moby, 0x24), 0x24) * 0.25f;
                H(bike_moby, 0x32) = 0x7F;
                bike_moby[0x31] = 1;
                Q(bike_moby, 0x10) = Q(self, 0x10);
                Q(bike_moby, 0xF0) = Q(self, 0xF0);
                bike_moby[0x30] = 0;
                func_002A05A8(bike_moby);
                func_002A0F48(bike_moby);
                H(bike_moby, 0x34) |= 6;
            }
            if (--H(self, 0x96) != 0) {
                return;
            }
            FadeToBlack(0x10);
            node_ids = (IdList *)(pvars + 0x110);
            index = node_ids->v[((HoverbikeRacerVars *)pvars)->node];
            if (index != -1) {
                Q(temp_position, 0) = Q(NODE(index), 0x30);
                Q(temp_rotation, 0) = Q(NODE(node_ids->v[I(pvars, 0x270)]), 0x70);
            } else if (((HoverbikeRacerVars *)pvars)->start_moby == -1) {
                hero_record_play_counters();
                return;
            } else {
                Q(temp_position, 0) = Q(NODE(I(pvars, 0x198)), 0x30);
                Q(temp_rotation, 0) = Q(NODE(I(pvars, 0x198)), 0x70);
            }
            g_level_float_setting = 1.0f;
            cam_set_transition_frames(10.0f);
            if (coll_test_point(temp_position, 4, self, ((HoverbikeRacerVars *)pvars)->move.radius) != 0) {
                Q(temp_position, 0) = g_collision_quad;
            }
            racer_reset_state(self, 1);
            trail_clear_by_owner(self);
            hero_reset_position_and_direction(temp_position, temp_rotation, 0x31, 1);
            g_hero.item_select_blocked = 1;
            g_hero.hide_hero = 1;
            ((HoverbikeRacerVars *)pvars)->unk_49C = -1;
            ((HoverbikeRacerVars *)pvars)->unk_4A0 = -1;
            ((HoverbikeRacerVars *)pvars)->steer = -1.0f;
            ((HoverbikeRacerVars *)pvars)->unk_4B0 = 0;
            ((HoverbikeRacerVars *)pvars)->unk_4A8 = 0;
            ((HoverbikeRacerVars *)pvars)->unk_4AC = 0;
            Q(self, 0x10) = Q(temp_position, 0);
            Q(self, 0xF0) = Q(temp_rotation, 0);
            FindNearestRoutePoint(self, pvars, &((HoverbikeRacerVars *)pvars)->anim_id, &((HoverbikeRacerVars *)pvars)->anim_frame, &((HoverbikeRacerVars *)pvars)->race_distance, g_current_lap);
            H(self, 0x34) &= ~0x41;
            if (bike_moby != 0) {
                Q(bike_moby, 0x10) = Q(self, 0x10);
                Q(bike_moby, 0xF0) = Q(self, 0xF0);
                anim_start_immediate(bike_moby, 0, 0);
                func_002A05A8(bike_moby);
                func_002A0F48(bike_moby);
                H(bike_moby, 0x34) &= ~0x41;
                if (g_race_bike_child_moby != 0) {
                    H(g_race_bike_child_moby, 0x34) &= ~0x41;
                }
            }
            self->command = 5;
            self->update_dist = 0xFF;
            H(self, 0x34) |= 0x400;
            return;
        }
        return;
    case 3:
        g_race_state_flags = 1;
        hoverbike_update_rider_entry_state(self, pvars);
        g_race_extra_ticks++;
        if (F(self, 0x18) < ((HoverbikeRacerVars *)pvars)->bounce_z || racer_is_in_jump_window(((HoverbikeRacerVars *)pvars)->anim_id, ((HoverbikeRacerVars *)pvars)->anim_frame, F(self, 0x18)) != 0) {
            float ahead, along;
            int node = FindNearestRoutePointIndex(self, ((HoverbikeRacerVars *)pvars)->path, 1);

            /* The path's points are 16-byte records from +0x10. */
            Q(self, 0x10) = Q(((Vector *)P(pvars, 0x6D0))[node], 0x10);
            along = IntToFloat(node) * F(P(pvars, 0x6D0), 0x1C);
            if (g_race_bike_mode != 0) {
                ahead = along + 15.0f;
            } else {
                ahead = along + 5.0f;
            }
            ((HoverbikeRacerVars *)pvars)->ahead = ahead;
            anim_sample_key_track(ahead, F(P(pvars, 0x6D0), 0x1C), ((HoverbikeRacerVars *)pvars)->path, pvars + 0x654, pvars + 0x6D4, &((HoverbikeRacerVars *)pvars)->lean);
            FindNearestRoutePoint(self, pvars, &((HoverbikeRacerVars *)pvars)->anim_id, &((HoverbikeRacerVars *)pvars)->anim_frame, &((HoverbikeRacerVars *)pvars)->race_distance, g_current_lap);
        }
        level_store_value_pair(0, DrawRaceStandingsHud);
        fast_dec_word_timer(&((HoverbikeRacerVars *)pvars)->bomb_delay);
        if (g_race_init_flag == 0) {
            if (((HoverbikeRacerVars *)pvars)->bomb_delay > 0 || !(g_pad_held_flags & 0x10)) {
                return;
            }
            g_race_init_flag = 1;
            g_race_float_param = 0.05f;
            g_race_state_value = 0;
        }
        if (g_race_state_value != 1) {
            return;
        }
        snd_ContinueAllSoundsInGroup(0x5D);
        snd_Pump();
        D_L04_001A8ED0_flags[5] = 0;
        racer_release_link_state(self, pvars);
        self->state = 4;
        script_queue_keyed_request(((HoverbikeRacerVars *)pvars)->request_key, -1);
        return;
    case 4:
        g_race_state_flags = 1;
        I(g_camera_l04_state, 0x160) = 0;
        I(g_camera_l04_state, 0x168) = 0;
        I(g_camera_l04_state, 0x180) = 0;
        I(g_camera_l04_state, 0x188) = 0;
        I(g_camera_l04_state, 0x16C) = 0;
        if (g_race_init_flag == 0) {
            g_race_init_flag = 1;
            g_race_float_param = 0.05f;
            g_race_state_value = 0;
        }
        if ((unsigned int)(g_race_state_value - 1) >= 2) {
            return;
        }
        part_refresh_active_records(self);
        g_race_state_flags = 0;
        H(self, 0x34) &= ~0x41;
        level_store_value_pair(0, 0);
        if (((HoverbikeRacerVars *)pvars)->second_moby != -1) {
            if (((HoverbikeRacerVars *)pvars)->unk_320 == -1 || (g_current_race_index == 0 && race_get_course_win_count(0) == 1)) {
                u8 *bike;

                scene_chunk = ((HoverbikeRacerVars *)pvars)->scene_chunk_480;
                if (g_current_map_index == 11) {
                    scene_chunk = ((HoverbikeRacerVars *)pvars)->scene_chunk_484;
                }
                Q(temp_position, 0) = Q(NODE(I(pvars, 0x19C)), 0x70);
                if (g_level_l04_event_flag != 0) {
                    temp_position[2] = 0.92f;
                }
                if (I(pvars, 0x320) == 1 && g_current_race_index == 0) {
                    g_current_race_index = I(pvars, 0x320);
                }
                if (g_race_bike_child_moby != 0) {
                    DeleteMoby(g_race_bike_child_moby);
                    g_race_bike_child_moby = 0;
                }
                bike = P((char *)&g_hero, 0x2290);
                g_hero.hide_hero = 0;
                I(bike, 0x98) = I(P(bike, 0x24), 0x10);
                hero_reset_position_and_direction(NODE(I(pvars, 0x19C)) + 0x30, temp_position, 0, 1);
                {
                    u8 *ride = P((char *)&g_hero, 0x2290);

                    F(ride, 0x2C) = F(P(ride, 0x24), 0x24);
                }
                Q(self, 0x10) = Q(pvars, 0x2D0);
                Q(self, 0xF0) = Q(pvars, 0x2E0);
                self->state = 1;
                F(self, 0x2C) = F(P(self, 0x24), 0x24);
                load_scene_chunk(0, scene_chunk);
                {
                    float q = FastSin(0.56217057f) / FastCos(0.56217057f);

                    g_projection_scale_float = q;
                }
                UpdateViewContext();
                for (k = 0; k < 21; k++) {
                    int index = ((int *)(pvars + 0x1E4))[k];

                    if (index != -1) {
                        u8 *rider = P(MOBY(index), 0x68);

                        I(rider, 0x2C8) = 0;
                        rider[0x251] = 0;
                        if (P(rider, 0x8C) != 0) {
                            DeleteMoby(P(rider, 0x8C));
                            P(rider, 0x8C) = 0;
                        }
                    }
                }
                return;
            }
            if (race_get_course_win_count(g_current_race_index) == 1) {
                g_current_race_index++;
                if (g_current_race_index >= 5) {
                    g_current_race_index = 4;
                }
            }
            race_reset_controller(self, 1);
        } else {
            race_reset_controller(self, 1);
            g_race_voice_state = 0;
        }
        return;
    }
}
