#include "names.h"
/* func_PAL_L20_00445F90, the PAL copy of func_L20_00440598: the same C, where frame counts and rates
   are scaled for 50 Hz, the text ids 0x325E and 0x3210 become 0x1B2C and 0x1122, and callees take
   their PAL names. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/yeedil_boss.h"
#include "structs/hero.h"
extern int fast_dec_word_timer(void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float vec_distance_xy(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern float FastCos(float);
extern float FastSin(float);
extern float fast_arc_tan(float, float);
extern f32 FastDiffRots(f32, f32);
extern void menu_set_size_limits(int, int);
extern void settings_store_four(int, int, int, int);
extern s32 req_push_queue(u8 *, s32);
extern s32 req_launch_queued(u8 *);
extern char *GetLocalizedString(int);
extern void DeleteMoby(void *);
extern float moby_get_anim_value(char *);
extern void SetDeathBits_pal(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_set_state(char *, int, int);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern float math_random_float_range(float, float);
extern float math_random_angle(void);
extern float coll_probe_ground_height_below(void *, int, float);
extern int coll_sweep_from_object(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern float ApproachValue(float *, float, float);
extern void StepAngleTowardTarget(float *, int, f32, f32);
extern void vec_add_random_offset(float *, float);
extern int IsPointInCuboid(void *, int);
extern s32 math_is_value_within_step_pal(u8 *, f32);
extern int flag_set_first_pending(u8 *);
extern int request_begin_slot(int, int, int, int, int);
extern void part_spawn_growing_puff_pal(char *, char *, int, int, int, float);
extern void level_capture_checkpoint_state(void *, void *);
extern void snd_stop_voice(s32);
extern int PlayMobySound(int, int, char *);
extern void hero_record_play_counters_pal(void);
extern void gfx_add_draw_callback_third(void *, void *);
extern void level_clear_first_table_entry(void);
extern int moby_start_effect_from_entry(void *, float);
extern void cutscene_start_scene(void);
extern void trooper_destroy_parts(char *arg0);
extern void electric_orb_set_position_mode_pal(char *arg0, char *arg1, int arg2);
extern void moby_set_motion_limits_pal(char *arg0);
extern void yeedil_boss_start_jump_pal(char *actor);
extern void moby_set_motion_limits_range_pal(char *arg0, float f);
extern void moby_chase_target_update_pal(char *arg0, char *arg1, float f);
extern void enemy_choose_next_state_pal(char *arg0);
extern void moby_run_type_update(char *arg0);
extern int enemy_is_valid_target(char *arg0, char *arg1);
extern char * yeedil_boss_spawn_lobbed_object_pal(char *arg0, int arg1, char *arg2);
extern void yeedil_boss_compute_shot_launch_pal(char *, char *, char *, float *);
extern char *yeedil_boss_launch_damage_shot_pal(char *arg0);
extern void enemy_compute_aim_turn_angle(char *arg0, float *arg1);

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
extern char *yeedil_enemy_spawn_shot(char *, char *, int, float, int, int);
extern void gfx_start_screen_effect(void);
extern s32 g_hero_vehicle_mode[] __attribute__((sda));
/* The same word, read through $gp in some places and absolutely in others. */
extern s32 D_L20_001A8F00_gp SDATA(D_L20_001A8F00);
extern s32 g_boss_timer __attribute__((sda));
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
extern u8 g_sound_state[];
extern s32 g_yeedil_boss_state_words[] MACRO_ADDR;
extern s32 g_hero_timer_trigger_a[] MACRO_ADDR;
extern s32 g_frame_l20_counter[] __attribute__((sda));
extern s32 g_yeedil_boss_flags[] MACRO_ADDR;
extern f32 g_level_shared_float[] MACRO_ADDR;
extern char * g_yeedil_moby_list_heads[] __attribute__((sda));
extern char * g_linked_moby_table[] __attribute__((sda));
typedef union { u8 b[0x200]; s32 i[0x80]; f32 f[0x80]; } Blk200;
extern u8 g_hero_l20_extra_state[];
extern s16 g_yeedil_boss_flag_shorts[];
extern u8 g_request_l20_queue[];
extern s32 g_level_mode[];
extern s32 g_yeedil_boss_words[];
extern s8 g_effect_color_table[] __attribute__((sda));
/* Lane 3 of the D_L20_001B2100 vector, read absolutely. */
extern f32 g_yeedil_boss_vector_tail[] MACRO_ADDR;

/* Runs the main Yeedil enemy each frame (moby class 4576). It walks, throws things and shoots at the hero, calls in helpers, and plays the scripted end of the fight. (PAL) */
void yeedil_boss_update_pal(Moby *self) {
    float scratch[16] __attribute__((aligned(16)));
    YeedilBossVars *vars;
    int level_mode = g_level_mode[0];
    int sound_id, state_entered_a, hero_mode, state_entered_b, sound_id_b;
    int saved_mode;
    Moby *hero_moby;
    char *target_moby, *hero_pos, *step_target, *hero_pos_b, *list_moby, *move_target, *sound_slot, *sound_slot_b, *sound_slot_c;

    if (level_mode == 2) {
        vars = (self->pvars);
        yeedil_boss_init_damage_pal(self);
        if ((self->behavior) == 6) {
            if ((self->state) == 0x18 || (self->state) == 0x19) {
                if (IsPointInCuboid(&g_hero.motion, (vars->path_index)) != 0) {
                    qcopy(scratch, g_yeedil_boss_vectors);
                    qzero_nc(&scratch[4]);
                    scratch[6] = g_yeedil_boss_vector_tail[0];
                    level_capture_checkpoint_state(scratch, &scratch[4]);
                    g_level_interp_counter = g_level_interp_counter + 1.0f;
                    moby_set_state(self, 1, 0);
                    saved_mode = g_hero_vehicle_mode[0];
                } else {
                    saved_mode = D_L20_001A8F00_gp;
                }
                /* level_mode is 2 here; retail compares against its saved copy. */
                if (saved_mode == level_mode) {
                    ((s32)self->collision) = 0;
                    (self->flags) = ((self->flags) | 0x41) & 0xEFFF;
                } else {
                    (self->flags) = ((self->flags) & 0xFFBE) | 0x1000;
                    ((s32)self->collision) = (self->pclass->collision);
                }
            }
            if (g_level_mode[0] == 2) {
                g_level_shared_float[0] = (self->position[2]) - 2.0f;
            }
        }
        switch ((self->state)) {
        case 1:
            if (flag_set_first_pending(self) != 0 && (self->next_seq) != 0x13) {
                anim_start_blended_pal(self, 0x13, 0, 0x11);
            }
            hero_moby = g_hero.moby;
            moby_start_effect_from_entry(self, fast_arc_tan((hero_moby->position[0]) - (self->position[0]), (hero_moby->position[1]) - (self->position[1])));
            if ((self->anim_flags) & 2) {
                enemy_choose_next_state_pal(self);
            }
            break;
        case 2:
            if (flag_set_first_pending(self) != 0) {
                if ((self->next_seq) != 6) {
                    anim_start_blended_pal(self, 6, 0, 0x11);
                }
                moby_set_motion_limits_pal(self);
                (self->ray_collision) = 1;
            }
            sound_slot = (char *)g_sound_state + (vars->sound) * 0x70;
            if ((*(s32 *)((char *)(sound_slot) + 0x88)) != (s32)self || (*(u8 *)((char *)(sound_slot) + 0x74)) == 0) {
                (vars->sound) = PlayMobySound(1, 4, self);
            }
            if (((char *)vars->linked_moby) != 0) {
                matrix_mul_vec3(scratch, g_local_to_world_vec, self->rot_rows);
                FastVecAdd(scratch, scratch, self->position);
                electric_orb_set_position_mode_pal(((char *)vars->linked_moby), (char *)scratch, 1);
            }
            if (yeedil_boss_update_grab_pal(self) != 0) {
                moby_set_state(self, 3, -1);
                sound_id = (vars->sound);
                if (sound_id != -1 && (sound_slot_b = (char *)g_sound_state + sound_id * 0x70, (*(s32 *)((char *)(sound_slot_b) + 0x88)) == (s32)self)) {
                    if ((*(u8 *)((char *)(sound_slot_b) + 0x74)) != 0) {
                        snd_stop_voice(sound_id);
                    }
                }
                (vars->sound) = -1;
            }
            break;
        case 3:
            if (flag_set_first_pending(self) != 0) {
                yeedil_boss_start_jump_pal(self);
                if ((self->next_seq) != 6) {
                    anim_start_blended_pal(self, 6, 0, 0x11);
                }
                (self->ray_collision) = 1;
                if (((char *)vars->linked_moby) == 0) {
                    if ((vars->choice) != 0) {
                        ((char *)vars->linked_moby) = electric_orb_spawn_pal(self, self->position);
                    }
                }
            }
            if (((char *)vars->linked_moby) != 0) {
                matrix_mul_vec3(scratch, g_local_to_world_vec, self->rot_rows);
                FastVecAdd(scratch, scratch, self->position);
                electric_orb_set_position_mode_pal(((char *)vars->linked_moby), (char *)scratch, 0);
            }
            StepAngleTowardTarget((float *)&vars->grab_turn, 0, 0.0f, 0.12566373f);
            if (UpdateBouncingMoby_pal(self) != 0) {
                if (g_hero.state.current != HERO_STATE_SURFACE_HURT && (fast_dec_word_timer(&vars->choice) == 1 || g_yeedil_boss_debug_flag != 0)) {
                    if ((vars->timer_1810) > 0) {
                        (vars->timer_1810) = -1;
                        yeedil_boss_spawn_minion_at_point_pal(self);
                    }
                    enemy_choose_next_state_pal(self);
                    (self->ray_collision) = 2;
                } else {
                    moby_set_state(self, 2, 1);
                }
            }
            break;
        case 4:
            if (flag_set_first_pending(self) != 0) {
                moby_set_motion_limits_range_pal(self, g_yeedil_boss_motion_range);
                if ((self->next_seq) != 2) {
                    anim_start_blended_pal(self, 2, 0, 0x11);
                }
            }
            { char *p = (vars->prey);
            moby_chase_target_update_pal(self, p + 0x10, fast_arc_tan((*(f32 *)((char *)(p) + 0x10)) - (self->position[0]), (*(f32 *)((char *)(p) + 0x14)) - (self->position[1]))); }
            if (enemy_is_valid_target(self, (vars->prey)) == 0) {
                moby_set_state(self, 1, -1);
            } else {
                if ((vars->move.target_distance) <= g_yeedil_boss_motion_range || (self->state_time) >= 0xFBU) {
                    moby_set_state(self, 5, -1);
                }
            }
            break;
        case 5:
            if (flag_set_first_pending(self) != 0 && (self->next_seq) != 0xB) {
                anim_start_blended_pal(self, 0xB, 0, 0xC);
            }
            if (moby_get_anim_value(self) < 31.0f) {
                { char *p = (vars->prey);
                moby_start_effect_from_entry(self, fast_arc_tan((*(f32 *)((char *)(p) + 0x10)) - (self->position[0]), (*(f32 *)((char *)(p) + 0x14)) - (self->position[1]))); }
                if (enemy_is_valid_target(self, (vars->prey)) == 0) {
                    moby_set_state(self, 1, -1);
                }
            } else if (math_is_value_within_step_pal((u8 *)self, 32.0f) != 0) {
                target_moby = (vars->prey);
                FastVecScale(scratch, g_yeedil_boss_vec, g_yeedil_boss_scale);
                matrix_mul_vec3(scratch, scratch, self->rot_rows);
                FastVecAdd(scratch, scratch, self->position);
                (vars->prey) = yeedil_boss_spawn_lobbed_object_pal(target_moby, (*(s16 *)((char *)(target_moby) + 0xAA)), (char *)scratch);
                (vars->target_class) = (*(s16 *)((char *)(target_moby) + 0xAA));
                moby_run_type_update(target_moby);
                (self->anim_speed) = g_yeedil_boss_anim_value;
            } else if (math_is_value_within_step_pal((u8 *)self, 50.0f) != 0) {
                (self->anim_speed) = 1.0f;
            }
            if (moby_get_anim_value(self) >= 60.0f) {
                yeedil_boss_choose_attack(self);
                moby_set_state(self, 6, 3);
            }
            break;
        case 6:
            if (flag_set_first_pending(self) != 0) {
                if ((self->next_seq) != 2) {
                    anim_start_blended_pal(self, 2, 0, 0x11);
                }
                moby_set_motion_limits_range_pal(self, (vars->attack_angle) * 0.5f);
            }
            hero_pos = (char *)(&g_hero.motion);
            moby_chase_target_update_pal(self, hero_pos, fast_arc_tan(g_hero.motion.pos[0] - (self->position[0]), g_hero.motion.pos[1] - (self->position[1])));
            if ((vars->move.target_distance) < (vars->attack_angle) && FastDiffRots((self->rot[2]), fast_arc_tan(g_hero.motion.pos[0] - (self->position[0]), g_hero.motion.pos[1] - (self->position[1]))) < 0.087266475f) {
                moby_set_state(self, (vars->next_state), -1);
            }
            break;
        case 7: {
            int n;
            if (flag_set_first_pending(self) != 0) {
                if ((self->next_seq) != 0x11) {
                    anim_start_blended_pal(self, 0x11, 0, 0x11);
                }
                (vars->state_delay) = 0;
            }
            moby_start_effect_from_entry(self, fast_arc_tan(g_hero.motion.pos[0] - (self->position[0]), g_hero.motion.pos[1] - (self->position[1])));
            (vars->last_frame) = g_frame_l20_counter[0];
            matrix_mul_vec3(scratch, g_yeedil_boss_local_vec, self->rot_rows);
            FastVecAdd(scratch, scratch, self->position);
            for (n = 1; n >= 0; n -= 1) {
                qcopy(&scratch[4], scratch);
                vec_add_random_offset(&scratch[4], 1.5f);
                scratch[2] -= 0.5f;
                part_spawn_growing_puff_pal((char *)&scratch[4], g_effect_color_table, 0x60309030, 0x107090, 0x25, math_random_float_range(2.0f, 3.0f) * 210000.0f);
            }
            if ((self->seq) == (self->next_seq) && fast_dec_word_timer(&vars->state_delay) != 0) {
                (vars->state_delay) = ((s32)(g_yeedil_boss_state_value) * 5 + 2) / 6;
                yeedil_boss_compute_shot_launch_pal(self, (char *)&scratch[4], (char *)&scratch[8], &scratch[12]);
                scratch[6] += 1.5f;
                yeedil_enemy_spawn_shot(self, (char *)&scratch[4], 0x64, (f32)(vars->info.attack_damage[0]), math_random_int_below(2), (int)&vars->last_frame);
            }
            if ((s32)(self->state_time) > ((s32)(g_yeedil_boss_frame_limit) * 5 + 2) / 6) {
                moby_set_state(self, 1, -1);
            }
            break;
        }
        case 11:
            if (flag_set_first_pending(self) != 0) {
                if ((self->next_seq) != 0x11) {
                    anim_start_blended_pal(self, 0x11, 0, 0x11);
                }
                (vars->blink_delay) = math_random_int_range(0xA, 0xF);
            }
            enemy_compute_aim_turn_angle(self, (float *)(&g_hero.motion));
            if ((self->seq) == (self->next_seq) && ((self->state_time) % 50U) == 0x19) {
                yeedil_boss_launch_damage_shot_pal(self);
                fast_dec_word_timer(&vars->blink_delay);
            }
            if ((vars->blink_delay) == 0) {
                moby_set_state(self, 1, -1);
            }
            break;
        case 10:
            if (flag_set_first_pending(self) != 0) {
                if ((self->next_seq) != 0x11) {
                    anim_start_blended_pal(self, 0x11, 0, 0x11);
                }
                (vars->blink_delay) = math_random_int_range(0x1E, 0x32);
            }
            if ((self->seq) == (self->next_seq) && (g_frame_l20_counter[0] & 7) == (((s32)self >> 8) & 7)) {
                enemy_fire_projectile_along_aim_pal(self);
                fast_dec_word_timer(&vars->blink_delay);
            }
            if ((vars->blink_delay) == 0) {
                moby_set_state(self, 1, -1);
            }
            break;
        case 8:
            if (flag_set_first_pending(self) != 0) {
                if ((self->next_seq) != 0x11) {
                    anim_start_blended_pal(self, 0x11, 0, 0x11);
                }
                (vars->blink_delay) = math_random_int_range(0xA, 0x14);
            }
            if ((self->seq) == (self->next_seq) && (g_frame_l20_counter[0] & 0x1F) == (((s32)self >> 8) & 0x1F)) {
                yeedil_boss_fire_lobbed_projectile_pal(self);
                fast_dec_word_timer(&vars->blink_delay);
            }
            if ((vars->blink_delay) == 0) {
                moby_set_state(self, 1, -1);
            }
            break;
        case 9:
            if (flag_set_first_pending(self) != 0) {
                if ((self->next_seq) != 0x11) {
                    anim_start_blended_pal(self, 0x11, 0, 0x11);
                }
                (vars->blink_delay) = math_random_int_range(4, 5);
            }
            if ((self->seq) == (self->next_seq) && (g_frame_l20_counter[0] & 0x1F) == (((s32)self >> 8) & 0x1F)) {
                if (yeedil_boss_launch_group_shot_pal(self) != 0) {
                    fast_dec_word_timer(&vars->blink_delay);
                } else {
                    (vars->blink_delay) = 0;
                }
            }
            if ((vars->blink_delay) == 0) {
                moby_set_state(self, 1, -1);
            }
            break;
        case 12:
            if (flag_set_first_pending(self) != 0 && (self->next_seq) != 0x11) {
                anim_start_blended_pal(self, 0x11, 0, 0x11);
            }
            if ((g_frame_l20_counter[0] & 7) == (((s32)self >> 8) & 7)) {
                if (g_yeedil_boss_flag != 0) {
                    moby_set_state(self, 0xD, -1);
                } else if (group_activate_member_along_aim_pal(self) == 0 || group_count_active_members((vars->group_21C)) >= 0x15) {
                    moby_set_state(self, 0xD, -1);
                }
            }
            break;
        case 13:
            state_entered_a = flag_set_first_pending(self);
            step_target = ((char *)&vars->aim_offset_x);
            if (state_entered_a != 0) {
                if ((self->next_seq) != 2) {
                    anim_start_blended_pal(self, 2, 0, 0x11);
                }
                yeedil_boss_compute_side_step(self, step_target);
                moby_set_motion_limits_range_pal(self, 1.0f);
            }
            moby_chase_target_update_pal(self, step_target, fast_arc_tan(g_hero.motion.pos[0] - (self->position[0]), g_hero.motion.pos[1] - (self->position[1])));
            if ((vars->move.target_distance) < 1.0f && FastDiffRots((self->rot[2]), fast_arc_tan(g_hero.motion.pos[0] - (self->position[0]), g_hero.motion.pos[1] - (self->position[1]))) < 0.087266475f) {
                moby_set_state(self, 0xE, -1);
            } else if (group_count_active_members((vars->group_21C)) < 3) {
                moby_set_state(self, 1, -1);
            }
            break;
        case 14:
            if (flag_set_first_pending(self) != 0 && (self->next_seq) != 1) {
                anim_start_blended_pal(self, 1, 0, 0x11);
            }
            enemy_compute_aim_turn_angle(self, (float *)(&g_hero.motion));
            if (vec_distance_xy(self->position, g_hero.motion.pos) < g_yeedil_boss_hero_distance) {
                moby_set_state(self, 0xD, -1);
            }
            if (group_count_active_members((vars->group_21C)) < 3) {
                moby_set_state(self, 1, -1);
            }
            break;
        case 15:
            if (flag_set_first_pending(self) != 0 && (self->next_seq) != 0x15) {
                anim_start_blended_pal(self, 0x15, 0, 0x8);
            }
            { float t = coll_probe_ground_height_below(self->position, 0, 0.5f); ApproachValue((f32 *)&self->position[2], t, 0.20000002f); }
            if ((self->anim_flags) & 2) {
                if ((self->command) != 0) {
                    moby_set_state(self, 1, 0);
                } else {
                    moby_set_state(self, 0x10, -1);
                }
                (self->command) = 0;
            }
            break;
        case 16: {
            f32 dist;
            if (flag_set_first_pending(self) != 0) {
                if ((self->next_seq) != 7) {
                    anim_start_blended_pal(self, 7, 0, 0x11);
                }
                moby_set_motion_limits_range_pal(self, 1.0f);
                (vars->hit_count) = 0;
            }
            if ((self->anim_flags) & 2) {
                switch ((self->seq)) {
                case 7:
                    if ((self->next_seq) != 8) {
                        anim_start_blended_pal(self, 8, 0, 1);
                    }
                    break;
                case 8:
                    if ((self->next_seq) != 9) {
                        anim_start_blended_pal(self, 9, 0, 1);
                    }
                    break;
                case 9:
                    (vars->hit_count) = (vars->hit_count) + 1;
                    break;
                }
            }
            if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
                g_hero.move_lock_timer = 0xC;
            }
            dist = moby_get_anim_value(self);
            if ((self->seq) == (self->next_seq)) {
                if (((self->seq) == 8 && dist < 9.0f) || ((self->seq) == 9 && dist > 12.0f && dist < 30.0f)) {
                    hero_pos_b = (char *)(&g_hero.motion);
                    moby_chase_target_update_pal(self, hero_pos_b, fast_arc_tan(g_hero.motion.pos[0] - (self->position[0]), g_hero.motion.pos[1] - (self->position[1])));
                    if ((self->seq) == (self->next_seq)) {
                        if (((self->seq) == 8 && dist < 9.0f && dist > 7.0f) || ((self->next_seq) == 9 && dist > 25.0f && dist < 30.0f)) {
                            qcopy(scratch, self->position);
                            scratch[2] += 1.0f;
                            coll_sweep_from_object(self, scratch, 0x10008, 0, 1, 0, 5.5f, (f32)(vars->info.damage), 2.0f);
                        }
                    }
                }
            }
            if ((self->seq) == 8 && math_is_value_within_step_pal((u8 *)self, 6.0f) != 0) {
                ((Blk200 *)g_hero_l20_extra_state)->i[0x16C / 4] = 0;
                ((Blk200 *)g_hero_l20_extra_state)->i[0x188 / 4] = 0x25;
                ((Blk200 *)g_hero_l20_extra_state)->f[0x180 / 4] = 0.05f;
            }
            if ((self->seq) == 9 && math_is_value_within_step_pal((u8 *)self, 30.0f) != 0) {
                if ((vars->hit_count) >= 2 || g_hero.state.current == HERO_STATE_SURFACE_HURT) {
                    yeedil_boss_explode_death_pal(self);
                    moby_set_state(self, 3, -1);
                }
                ((Blk200 *)g_hero_l20_extra_state)->f[0x180 / 4] = (f32)((vars->hit_count) + 1) * 0.05f;
                ((Blk200 *)g_hero_l20_extra_state)->i[0x16C / 4] = 0;
                ((Blk200 *)g_hero_l20_extra_state)->i[0x188 / 4] = 0x25;
            }
            break;
        }
        case 17:
            if (flag_set_first_pending(self) != 0) {
                if ((self->next_seq) != 0x15) {
                    anim_start_blended_pal(self, 0x15, 0, 0x8);
                }
                list_moby = g_yeedil_moby_list_heads[0];
                hero_mode = D_L20_001A8F00_gp;
                if (list_moby != 0) {
                    /* Retail keeps these four in saved registers; with literals cc1 folds the two state
                       tests into one range check. */
                    int class_removed = MOBY_CLASS_MEGACORP_HOVER_TANK, state_dead = 0xFE, state_dying = 0xFD;
                    int class_reset = MOBY_CLASS_MEGACORP_TROOPER_LEGS;
                    int id;
                    do {
                        id = (*(s16 *)((char *)(list_moby) + 0xAA));
                        if (id == class_removed && list_moby != 0) {
                            u8 k = (*(u8 *)((char *)(list_moby) + 0x20));
                            if (k != state_dead && k != state_dying) {
                                DeleteMoby(list_moby);
                            }
                            id = (*(s16 *)((char *)(list_moby) + 0xAA));
                        }
                        if (id == class_reset && list_moby != 0) {
                            u8 k = (*(u8 *)((char *)(list_moby) + 0x20));
                            if (k != state_dead && k != state_dying && (*(u8 *)((char *)(list_moby) + 0x21)) == (vars->group_21C)) {
                                SetDeathBits_pal(list_moby, 0, 3);
                                trooper_destroy_parts(list_moby);
                            }
                        }
                        list_moby = (*(char * *)((char *)(list_moby) + 0x28));
                    } while (list_moby != 0);
                    hero_mode = g_hero_vehicle_mode[0];
                }
            } else {
                hero_mode = g_hero_vehicle_mode[0];
            }
            if (hero_mode == 2) {
                ((s32)self->collision) = 0;
                (self->flags) = ((self->flags) | 0x41) & 0xEFFF;
            }
            if ((self->anim_flags) & 2) {
                (*(s32 *)&self->anim_speed) = 0;
            }
            break;
        case 18:
            if (flag_set_first_pending(self) != 0) {
                g_yeedil_boss_state_words[0] = 0;
                request_begin_slot(9, 1, 0, 0, 0);
            }
            if (g_hero_vehicle_mode[0] == 0 && g_boss_timer <= 0 && req_push_queue(g_request_l20_queue, 0x1E) != 0) {
                req_launch_queued(g_request_l20_queue);
                moby_set_state(self, 0x13, -1);
            }
            break;
        case 19:
            if (g_hero_vehicle_mode[0] == 0) {
                if (g_boss_timer <= 0) {
                    g_yeedil_boss_flags[0] = 1;
                    request_begin_slot(9, 1, 0, 0, 0);
                    moby_set_state(self, 0x14, -1);
                }
                if (g_hero_vehicle_mode[0] == 0) {
                    gfx_add_draw_callback_third(gfx_start_screen_effect, self);
                }
            }
            break;
        case 20:
            if (g_hero_vehicle_mode[0] == 0 && g_boss_timer <= 0 && req_push_queue(g_request_l20_queue, 0x1F) != 0) {
                req_launch_queued(g_request_l20_queue);
                moby_set_state(self, 0x15, -1);
            }
            break;
        case 21:
            if (g_hero_vehicle_mode[0] == 0 && g_boss_timer <= 0) {
                int a, b;
                moby_set_state(self, 0x16, -1);
                a = GetLocalizedString(0x1B2C);
                b = GetLocalizedString(0x1122);
                settings_store_four(a, b, GetLocalizedString(0xA1F), 1);
                menu_set_size_limits(0x40, 0x20);
                request_begin_slot(4, 1, 9, 0, 0);
            }
            break;
        case 22:
            g_hero_timer_trigger_a[0] = 0;
            if (g_yeedil_boss_flag_shorts[0] == 1) {
                cutscene_start_scene();
                moby_set_state(self, 0x17, -1);
            } else {
                char *t;
                level_clear_first_table_entry();
                t = g_linked_moby_table[0] + ((vars->cuboid) << 7);
                level_capture_checkpoint_state(t + 0x30, t + 0x70);
                g_yeedil_boss_words[0] = 0;
                hero_record_play_counters_pal();
            }
            break;
        case 24:
            state_entered_b = flag_set_first_pending(self);
            move_target = ((char *)&vars->aim_offset_x);
            if (state_entered_b != 0) {
                f32 mag = math_random_float_range(5.0f, 15.0f);
                f32 ang = math_random_angle();
                char *target;
                f32 y;
                (vars->aim_offset_x) = FastCos(ang) * mag;
                y = FastSin(ang) * mag;
                target = g_linked_moby_table[0] + ((vars->path_index) << 7);
                (vars->unk_17D8) = 0;
                (vars->offset_y) = y;
                FastVecAdd(move_target, move_target, target + 0x30);
                if ((self->next_seq) != 2) {
                    anim_start_blended_pal(self, 2, 0, 0x11);
                }
                moby_set_motion_limits_range_pal(self, 1.5f);
            }
            moby_chase_target_update_pal(self, move_target, fast_arc_tan(g_hero.motion.pos[0] - (self->position[0]), g_hero.motion.pos[1] - (self->position[1])));
            if ((vars->move.target_distance) <= 1.5f && FastDiffRots((self->rot[2]), fast_arc_tan(g_hero.motion.pos[0] - (self->position[0]), g_hero.motion.pos[1] - (self->position[1]))) < 0.087266475f) {
                moby_set_state(self, 0x19, -1);
            }
            break;
        case 25: {
            int anim;
            if (flag_set_first_pending(self) != 0) {
                anim = (math_random_int_below(3) != 0) ? 0x13 : 0x14;
                if ((self->next_seq) != anim) {
                    anim_start_blended_pal(self, anim, 0, 0x11);
                }
            }
            if ((self->anim_flags) & 2) {
                moby_set_state(self, 0x18, -1);
            }
            break;
        }
        }
        yeedil_boss_frame_upkeep_pal(self);
        if ((self->state) != 2) {
            sound_id_b = (vars->sound);
            if (sound_id_b != -1) {
                sound_slot_c = (char *)g_sound_state + sound_id_b * 0x70;
                if ((*(s32 *)((char *)(sound_slot_c) + 0x88)) == (s32)self && (*(u8 *)((char *)(sound_slot_c) + 0x74)) != 0) {
                    snd_stop_voice(sound_id_b);
                }
            }
            (vars->sound) = -1;
        }
    }
}
