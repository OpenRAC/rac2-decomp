#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/cuboid.h"
#include "structs/collision.h"
#include "enums/level.h"
#include "enums/game_mode.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/render.h"
#include "game/ui.h"
/* update_hoverbike_race_pal, the PAL copy of UpdateHoverbikeRace: the same C, where rename hero_reset_position_and_direction becomes hero_reset_position_and_direction_pal; rename hero_set_move_state_l04 becomes hero_set_move_state_l04_pal; rename level_load_chunk becomes level_load_chunk_pal; rename level_store_value_pair becomes level_store_value_pair_pal; rename UpdateSoundVoices becomes UpdateSoundVoices_pal; rename race_reset_controller becomes race_reset_controller_pal; rename hoverbike_update_ride becomes hoverbike_update_ride_pal; rename MobyAnimAdvance becomes func_PAL_002A0F68; rename subtitle_request_voice_line becomes subtitle_request_voice_line_pal; rename race_update_player_progress becomes race_update_player_progress_pal; rename race_update_rival_aim becomes race_update_rival_aim_pal; rename hero_record_death becomes hero_record_death_pal. */
/* update_hoverbike_race_pal, the hoverbike race controller of Barlow and Joba. Its own -G8 unit,
 * built with -g (config/cflags.txt): the line notes give retail's nop pair before case 2's div.s. */
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/hoverbike_racer.h"
#include "pvars/enemy_hoverbike.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "structs/pad.h"
#include "game/vehicles.h"
#include "game/particles.h"

typedef float Vector[4] __attribute__((aligned(16)));

extern int g_current_map_index MACRO_ADDR;
extern int g_arena_state_flag MACRO_ADDR;
extern unsigned char g_item_owned_flags[] MACRO_ADDR;
extern int g_race_fade_active MACRO_ADDR;
extern float g_race_fade_step MACRO_ADDR;
extern int g_race_fade_phase MACRO_ADDR;
extern int g_race_state_flags MACRO_ADDR;
/* The race flag words; [5] is the flag UpdateRacerRouteChoice sets. */
extern int D_L04_001A8ED0_flags[] __asm__("D_L04_001A8ED0") MACRO_ADDR;
extern int g_current_game_mode_l04 MACRO_ADDR;
extern int g_requested_game_mode_l04 MACRO_ADDR;
extern int g_current_lap MACRO_ADDR;
extern int g_race_time_ticks MACRO_ADDR;
extern void *g_race_callback_a MACRO_ADDR;
extern void *g_race_callback_b MACRO_ADDR;
extern void *g_race_callback_c MACRO_ADDR;
extern void *g_race_callback_d MACRO_ADDR;
extern Moby *g_race_bike_child_moby __attribute__((sda));
extern int g_race_bike_mode __attribute__((sda));
extern int g_race_extra_ticks __attribute__((sda));
extern int g_race_opens_itself __attribute__((sda));
extern int g_race_restart_request __attribute__((sda));
extern int g_race_state_request __attribute__((sda));
extern int g_current_race_index __attribute__((sda));
/* g_race_state_flag_b in Barlow; in Joba that name is bound to another variable. */
extern int g_race_end_request __attribute__((sda));
extern Moby *g_race_controller __attribute__((sda));
extern int g_race_progress_counter __attribute__((sda));
extern int g_race_banner_timer __attribute__((sda));
extern int g_race_skips_menu __attribute__((sda));
extern int g_race_crash_request __attribute__((sda));
extern int g_race_can_boost_start __attribute__((sda));
extern int g_race_state_flag_d __attribute__((sda));
extern int g_race_aim_lost_state __attribute__((sda));
extern int g_level_event_flag_l04 __attribute__((sda));
extern int g_race_hidden_by_scene __attribute__((sda));
extern float g_black_fade_l04 __attribute__((sda));
extern int g_level_frame_count_l04 __attribute__((sda));
extern Moby *g_moby_pool_start_l04 MACRO_ADDR;
extern Cuboid *g_cuboids_l04 MACRO_ADDR;
extern int g_race_warning_stage MACRO_ADDR;
extern char g_route_frame_delta[] MACRO_ADDR;
extern CameraSystem g_camera_l04;
extern char g_camera_eye_l04[];
extern CollisionHit g_collision_hit_l04;
extern float g_fov_tangent_l04 NOT_SDA;
extern void hero_record_death_pal(void);
extern void hero_reset_position_and_direction_pal(void *, void *, int, int);
extern int hero_set_move_state_l04_pal(int, int);
extern int subtitle_request_voice_line_pal(int, int);
extern void level_load_chunk_pal(int, int);
extern void level_store_value_pair_pal(int, void *);
extern void func_PAL_002A0F68(void *);
extern int level_release_matching_resource(int);
extern int UpdateSoundVoices_pal(void);
extern void part_refresh_active_records(void *);
extern void racer_activate_linked(void *);
extern void race_reset_controller_pal(void *, int);
extern void FindNearestRoutePoint(void *, void *, void *, void *, void *, int);
extern int race_update_player_progress_pal(void *, void *);
extern void hoverbike_update_ride_pal(void *, void *);
extern void race_update_rival_aim_pal(void *, void *);
extern void barlow_init_animation_paths(void);
/* race_set_state_flag_b in Barlow; Joba places its copy elsewhere. */
extern void race_set_state_flag_b_any(void);
extern void racer_draw_glow_effects(void);


/* The hoverbike race controller of Barlow and Joba: spawns the bikes and the course, waits for
   the hero to mount, runs the countdown, the race and the finish, and puts everything back. */
void update_hoverbike_race_pal(Moby *self)
{
    Vector temp_position;
    Vector temp_rotation;
    HoverbikeRacerVars *s = self->pvars;
    Moby *bike_moby;
    int k, flag, path;
    float *random_values;
    int index;
    float hero_distance;

    if (self->in_view != 0 && fast_vec_dist(self->position, g_camera_eye_l04) < 24.0f) {
        moby_update_ground_check(self);
        self->shadow_range = 22;
    }
    if ((g_requested_game_mode_l04 == GAME_MODE_CUTSCENE || g_current_game_mode_l04 == GAME_MODE_CUTSCENE) && g_race_hidden_by_scene == 0 && g_current_map_index != LEVEL_JOBA) {
        self->flags = (self->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & ~MOBY_IS_TARGET;
        self->collision = 0;
        g_race_hidden_by_scene = 1;
        return;
    }
    if (g_requested_game_mode_l04 != GAME_MODE_CUTSCENE && g_current_game_mode_l04 != GAME_MODE_CUTSCENE && g_race_hidden_by_scene != 0) {
        self->flags = (self->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | MOBY_IS_TARGET;
        self->collision = self->pclass->collision;
        g_race_hidden_by_scene = 0;
    }
    switch (self->state) {
    case 0:
        s->water_voice = -1;
        s->water_voice_2 = -1;
        s->boost_voice = -1;
        s->slide_voice = -1;
        s->scrape_voice = -1;
        s->sound = -1;
        s->engine_voice = -1;
        g_race_callback_a = race_set_state_flags_a;
        g_race_callback_b = race_set_state_flag_b_any;
        g_race_callback_c = race_set_state_flags_c;
        g_race_callback_d = race_set_state_flag_b_any;
        set_identity_rotation_rows(g_route_frame_delta);
        g_race_controller = self;
        barlow_init_animation_paths();
        self->update_dist = 0x40;
        self->draw_dist = 0x40;
        self->state = 1;
        race_recompute_branch_route_links(self);
        self->flags |= MOBY_HAS_SHADOW;
        if (g_arena_state_flag == 3) {
            g_race_opens_itself = 1;
            hero_reset_position_and_direction_pal(g_cuboids_l04[s->exit_area].position, g_cuboids_l04[s->exit_area].rotation, 0, 1);
            g_arena_state_flag = 0;
            state_set_flag_one();
        } else {
            g_race_opens_itself = 0;
        }
        VEC_QUAD(s->start_position) = VEC_QUAD(self->position);
        VEC_QUAD(s->start_rotation) = VEC_QUAD(self->rot);
        qzero(s->velocity);
        qzero(s->last_velocity);
        s->course_path = -1;
        s->marker_path = -1;
        s->unk_660 = 0.01f;
        s->unk_664 = 0.02f;
        s->unk_668 = 0.03f;
        s->unk_66C = 0.04f;
        s->course_point = 0;
        s->marker_segment = 0;
        s->has_boost_trail = 0;
        if (g_current_map_index == LEVEL_BARLOW) {
            s->shield_flare_texture = 0x48;
            s->shield_flash_texture = 0x4D;
        } else {
            s->shield_flare_texture = 0x41;
            s->shield_flash_texture = 0x42;
        }
        s->has_glow = 0;
        s->glow_time = 33;
        random_values = s->phases;
        for (k = 0; k < 21; k++) {
            int index = s->racers[k];

            if (index != -1) {
                EnemyHoverbikeVars *rider = g_moby_pool_start_l04[index].pvars;

                rider->course_path = -1;
                rider->course_point = 0;
                rider->marker_path = -1;
                rider->marker_segment = 0;
            }
        }
        s->loss_count = 0;
        s->win_count = 0;
        for (k = 0; k < 5; k++) {
            s->win_count += race_get_course_win_count(k);
            s->loss_count += race_get_course_finish_count(k);
        }
        for (k = 0; k < 6; k++) {
            random_values[k] = math_random_float_range(0.0f, 1.0f);
        }
        if (g_current_map_index == LEVEL_JOBA && race_get_course_win_count(0) > 0 && g_item_owned_flags[ITEM_CHARGE_BOOTS] == 0) {
            give_item(ITEM_CHARGE_BOOTS);
        } else if (g_current_map_index == LEVEL_BARLOW && race_get_course_win_count(0) > 0) {
            level_set_visited(5);
        }
        if (s->handlebar.attached == 0) {
            AttachManipulator(self, 5, &s->handlebar);
        }
        return;
    case 1:
        flag = g_race_opens_itself != 0;
        if (s->broken_bike == -1 || moby_is_switched_on(&g_moby_pool_start_l04[s->broken_bike]) != 0) {
            math_step_angle_offset(self, s, 0.02f, 0.00029f);
            flag = 1;
            self->position[2] = s->start_position[2] + FastSin(s->angle) * 0.04f;
            qzero_nc(temp_position);
            temp_position[0] = s->angle;
            mat_build_rotation_from_angles(&s->handlebar.quat, temp_position);
            if (s->broken_bike != -1) {
                Moby *m = &g_moby_pool_start_l04[s->broken_bike];

                m->collision = 0;
                m->flags |= MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_ANIM;
                if (s->broken_bike_part != -1) {
                    m = &g_moby_pool_start_l04[s->broken_bike_part];
                    m->collision = 0;
                    m->flags |= MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_ANIM;
                }
            }
        }
        hero_distance = fast_vec_dist(g_hero.motion.pos, self->position);
        if (g_race_opens_itself == 0) {
            if (!flag || !(hero_distance < 5.5f) || g_level_frame_count_l04 < 4) {
                return;
            }
            if (g_hero.state.control_mode == 0x1F || g_hero.state.current == 0x1D
                || g_hero.state.current == 0x1C || g_hero.state.current == 1
                || g_current_game_mode_l04 == GAME_MODE_CUTSCENE || g_requested_game_mode_l04 == GAME_MODE_CUTSCENE) {
                return;
            }
            if (g_race_skips_menu == 0 && snd_is_voice_playing_for_owner(self, s->sound) == 0) {
                s->sound = snd_start_in_slot(g_current_map_index == LEVEL_BARLOW ? 0x16 : 0x1A, 5, self);
                snd_set_slot_field(s->sound, FloatToInt(IntToFloat(0x400) * 0.75f));
            }
        }
        TryClaimNotice(4, TEXT_ENTER_HOVERBIKE_RACE, 1);
        if (g_race_opens_itself == 0 && g_race_skips_menu == 0 && !(g_pad_state.pressed & PAD_TRIANGLE)) {
            return;
        }
        {
            int sound = s->sound;

            if (sound != -1) {
                VoicePoolRow *slot = VOICE_ROW(sound);

                if ((char *)slot->voice.moby == (char *)self && slot->voice.state) {
                    snd_stop_voice(sound);
                }
            }
            s->sound = -1;
        }
        if (g_current_map_index == 0xCE) {
            hero_set_move_state_l04_pal(HERO_STATE_BIKE_RACE, 1);
        } else {
            if (s->start_area != -1) {
                if (s->exit_area != -1) {
                    level_capture_checkpoint_state(g_cuboids_l04[s->exit_area].position, g_cuboids_l04[s->exit_area].rotation);
                } else {
                    level_capture_checkpoint_state(self->position, self->rot);
                }
                FadeToBlack(0xd);
                hero_reset_position_and_direction_pal(g_cuboids_l04[s->start_area].position, g_cuboids_l04[s->start_area].rotation, 0x31, 1);
                VEC_QUAD(self->position) = VEC_QUAD(g_cuboids_l04[s->start_area].position);
                VEC_QUAD(self->rot) = VEC_QUAD(g_cuboids_l04[s->start_area].rotation);
            }
            hero_set_move_state_l04_pal(HERO_STATE_RIDE, 1);
            level_load_chunk_pal(1, s->request_key);
            s->move.flags |= 1;
            s->loss_count = 0;
            s->move.max_step_up = 2.0f;
            s->move.arrive_distance = 0;
            s->move.accel = 0.012f;
            s->move.clearance = 0.1f;
            s->move.radius = 0.25f;
            s->move.max_step_down = 2.0f;
            s->move.max_slope = 1.0f;
            s->move.braking = 0.012f;
            s->move.max_speed = 0.6f;
            s->move.gravity = 0.0048f;
            s->respawn_area = 0;
            g_current_lap = 0;
            g_race_time_ticks = 0;
            g_race_progress_counter = 0;
            s->passed_checkpoint = 0;
        }
        self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        {
            Moby *m = 0;

            if (s->rider != -1) {
                m = &g_moby_pool_start_l04[s->rider];
            }
            if (m != 0) {
                m->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                if (g_race_bike_child_moby != 0) {
                    g_race_bike_child_moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                }
            }
        }
        self->state = 2;
        if (g_race_skips_menu != 0) {
            self->command = 2;
        } else {
            level_store_value_pair_pal(0, race_draw_results_panel);
            self->command = 0;
        }
        g_race_opens_itself = 0;
        s->race_frames = 125;
        self->update_dist = 0xFF;
        level_release_matching_resource(4);
        g_hero.hide_hero = 1;
        g_hero.moby->collision = 0;
        script_queue_keyed_request(s->request_key, -1);
        return;
    case 2:
        if (g_hero.state.current == 0x86) {
            Moby *bike = g_hero.moby;
            float ratio = bike->scale / bike->pclass->scale;

            self->scale = self->pclass->scale * ratio;
            return;
        }
        if (g_race_state_request != 0) {
            g_race_state_flags = 2;
            UpdateSoundVoices_pal();
            FadeToBlack(0xd);
            if (g_race_state_request == 2) {
                race_reset_controller_pal(self, 1);
            } else {
                race_reset_controller_pal(self, 0);
            }
            g_race_state_request = 0;
            return;
        }
        if (g_race_end_request != 0) {
            g_race_state_flags = 1;
            self->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
            racer_release_link_state(self, s);
            s->place = -1;
            self->state = 4;
            g_race_end_request = 0;
            return;
        }
        switch (self->command) {
        case 0:
            g_level_event_flag_l04 = 0;
            UpdateRaceSelectionMenu(self, s);
            level_store_value_pair_pal(0, race_draw_results_panel);
            return;
        case 1:
            hoverbike_update_ride_pal(self, s);
            if ((u8)g_pad_state.pressed != 0) {
                snd_play_from_global_bank(4, 0, 0);
                self->command = 3;
            }
            return;
        case 2:
            g_race_state_flags = 0;
            bike_moby = 0;
            if (s->rider != -1) {
                bike_moby = &g_moby_pool_start_l04[s->rider];
            }
            if (bike_moby != 0) {
                bike_moby->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
                if (g_race_bike_child_moby != 0) {
                    g_race_bike_child_moby->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
                }
                VEC_QUAD(bike_moby->position) = VEC_QUAD(self->position);
                VEC_QUAD(bike_moby->rot) = VEC_QUAD(self->rot);
                bike_moby->update_dist = 0;
                anim_start_immediate(bike_moby, 0, 0);
                func_PAL_002A0F68(bike_moby);
                refresh_moby_spatial_bounds(bike_moby);
            }
            self->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
            g_race_banner_timer = 0;
            g_race_warning_stage = 0;
            level_store_value_pair_pal(0, hud_draw_race_ruler);
            g_race_can_boost_start = 0;
            g_race_aim_lost_state = 0;
            trail_clear_by_owner(0);
            g_race_bike_mode = 0;
            hoverbike_init_race_course(self);
            g_hero.hide_hero = 1;
            g_hero.moby->collision = 0;
            if (g_race_skips_menu != 0) {
                self->command = 1;
                self->state_time = 100;
                g_race_skips_menu = 0;
                return;
            }
            self->command = 3;
        case 3:
            g_race_crash_request = 0;
            racer_activate_linked(self);
            part_refresh_active_records(self);
            self->command = 4;
        case 4:
            hoverbike_update_ride_pal(self, s);
            if (s->race_frames < 100 && g_race_warning_stage == 0) {
                PlayMobySound(0xD, 0, self);
                g_race_warning_stage++;
            } else if (s->race_frames < 75 && g_race_warning_stage == 1) {
                PlayMobySound(0xD, 0, self);
                g_race_warning_stage++;
            } else if (s->race_frames < 50 && g_race_warning_stage == 2) {
                PlayMobySound(0xD, 0, self);
                g_race_warning_stage++;
            } else if (s->race_frames < 25 && g_race_warning_stage == 3) {
                PlayMobySound(0xD, 0, self);
                g_race_warning_stage++;
            }
            fast_dec_word_timer(&s->race_frames);
            if (s->race_frames != 0) {
                return;
            }
            PlayMobySound(0xE, 0, self);
            self->command = 5;
            if (g_pad_state.held & PAD_CROSS) {
                g_race_can_boost_start = 0;
            } else {
                g_race_can_boost_start = 1;
            }
            return;
        case 5:
            hoverbike_update_ride_pal(self, s);
            if (g_race_state_flag_d != 0) {
                subtitle_request_voice_line_pal(0xA26, 0x7D);
                g_race_state_flag_d = 0;
            }
            if (race_update_player_progress_pal(self, s) != 0) {
                return;
            }
            race_update_rival_aim_pal(self, s);
            gfx_add_draw_callback_third(racer_draw_glow_effects, self);
            if (self->position[2] < s->bounce_z || racer_is_in_jump_window(s->course_path, s->course_point, self->position[2]) != 0) {
                racer_release_sound_handles(self, s);
                self->command = 6;
                self->state_time = 1;
            }
            if (g_race_restart_request == 0) {
                return;
            }
            FadeToBlack(0xd);
            race_reset_controller_pal(self, 1);
            s->loss_count = 0;
            g_race_restart_request = 0;
            return;
        case 6:
            if (s->rival != 0) {
                ((EnemyHoverbikeVars *)s->rival->pvars)->fight_frames = 0;
                s->rival = 0;
            }
            if (s->aim_state != 0) {
                s->aim_state = 0;
            }
            s->can_be_aimed_at = 0;
            gfx_add_draw_callback_third(racer_draw_glow_effects, self);
            bike_moby = 0;
            s->speed = 0;
            s->boost_speed = 0;
            if (s->rider != -1) {
                bike_moby = &g_moby_pool_start_l04[s->rider];
            }
            racer_release_sound_handles(self, s);
            if (bike_moby != 0) {
                bike_moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                if (g_race_bike_child_moby != 0) {
                    g_race_bike_child_moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                }
                bike_moby->scale = bike_moby->pclass->scale * 0.25f;
                bike_moby->draw_dist = 0x7F;
                bike_moby->in_view = 1;
                VEC_QUAD(bike_moby->position) = VEC_QUAD(self->position);
                VEC_QUAD(bike_moby->rot) = VEC_QUAD(self->rot);
                bike_moby->update_dist = 0;
                func_PAL_002A0F68(bike_moby);
                refresh_moby_spatial_bounds(bike_moby);
                bike_moby->flags |= MOBY_NO_UPDATE | MOBY_NO_BOUNDS;
            }
            if (--self->state_time != 0) {
                return;
            }
            FadeToBlack(0xd);
            index = s->respawn_areas[s->respawn_area];
            if (index != -1) {
                VEC_QUAD(temp_position) = VEC_QUAD(g_cuboids_l04[index].position);
                VEC_QUAD(temp_rotation) = VEC_QUAD(g_cuboids_l04[s->respawn_areas[s->respawn_area]].rotation);
            } else if (s->start_area == -1) {
                hero_record_death_pal();
                return;
            } else {
                VEC_QUAD(temp_position) = VEC_QUAD(g_cuboids_l04[s->start_area].position);
                VEC_QUAD(temp_rotation) = VEC_QUAD(g_cuboids_l04[s->start_area].rotation);
            }
            g_black_fade_l04 = 1.0f;
            cam_set_transition_frames(8.0f);
            if (coll_test_point(temp_position, 4, self, s->move.radius) != 0) {
                VEC_QUAD(temp_position) = VEC_QUAD(&g_collision_hit_l04.pushed);
            }
            racer_reset_state(self, 1);
            trail_clear_by_owner(self);
            hero_reset_position_and_direction_pal(temp_position, temp_rotation, 0x31, 1);
            g_hero.item_select_blocked = 1;
            g_hero.hide_hero = 1;
            s->marker_x = -1;
            s->marker_y = -1;
            s->marker_angle = -1.0f;
            s->marker_turn_speed = 0;
            s->marker_x_speed = 0;
            s->marker_y_speed = 0;
            VEC_QUAD(self->position) = VEC_QUAD(temp_position);
            VEC_QUAD(self->rot) = VEC_QUAD(temp_rotation);
            FindNearestRoutePoint(self, s, &s->course_path, &s->course_point, &s->race_distance, g_current_lap);
            self->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
            if (bike_moby != 0) {
                VEC_QUAD(bike_moby->position) = VEC_QUAD(self->position);
                VEC_QUAD(bike_moby->rot) = VEC_QUAD(self->rot);
                anim_start_immediate(bike_moby, 0, 0);
                func_PAL_002A0F68(bike_moby);
                refresh_moby_spatial_bounds(bike_moby);
                bike_moby->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
                if (g_race_bike_child_moby != 0) {
                    g_race_bike_child_moby->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
                }
            }
            self->command = 5;
            self->update_dist = 0xFF;
            self->flags |= MOBY_HAS_SHADOW;
            return;
        }
        return;
    case 3:
        g_race_state_flags = 1;
        hoverbike_update_ride_pal(self, s);
        g_race_extra_ticks++;
        if (self->position[2] < s->bounce_z || racer_is_in_jump_window(s->course_path, s->course_point, self->position[2]) != 0) {
            float ahead, along;
            int node = FindNearestRoutePointIndex(self, s->route, 1);

            /* The path's points are 16-byte records from +0x10. */
            VEC_QUAD(self->position) = VEC_QUAD(&s->route->points[node]);
            along = IntToFloat(node) * s->route->points[0].w;
            if (g_race_bike_mode != 0) {
                ahead = along + 15.0f;
            } else {
                ahead = along + 5.0f;
            }
            s->route_distance = ahead;
            anim_sample_key_track(ahead, s->route->points[0].w, s->route, &s->route_key, &s->route_fraction, s->route_point);
            FindNearestRoutePoint(self, s, &s->course_path, &s->course_point, &s->race_distance, g_current_lap);
        }
        level_store_value_pair_pal(0, DrawRaceStandingsHud);
        fast_dec_word_timer(&s->bomb_delay);
        if (g_race_fade_active == 0) {
            if (s->bomb_delay > 0 || !(g_pad_state.pressed & PAD_TRIANGLE)) {
                return;
            }
            g_race_fade_active = 1;
            g_race_fade_step = 0.05f;
            g_race_fade_phase = 0;
        }
        if (g_race_fade_phase != 1) {
            return;
        }
        snd_ContinueAllSoundsInGroup(0x5D);
        snd_Pump();
        D_L04_001A8ED0_flags[5] = 0;
        racer_release_link_state(self, s);
        self->state = 4;
        script_queue_keyed_request(s->request_key, -1);
        return;
    case 4:
        g_race_state_flags = 1;
        g_camera_l04.shake[0].amplitude = 0;
        g_camera_l04.shake[0].frames = 0;
        g_camera_l04.shake[2].amplitude = 0;
        g_camera_l04.shake[2].frames = 0;
        g_camera_l04.shake[0].frames_max = 0;
        if (g_race_fade_active == 0) {
            g_race_fade_active = 1;
            g_race_fade_step = 0.05f;
            g_race_fade_phase = 0;
        }
        if ((unsigned int)(g_race_fade_phase - 1) >= 2) {
            return;
        }
        part_refresh_active_records(self);
        g_race_state_flags = 0;
        self->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
        level_store_value_pair_pal(0, 0);
        if (s->exit_area != -1) {
            if (s->place == -1 || (g_current_race_index == 0 && race_get_course_win_count(0) == 1)) {
                Moby *bike;

                path = s->scene_chunk_480;
                if (g_current_map_index == LEVEL_JOBA) {
                    path = s->scene_chunk_484;
                }
                VEC_QUAD(temp_position) = VEC_QUAD(g_cuboids_l04[s->exit_area].rotation);
                if (g_level_event_flag_l04 != 0) {
                    temp_position[2] = 0.92f;
                }
                if (s->place == 1 && g_current_race_index == 0) {
                    g_current_race_index = s->place;
                }
                if (g_race_bike_child_moby != 0) {
                    DeleteMoby(g_race_bike_child_moby);
                    g_race_bike_child_moby = 0;
                }
                bike = g_hero.moby;
                g_hero.hide_hero = 0;
                bike->collision = bike->pclass->collision;
                hero_reset_position_and_direction_pal(g_cuboids_l04[s->exit_area].position, temp_position, 0, 1);
                {
                    Moby *ride = g_hero.moby;

                    ride->scale = ride->pclass->scale;
                }
                VEC_QUAD(self->position) = VEC_QUAD(s->start_position);
                VEC_QUAD(self->rot) = VEC_QUAD(s->start_rotation);
                self->state = 1;
                self->scale = self->pclass->scale;
                level_load_chunk_pal(0, path);
                {
                    float q = FastSin(0.56217057f) / FastCos(0.56217057f);

                    g_fov_tangent_l04 = q;
                }
                UpdateViewContext();
                for (k = 0; k < 21; k++) {
                    int index = s->racers[k];

                    if (index != -1) {
                        EnemyHoverbikeVars *rider = g_moby_pool_start_l04[index].pvars;

                        rider->rider_turn.moby = 0;
                        rider->rider_turn.manip.attached = 0;
                        if (rider->rider != 0) {
                            DeleteMoby(rider->rider);
                            rider->rider = 0;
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
            race_reset_controller_pal(self, 1);
        } else {
            race_reset_controller_pal(self, 1);
            g_race_restart_request = 0;
        }
        return;
    }
}
