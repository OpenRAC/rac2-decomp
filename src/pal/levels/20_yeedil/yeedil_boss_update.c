#include "common.h"
#include "enums/message_mode.h"
#include "structs/cuboid.h"
#include "structs/vector.h"
#include "globals/request_queue.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "enums/game_mode.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/collision.h"
#include "game/render.h"
#include "game/save.h"
#include "game/ui.h"
#include "structs/camera.h"
/* yeedil_boss_update_pal, the PAL copy of yeedil_boss_update: the same C, where frame counts and rates
   are scaled for 50 Hz, the text ids 0x325E and 0x3210 become 0x1B2C and 0x1122, and callees take
   their PAL names. */
#include "structs/moby.h"
#include "pvars/yeedil_boss.h"
#include "structs/hero.h"
#include "structs/voice.h"

extern void SetDeathBits_pal(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern int coll_sweep_from_object(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern s32 math_is_value_within_step_pal(u8 *, f32);
extern void part_spawn_growing_puff_pal(char *, char *, int, int, int, float);
extern void hero_record_play_counters_pal(void);
extern void cutscene_start_scene(void);
extern void trooper_destroy_parts(char *arg0);
extern void electric_orb_set_position_mode_pal(char *arg0, char *arg1, int arg2);
extern void moby_set_motion_limits_pal(char *moby);
extern void yeedil_boss_start_jump_pal(char *actor);
extern void moby_set_motion_limits_range_pal(char *moby, float f);
extern void moby_chase_target_update_pal(char *moby, char *arg1, float f);
extern void enemy_choose_next_state_pal(char *moby);
extern void moby_run_type_update(char *moby);
extern int enemy_is_valid_target(char *moby, char *arg1);
extern Moby *yeedil_boss_spawn_lobbed_object_pal(char *arg0, int arg1, char *arg2);
extern void yeedil_boss_compute_shot_launch_pal(char *, char *, char *, float *);
extern char *yeedil_boss_launch_damage_shot_pal(char *arg0);
extern void enemy_compute_aim_turn_angle(char *moby, float *arg1);

extern void yeedil_boss_init_damage_pal(char *);
extern int yeedil_boss_update_grab_pal(char *);
extern int UpdateBouncingMoby_pal(char *);
extern char *yeedil_boss_spawn_minion_at_point_pal(char *);
extern void yeedil_boss_choose_attack(char *);
extern void yeedil_boss_frame_upkeep_pal(char *);
extern void yeedil_boss_compute_side_step(char *, char *);
extern u8 *group_activate_member_along_aim_pal(char *);
extern char *enemy_fire_projectile_along_aim_pal(char *);
extern char *yeedil_boss_fire_lobbed_projectile_pal(char *);
extern char *yeedil_boss_launch_group_shot_pal(char *);
extern void yeedil_boss_explode_death_pal(char *);
extern int group_count_active_members(int);
extern char *electric_orb_spawn_pal(char *, char *);
extern char *yeedil_enemy_spawn_shot(char *, char *, int, float, int, void *);
extern void gfx_start_screen_effect(void);
extern s32 g_current_game_mode_l20[] __attribute__((sda));
/* The same word, read through $gp in some places and absolutely in others. */
extern s32 g_hero_vehicle_mode_gp SDATA(D_L20_001A8F00);
extern s32 g_requested_game_mode_l20 __attribute__((sda));
extern f32 g_yeedil_boss_scale __attribute__((sda));
extern f32 g_yeedil_boss_motion_range __attribute__((sda));
extern f32 g_yeedil_boss_vec[] SDATA(D_L20_001B2040);
extern f32 g_yeedil_boss_anim_value __attribute__((sda));
extern f32 g_yeedil_boss_local_vec[] SDATA(D_L20_001B2060);
extern s32 g_yeedil_boss_state_value __attribute__((sda));
extern s32 g_yeedil_boss_frame_limit __attribute__((sda));
extern f32 g_yeedil_boss_hero_distance __attribute__((sda));
extern f32 g_level_interp_counter __attribute__((sda));
extern f32 g_local_to_world_vec[] SDATA(D_L20_001B20B0);
extern s32 g_yeedil_boss_flag __attribute__((sda));
extern s32 g_yeedil_boss_debug_flag __attribute__((sda));
extern f32 g_yeedil_boss_vectors[] SDATA(D_L20_001B2100);
extern s32 g_extras_menu_page_l20[] MACRO_ADDR;
extern s32 g_black_fade_l20[] MACRO_ADDR;
extern s32 g_level_frame_count_l20[] __attribute__((sda));
extern s32 g_mode_change_flag_l20[] MACRO_ADDR;
extern f32 g_death_height_l20[] MACRO_ADDR;
extern char * g_moby_list_head_l20[] __attribute__((sda));
extern Cuboid *g_cuboids_l20[] __attribute__((sda));
extern CameraSystem g_camera_l20;
extern s16 g_menu_counter_l20[];
extern RequestQueue g_request_queue_l20;
extern LevelChunks g_level_chunks_l20;
extern s32 g_yeedil_boss_words[];
extern Vec4 g_zero_vector_l20 __attribute__((sda));
/* Lane 3 of the g_yeedil_boss_vectors vector, read absolutely. */
extern f32 g_yeedil_boss_vector_tail[] MACRO_ADDR;

/* Runs the main Yeedil enemy each frame (moby class 4576). It walks, throws things and shoots at the hero, calls in helpers, and plays the scripted end of the fight. (PAL) */
void yeedil_boss_update_pal(Moby *self) {
    float vecs[16] __attribute__((aligned(16)));
    YeedilBossVars *vars;
    int level_mode = g_level_chunks_l20.current;
    int sound_index, anim_done, game_mode, anim_done_b, sound_index_end;
    int mode_now;
    Moby *hero_moby;
    char *hero_pos, *side_offset, *hero_pos_near, *side_offset_copy, *sound_slot, *sound_slot_check, *sound_slot_end;
    Moby *iter;
    Moby *target_moby;

    if (level_mode == 2) {
        vars = self->pvars;
        yeedil_boss_init_damage_pal(self);
        if (self->behavior == 6) {
            if (self->state == YEEDIL_BOSS_WANDERS || self->state == YEEDIL_BOSS_GESTURES) {
                if (IsPointInCuboid(g_hero.motion.pos, vars->path_index) != 0) {
                    qcopy(vecs, g_yeedil_boss_vectors);
                    qzero_nc(&vecs[4]);
                    vecs[6] = g_yeedil_boss_vector_tail[0];
                    level_capture_checkpoint_state(vecs, &vecs[4]);
                    g_level_interp_counter = g_level_interp_counter + 1.0f;
                    moby_set_state(self, YEEDIL_BOSS_STANDS, 0);
                    mode_now = g_current_game_mode_l20[0];
                } else {
                    mode_now = g_hero_vehicle_mode_gp;
                }
                /* ctr is 2 here; retail compares against its saved copy. */
                if (mode_now == level_mode) {
                    ((s32)self->collision) = 0;
                    self->flags = (self->flags | 0x41) & 0xEFFF;
                } else {
                    self->flags = (self->flags & 0xFFBE) | 0x1000;
                    ((s32)self->collision) = self->pclass->collision;
                }
            }
            if (g_level_chunks_l20.current == 2) {
                g_death_height_l20[0] = self->position[2] - 2.0f;
            }
        }
        switch (self->state) {
        case YEEDIL_BOSS_STANDS:
            if (flag_set_first_pending(self) != 0 && self->next_seq != 0x13) {
                anim_start_blended_pal(self, 0x13, 0, 0x11);
            }
            hero_moby = g_hero.moby;
            moby_start_effect_from_entry(self, fast_arc_tan(hero_moby->position[0] - self->position[0], hero_moby->position[1] - self->position[1]));
            if (self->anim_flags & 2) {
                enemy_choose_next_state_pal(self);
            }
            break;
        case YEEDIL_BOSS_HOLDS_ORB:
            if (flag_set_first_pending(self) != 0) {
                if (self->next_seq != 6) {
                    anim_start_blended_pal(self, 6, 0, 0x11);
                }
                moby_set_motion_limits_pal(self);
                self->ray_collision = 1;
            }
            sound_slot = (char *)&g_sound_state + vars->sound * 0x70;
            if ((*(s32 *)((char *)sound_slot + 0x88)) != (s32)self || (*(u8 *)((char *)sound_slot + 0x74)) == 0) {
                vars->sound = PlayMobySound(1, 4, self);
            }
            if ((vars->linked_moby) != 0) {
                matrix_mul_vec3(vecs, g_local_to_world_vec, self->rot_rows);
                FastVecAdd(vecs, vecs, self->position);
                electric_orb_set_position_mode_pal(((char *)vars->linked_moby), (char *)vecs, 1);
            }
            if (yeedil_boss_update_grab_pal(self) != 0) {
                moby_set_state(self, YEEDIL_BOSS_JUMPS, -1);
                sound_index = vars->sound;
                if (sound_index != -1 && (sound_slot_check = (char *)&g_sound_state + sound_index * 0x70, (*(s32 *)((char *)sound_slot_check + 0x88)) == (s32)self)) {
                    if ((*(u8 *)((char *)sound_slot_check + 0x74)) != 0) {
                        snd_stop_voice(sound_index);
                    }
                }
                vars->sound = -1;
            }
            break;
        case YEEDIL_BOSS_JUMPS:
            if (flag_set_first_pending(self) != 0) {
                yeedil_boss_start_jump_pal(self);
                if (self->next_seq != 6) {
                    anim_start_blended_pal(self, 6, 0, 0x11);
                }
                self->ray_collision = 1;
                if ((vars->linked_moby) == 0) {
                    if (vars->choice != 0) {
                        ((char *)vars->linked_moby) = electric_orb_spawn_pal(self, self->position);
                    }
                }
            }
            if ((vars->linked_moby) != 0) {
                matrix_mul_vec3(vecs, g_local_to_world_vec, self->rot_rows);
                FastVecAdd(vecs, vecs, self->position);
                electric_orb_set_position_mode_pal(((char *)vars->linked_moby), (char *)vecs, 0);
            }
            StepAngleTowardTarget(&vars->grab_turn, 0, 0.0f, PAL_SPEED(PER_SEC(DEG(360))));
            if (UpdateBouncingMoby_pal(self) != 0) {
                if (g_hero.state.current != HERO_STATE_SURFACE_HURT && (fast_dec_word_timer(&vars->choice) == 1 || g_yeedil_boss_debug_flag != 0)) {
                    if (vars->timer_1810 > 0) {
                        vars->timer_1810 = -1;
                        yeedil_boss_spawn_minion_at_point_pal(self);
                    }
                    enemy_choose_next_state_pal(self);
                    self->ray_collision = 2;
                } else {
                    moby_set_state(self, YEEDIL_BOSS_HOLDS_ORB, 1);
                }
            }
            break;
        case YEEDIL_BOSS_CHASES:
            if (flag_set_first_pending(self) != 0) {
                moby_set_motion_limits_range_pal(self, g_yeedil_boss_motion_range);
                if (self->next_seq != 2) {
                    anim_start_blended_pal(self, 2, 0, 0x11);
                }
            }
            { Moby *p = vars->prey;
            moby_chase_target_update_pal(self, (char *)p->position, fast_arc_tan((p->position[0]) - self->position[0], (p->position[1]) - self->position[1])); }
            if (enemy_is_valid_target(self, vars->prey) == 0) {
                moby_set_state(self, YEEDIL_BOSS_STANDS, -1);
            } else {
                if (vars->move.target_distance <= g_yeedil_boss_motion_range || self->state_time >= 0xFB) {
                    moby_set_state(self, YEEDIL_BOSS_LOBS_OBJECT, -1);
                }
            }
            break;
        case YEEDIL_BOSS_LOBS_OBJECT:
            if (flag_set_first_pending(self) != 0 && self->next_seq != 0xB) {
                anim_start_blended_pal(self, 0xB, 0, 0xC);
            }
            if (moby_get_anim_value(self) < 31.0f) {
                { Moby *p = vars->prey;
                moby_start_effect_from_entry(self, fast_arc_tan((p->position[0]) - self->position[0], (p->position[1]) - self->position[1])); }
                if (enemy_is_valid_target(self, vars->prey) == 0) {
                    moby_set_state(self, YEEDIL_BOSS_STANDS, -1);
                }
            } else if (math_is_value_within_step_pal((u8 *)self, 32.0f) != 0) {
                target_moby = vars->prey;
                FastVecScale(vecs, g_yeedil_boss_vec, g_yeedil_boss_scale);
                matrix_mul_vec3(vecs, vecs, self->rot_rows);
                FastVecAdd(vecs, vecs, self->position);
                vars->prey = yeedil_boss_spawn_lobbed_object_pal(target_moby, target_moby->oclass, (char *)vecs);
                vars->target_class = target_moby->oclass;
                moby_run_type_update(target_moby);
                self->anim_speed = g_yeedil_boss_anim_value;
            } else if (math_is_value_within_step_pal((u8 *)self, 50.0f) != 0) {
                self->anim_speed = 1.0f;
            }
            if (moby_get_anim_value(self) >= 60.0f) {
                yeedil_boss_choose_attack(self);
                moby_set_state(self, YEEDIL_BOSS_MOVES, 3);
            }
            break;
        case YEEDIL_BOSS_MOVES:
            if (flag_set_first_pending(self) != 0) {
                if (self->next_seq != 2) {
                    anim_start_blended_pal(self, 2, 0, 0x11);
                }
                moby_set_motion_limits_range_pal(self, vars->attack_angle * 0.5f);
            }
            hero_pos = (char *)g_hero.motion.pos;
            moby_chase_target_update_pal(self, hero_pos, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
            if (vars->move.target_distance < vars->attack_angle && FastDiffRots(self->rot[2], fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1])) < PAL_TO_USA_SPEED(PER_SEC(DEG(360)))) {
                moby_set_state(self, vars->next_state, -1);
            }
            break;
        case YEEDIL_BOSS_FIRES_SHOTS: {
            int puff;
            if (flag_set_first_pending(self) != 0) {
                if (self->next_seq != 0x11) {
                    anim_start_blended_pal(self, 0x11, 0, 0x11);
                }
                vars->state_delay = 0;
            }
            moby_start_effect_from_entry(self, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
            vars->last_frame = g_level_frame_count_l20[0];
            matrix_mul_vec3(vecs, g_yeedil_boss_local_vec, self->rot_rows);
            FastVecAdd(vecs, vecs, self->position);
            for (puff = 1; puff >= 0; puff -= 1) {
                qcopy(&vecs[4], vecs);
                vec_add_random_offset(&vecs[4], 1.5f);
                vecs[2] -= 0.5f;
                part_spawn_growing_puff_pal((char *)&vecs[4], (signed char *)&g_zero_vector_l20, 0x60309030, 0x107090, 0x25, math_random_float_range(2.0f, 3.0f) * 210000.0f);
            }
            if (self->seq == self->next_seq && fast_dec_word_timer(&vars->state_delay) != 0) {
                vars->state_delay = PAL_FRAMES(g_yeedil_boss_state_value);
                yeedil_boss_compute_shot_launch_pal(self, (char *)&vecs[4], (char *)&vecs[8], &vecs[12]);
                vecs[6] += 1.5f;
                yeedil_enemy_spawn_shot(self, (char *)&vecs[4], 0x64, (f32)vars->info.attack_damage[0], math_random_int_below(2), &vars->last_frame);
            }
            if ((s32)self->state_time > PAL_FRAMES(g_yeedil_boss_frame_limit)) {
                moby_set_state(self, YEEDIL_BOSS_STANDS, -1);
            }
            break;
        }
        case YEEDIL_BOSS_FIRES_DAMAGE_SHOTS:
            if (flag_set_first_pending(self) != 0) {
                if (self->next_seq != 0x11) {
                    anim_start_blended_pal(self, 0x11, 0, 0x11);
                }
                vars->blink_delay = math_random_int_range(0xA, 0xF);
            }
            enemy_compute_aim_turn_angle(self, g_hero.motion.pos);
            if (self->seq == self->next_seq && (self->state_time % 50) == 0x19) {
                yeedil_boss_launch_damage_shot_pal(self);
                fast_dec_word_timer(&vars->blink_delay);
            }
            if (vars->blink_delay == 0) {
                moby_set_state(self, YEEDIL_BOSS_STANDS, -1);
            }
            break;
        case YEEDIL_BOSS_FIRES_AT_PLAYER:
            if (flag_set_first_pending(self) != 0) {
                if (self->next_seq != 0x11) {
                    anim_start_blended_pal(self, 0x11, 0, 0x11);
                }
                vars->blink_delay = math_random_int_range(0x1E, 0x32);
            }
            if (self->seq == self->next_seq && (g_level_frame_count_l20[0] & 7) == (((s32)self >> 8) & 7)) {
                enemy_fire_projectile_along_aim_pal(self);
                fast_dec_word_timer(&vars->blink_delay);
            }
            if (vars->blink_delay == 0) {
                moby_set_state(self, YEEDIL_BOSS_STANDS, -1);
            }
            break;
        case YEEDIL_BOSS_LOBS_SHOTS:
            if (flag_set_first_pending(self) != 0) {
                if (self->next_seq != 0x11) {
                    anim_start_blended_pal(self, 0x11, 0, 0x11);
                }
                vars->blink_delay = math_random_int_range(0xA, 0x14);
            }
            if (self->seq == self->next_seq && (g_level_frame_count_l20[0] & 0x1F) == (((s32)self >> 8) & 0x1F)) {
                yeedil_boss_fire_lobbed_projectile_pal(self);
                fast_dec_word_timer(&vars->blink_delay);
            }
            if (vars->blink_delay == 0) {
                moby_set_state(self, YEEDIL_BOSS_STANDS, -1);
            }
            break;
        case YEEDIL_BOSS_FIRES_GROUP_SHOT:
            if (flag_set_first_pending(self) != 0) {
                if (self->next_seq != 0x11) {
                    anim_start_blended_pal(self, 0x11, 0, 0x11);
                }
                vars->blink_delay = math_random_int_range(4, 5);
            }
            if (self->seq == self->next_seq && (g_level_frame_count_l20[0] & 0x1F) == (((s32)self >> 8) & 0x1F)) {
                if (yeedil_boss_launch_group_shot_pal(self) != 0) {
                    fast_dec_word_timer(&vars->blink_delay);
                } else {
                    vars->blink_delay = 0;
                }
            }
            if (vars->blink_delay == 0) {
                moby_set_state(self, YEEDIL_BOSS_STANDS, -1);
            }
            break;
        case YEEDIL_BOSS_SENDS_MINIONS:
            if (flag_set_first_pending(self) != 0 && self->next_seq != 0x11) {
                anim_start_blended_pal(self, 0x11, 0, 0x11);
            }
            if ((g_level_frame_count_l20[0] & 7) == (((s32)self >> 8) & 7)) {
                if (g_yeedil_boss_flag != 0) {
                    moby_set_state(self, YEEDIL_BOSS_STEPS_ASIDE, -1);
                } else if (group_activate_member_along_aim_pal(self) == 0 || group_count_active_members(vars->group_21C) >= 0x15) {
                    moby_set_state(self, YEEDIL_BOSS_STEPS_ASIDE, -1);
                }
            }
            break;
        case YEEDIL_BOSS_STEPS_ASIDE:
            anim_done = flag_set_first_pending(self);
            side_offset = ((char *)&vars->aim_offset_x);
            if (anim_done != 0) {
                if (self->next_seq != 2) {
                    anim_start_blended_pal(self, 2, 0, 0x11);
                }
                yeedil_boss_compute_side_step(self, side_offset);
                moby_set_motion_limits_range_pal(self, 1.0f);
            }
            moby_chase_target_update_pal(self, side_offset, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
            if (vars->move.target_distance < 1.0f && FastDiffRots(self->rot[2], fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1])) < PAL_TO_USA_SPEED(PER_SEC(DEG(360)))) {
                moby_set_state(self, YEEDIL_BOSS_WATCHES_MINIONS, -1);
            } else if (group_count_active_members(vars->group_21C) < 3) {
                moby_set_state(self, YEEDIL_BOSS_STANDS, -1);
            }
            break;
        case YEEDIL_BOSS_WATCHES_MINIONS:
            if (flag_set_first_pending(self) != 0 && self->next_seq != 1) {
                anim_start_blended_pal(self, 1, 0, 0x11);
            }
            enemy_compute_aim_turn_angle(self, g_hero.motion.pos);
            if (vec_distance_xy(self->position, g_hero.motion.pos) < g_yeedil_boss_hero_distance) {
                moby_set_state(self, YEEDIL_BOSS_STEPS_ASIDE, -1);
            }
            if (group_count_active_members(vars->group_21C) < 3) {
                moby_set_state(self, YEEDIL_BOSS_STANDS, -1);
            }
            break;
        case YEEDIL_BOSS_FALLS:
            if (flag_set_first_pending(self) != 0 && self->next_seq != 0x15) {
                anim_start_blended_pal(self, 0x15, 0, 0x8);
            }
            { float cuboid = coll_probe_ground_height_below(self->position, 0, 0.5f); ApproachValue(&self->position[2], cuboid, PAL_SPEED(PER_SEC(10))); }
            if (self->anim_flags & 2) {
                if (self->command != 0) {
                    moby_set_state(self, YEEDIL_BOSS_STANDS, 0);
                } else {
                    moby_set_state(self, YEEDIL_BOSS_ATTACKS_CLOSE, -1);
                }
                self->command = 0;
            }
            break;
        case YEEDIL_BOSS_ATTACKS_CLOSE: {
            f32 dist;
            if (flag_set_first_pending(self) != 0) {
                if (self->next_seq != 7) {
                    anim_start_blended_pal(self, 7, 0, 0x11);
                }
                moby_set_motion_limits_range_pal(self, 1.0f);
                vars->hit_count = 0;
            }
            if (self->anim_flags & 2) {
                switch (self->seq) {
                case 7:
                    if (self->next_seq != 8) {
                        anim_start_blended_pal(self, 8, 0, 1);
                    }
                    break;
                case 8:
                    if (self->next_seq != 9) {
                        anim_start_blended_pal(self, 9, 0, 1);
                    }
                    break;
                case 9:
                    vars->hit_count = vars->hit_count + 1;
                    break;
                }
            }
            if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
                g_hero.move_lock_timer = 0xC;
            }
            dist = moby_get_anim_value(self);
            if (self->seq == self->next_seq) {
                if ((self->seq == 8 && dist < 9.0f) || (self->seq == 9 && dist > 12.0f && dist < 30.0f)) {
                    hero_pos_near = (char *)g_hero.motion.pos;
                    moby_chase_target_update_pal(self, hero_pos_near, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
                    if (self->seq == self->next_seq) {
                        if ((self->seq == 8 && dist < 9.0f && dist > 7.0f) || (self->next_seq == 9 && dist > 25.0f && dist < 30.0f)) {
                            qcopy(vecs, self->position);
                            vecs[2] += 1.0f;
                            coll_sweep_from_object(self, vecs, 0x10008, 0, 1, 0, 5.5f, (f32)vars->info.damage, 2.0f);
                        }
                    }
                }
            }
            if (self->seq == 8 && math_is_value_within_step_pal((u8 *)self, 6.0f) != 0) {
                g_camera_l20.shake[0].frames_max = 0;
                g_camera_l20.shake[2].frames = 0x25;
                g_camera_l20.shake[2].amplitude = 0.05f;
            }
            if (self->seq == 9 && math_is_value_within_step_pal((u8 *)self, 30.0f) != 0) {
                if (vars->hit_count >= 2 || g_hero.state.current == HERO_STATE_SURFACE_HURT) {
                    yeedil_boss_explode_death_pal(self);
                    moby_set_state(self, YEEDIL_BOSS_JUMPS, -1);
                }
                g_camera_l20.shake[2].amplitude = (f32)((vars->hit_count) + 1) * 0.05f;
                g_camera_l20.shake[0].frames_max = 0;
                g_camera_l20.shake[2].frames = 0x25;
            }
            break;
        }
        case YEEDIL_BOSS_DIES:
            if (flag_set_first_pending(self) != 0) {
                if (self->next_seq != 0x15) {
                    anim_start_blended_pal(self, 0x15, 0, 0x8);
                }
                iter = g_moby_list_head_l20[0];
                game_mode = g_hero_vehicle_mode_gp;
                if (iter != 0) {
                    /* Retail keeps these four in saved registers; with literals cc1 folds the two state
                       tests into one range check. */
                    int class_removed = MOBY_CLASS_MEGACORP_HOVER_TANK, state_dead = 0xFE, state_dying = 0xFD;
                    int class_reset = MOBY_CLASS_MEGACORP_TROOPER_LEGS;
                    int id;
                    do {
                        id = iter->oclass;
                        if (id == class_removed && iter != 0) {
                            u8 moby_state = iter->state;
                            if (moby_state != state_dead && moby_state != state_dying) {
                                DeleteMoby(iter);
                            }
                            id = iter->oclass;
                        }
                        if (id == class_reset && iter != 0) {
                            u8 moby_state = iter->state;
                            if (moby_state != state_dead && moby_state != state_dying && iter->group == vars->group_21C) {
                                SetDeathBits_pal(iter, 0, 3);
                                trooper_destroy_parts(iter);
                            }
                        }
                        iter = iter->next;
                    } while (iter != 0);
                    game_mode = g_current_game_mode_l20[0];
                }
            } else {
                game_mode = g_current_game_mode_l20[0];
            }
            if (game_mode == 2) {
                ((s32)self->collision) = 0;
                self->flags = (self->flags | 0x41) & 0xEFFF;
            }
            if (self->anim_flags & 2) {
                self->anim_speed = 0;
            }
            break;
        case YEEDIL_BOSS_STARTS_ENDING:
            if (flag_set_first_pending(self) != 0) {
                g_extras_menu_page_l20[0] = 0;
                game_mode_begin(GAME_MODE_CREDITS, GAME_MODE_COMES_BACK, 0, 0, 0);
            }
            if (g_current_game_mode_l20[0] == 0 && g_requested_game_mode_l20 <= 0 && req_push_queue(&g_request_queue_l20, 0x1E) != 0) {
                req_launch_queued(&g_request_queue_l20);
                moby_set_state(self, YEEDIL_BOSS_PLAYS_ENDING, -1);
            }
            break;
        case YEEDIL_BOSS_PLAYS_ENDING:
            if (g_current_game_mode_l20[0] == 0) {
                if (g_requested_game_mode_l20 <= 0) {
                    g_mode_change_flag_l20[0] = 1;
                    game_mode_begin(GAME_MODE_CREDITS, GAME_MODE_COMES_BACK, 0, 0, 0);
                    moby_set_state(self, YEEDIL_BOSS_ENDS_ENDING, -1);
                }
                if (g_current_game_mode_l20[0] == 0) {
                    gfx_add_draw_callback_third(gfx_start_screen_effect, self);
                }
            }
            break;
        case YEEDIL_BOSS_ENDS_ENDING:
            if (g_current_game_mode_l20[0] == 0 && g_requested_game_mode_l20 <= 0 && req_push_queue(&g_request_queue_l20, 0x1F) != 0) {
                req_launch_queued(&g_request_queue_l20);
                moby_set_state(self, YEEDIL_BOSS_OPENS_MENU, -1);
            }
            break;
        case YEEDIL_BOSS_OPENS_MENU:
            if (g_current_game_mode_l20[0] == 0 && g_requested_game_mode_l20 <= 0) {
                int first_text, second_text;
                moby_set_state(self, YEEDIL_BOSS_WAITS_FOR_MENU, -1);
                first_text = GetLocalizedString(0x1B2C);
                second_text = GetLocalizedString(0x1122);
                settings_store_four(first_text, second_text, GetLocalizedString(0xA1F), 1);
                menu_set_size_limits(0x40, 0x20);
                game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_QUESTION, 0, 0);
            }
            break;
        case YEEDIL_BOSS_WAITS_FOR_MENU:
            g_black_fade_l20[0] = 0;
            if (g_menu_counter_l20[0] == 1) {
                cutscene_start_scene();
                moby_set_state(self, 0x17, -1);
            } else {
                Cuboid *t;
                level_clear_first_table_entry();
                t = &g_cuboids_l20[0][vars->cuboid];
                level_capture_checkpoint_state(t->position, t->rotation);
                g_yeedil_boss_words[0] = 0;
                hero_record_play_counters_pal();
            }
            break;
        case YEEDIL_BOSS_WANDERS:
            anim_done_b = flag_set_first_pending(self);
            side_offset_copy = ((char *)&vars->aim_offset_x);
            if (anim_done_b != 0) {
                f32 radius = math_random_float_range(5.0f, 15.0f);
                f32 angle = math_random_angle();
                Cuboid *target;
                f32 y;
                vars->aim_offset_x = FastCos(angle) * radius;
                y = FastSin(angle) * radius;
                target = &g_cuboids_l20[0][vars->path_index];
                vars->unk_17D8 = 0;
                vars->offset_y = y;
                FastVecAdd(side_offset_copy, side_offset_copy, target->position);
                if (self->next_seq != 2) {
                    anim_start_blended_pal(self, 2, 0, 0x11);
                }
                moby_set_motion_limits_range_pal(self, 1.5f);
            }
            moby_chase_target_update_pal(self, side_offset_copy, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
            if (vars->move.target_distance <= 1.5f && FastDiffRots(self->rot[2], fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1])) < PAL_TO_USA_SPEED(PER_SEC(DEG(360)))) {
                moby_set_state(self, YEEDIL_BOSS_GESTURES, -1);
            }
            break;
        case YEEDIL_BOSS_GESTURES: {
            int anim;
            if (flag_set_first_pending(self) != 0) {
                anim = (math_random_int_below(3) != 0) ? 0x13 : 0x14;
                if (self->next_seq != anim) {
                    anim_start_blended_pal(self, anim, 0, 0x11);
                }
            }
            if (self->anim_flags & 2) {
                moby_set_state(self, YEEDIL_BOSS_WANDERS, -1);
            }
            break;
        }
        }
        yeedil_boss_frame_upkeep_pal(self);
        if (self->state != YEEDIL_BOSS_HOLDS_ORB) {
            sound_index_end = vars->sound;
            if (sound_index_end != -1) {
                sound_slot_end = (char *)&g_sound_state + sound_index_end * 0x70;
                if ((*(s32 *)((char *)sound_slot_end + 0x88)) == (s32)self && (*(u8 *)((char *)sound_slot_end + 0x74)) != 0) {
                    snd_stop_voice(sound_index_end);
                }
            }
            vars->sound = -1;
        }
    }
}
