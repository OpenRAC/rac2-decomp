#include "names.h"
/* func_US2_L20_00441AD8, the USA v2.00 copy of func_L20_00440598: the same C, where the two text ids
   0x325E and 0x3210 become 0x30F4 and 0x30A6, and state 5's spawn is guarded by a test of the saved
   object pointer against the word after D_L20_001B2F9C (the object table's base). */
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
extern void SetDeathBits_us2(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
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
extern s32 math_is_value_within_step_us2(u8 *, f32);
extern int flag_set_first_pending(u8 *);
extern int request_begin_slot(int, int, int, int, int);
extern void part_spawn_growing_puff(char *, char *, int, int, int, float);
extern void level_capture_checkpoint_state(void *, void *);
extern void snd_stop_voice(s32);
extern int PlayMobySound(int, int, char *);
extern void hero_record_play_counters(void);
extern void gfx_add_draw_callback_third(void *, void *);
extern void level_clear_first_table_entry(void);
extern int moby_start_effect_from_entry(void *, float);
extern void cutscene_start_scene(void);
extern void trooper_destroy_parts(char *arg0);
extern void electric_orb_set_position_mode(char *arg0, char *arg1, int arg2);
extern void moby_set_motion_limits(char *arg0);
extern void yeedil_boss_start_jump(char *actor);
extern void moby_set_motion_limits_range(char *arg0, float f);
extern void moby_chase_target_update(char *arg0, char *arg1, float f);
extern void enemy_choose_next_state(char *arg0);
extern void moby_run_type_update(char *arg0);
extern int enemy_is_valid_target(char *arg0, char *arg1);
extern char * yeedil_boss_spawn_lobbed_object(char *arg0, int arg1, char *arg2);
extern void yeedil_boss_compute_shot_launch(char *, char *, char *, float *);
extern void yeedil_boss_launch_damage_shot(char *arg0);
extern void enemy_compute_aim_turn_angle(char *arg0, float *arg1);

extern void yeedil_boss_init_damage(char *);
extern int yeedil_boss_update_grab(char *);
extern int UpdateBouncingMoby(char *);
extern char *yeedil_boss_spawn_minion_at_point(char *);
extern void yeedil_boss_choose_attack(char *);
extern void yeedil_boss_frame_upkeep(char *);
extern void yeedil_boss_compute_side_step(char *, char *);
extern u8 *group_activate_member_along_aim(char *);
extern char *enemy_fire_projectile_along_aim(char *);
extern char *yeedil_boss_fire_lobbed_projectile(char *);
extern char *yeedil_boss_launch_group_shot(char *);
extern void yeedil_boss_explode_death(char *);
extern int group_count_active_members(int);
extern char *electric_orb_spawn(char *, char *);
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
extern char *g_moby_l20_list_end __attribute__((sda));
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

/* Runs the Yeedil boss each frame (moby class 4576): the main state machine that picks attacks, lobs shots, spawns minions and handles its death (USA v2.00). */
void yeedil_boss_update_us2(Moby *moby) {
    float scratch[16] __attribute__((aligned(16)));
    YeedilBossVars *vars;
    int level_mode = g_level_mode[0];
    int voice_a, first_frame_a, vehicle_mode_b, first_frame_b, voice_b;
    int vehicle_mode;
    Moby *hero_moby;
    char *thrown_moby, *hero_pos_a, *side_vec_a, *hero_pos_b, *list_moby, *side_vec_b, *sound_slot_1, *sound_slot_2, *sound_slot_3;

    if (level_mode == 2) {
        vars = (moby->pvars);
        yeedil_boss_init_damage(moby);
        if ((moby->behavior) == 6) {
            if ((moby->state) == 0x18 || (moby->state) == 0x19) {
                if (IsPointInCuboid(&g_hero.motion, (vars->path_index)) != 0) {
                    qcopy(scratch, g_yeedil_boss_vectors);
                    qzero_nc(&scratch[4]);
                    scratch[6] = g_yeedil_boss_vector_tail[0];
                    level_capture_checkpoint_state(scratch, &scratch[4]);
                    g_level_interp_counter = g_level_interp_counter + 1.0f;
                    moby_set_state(moby, 1, 0);
                    vehicle_mode = g_hero_vehicle_mode[0];
                } else {
                    vehicle_mode = D_L20_001A8F00_gp;
                }
                /* level_mode is 2 here; retail compares against its saved copy. */
                if (vehicle_mode == level_mode) {
                    ((s32)moby->collision) = 0;
                    (moby->flags) = ((moby->flags) | 0x41) & 0xEFFF;
                } else {
                    (moby->flags) = ((moby->flags) & 0xFFBE) | 0x1000;
                    ((s32)moby->collision) = (moby->pclass->collision);
                }
            }
            if (g_level_mode[0] == 2) {
                g_level_shared_float[0] = (moby->position[2]) - 2.0f;
            }
        }
        switch ((moby->state)) {
        case 1:
            if (flag_set_first_pending(moby) != 0 && (moby->next_seq) != 0x13) {
                anim_start_blended(moby, 0x13, 0, 0x14);
            }
            hero_moby = g_hero.moby;
            moby_start_effect_from_entry(moby, fast_arc_tan((hero_moby->position[0]) - (moby->position[0]), (hero_moby->position[1]) - (moby->position[1])));
            if ((moby->anim_flags) & 2) {
                enemy_choose_next_state(moby);
            }
            break;
        case 2:
            if (flag_set_first_pending(moby) != 0) {
                if ((moby->next_seq) != 6) {
                    anim_start_blended(moby, 6, 0, 0x14);
                }
                moby_set_motion_limits(moby);
                (moby->ray_collision) = 1;
            }
            sound_slot_1 = (char *)g_sound_state + (vars->sound) * 0x70;
            if ((*(s32 *)((char *)(sound_slot_1) + 0x88)) != (s32)moby || (*(u8 *)((char *)(sound_slot_1) + 0x74)) == 0) {
                (vars->sound) = PlayMobySound(1, 4, moby);
            }
            if (((char *)vars->linked_moby) != 0) {
                matrix_mul_vec3(scratch, g_local_to_world_vec, moby->rot_rows);
                FastVecAdd(scratch, scratch, moby->position);
                electric_orb_set_position_mode(((char *)vars->linked_moby), (char *)scratch, 1);
            }
            if (yeedil_boss_update_grab(moby) != 0) {
                moby_set_state(moby, 3, -1);
                voice_a = (vars->sound);
                if (voice_a != -1 && (sound_slot_2 = (char *)g_sound_state + voice_a * 0x70, (*(s32 *)((char *)(sound_slot_2) + 0x88)) == (s32)moby)) {
                    if ((*(u8 *)((char *)(sound_slot_2) + 0x74)) != 0) {
                        snd_stop_voice(voice_a);
                    }
                }
                (vars->sound) = -1;
            }
            break;
        case 3:
            if (flag_set_first_pending(moby) != 0) {
                yeedil_boss_start_jump(moby);
                if ((moby->next_seq) != 6) {
                    anim_start_blended(moby, 6, 0, 0x14);
                }
                (moby->ray_collision) = 1;
                if (((char *)vars->linked_moby) == 0) {
                    if ((vars->choice) != 0) {
                        ((char *)vars->linked_moby) = electric_orb_spawn(moby, moby->position);
                    }
                }
            }
            if (((char *)vars->linked_moby) != 0) {
                matrix_mul_vec3(scratch, g_local_to_world_vec, moby->rot_rows);
                FastVecAdd(scratch, scratch, moby->position);
                electric_orb_set_position_mode(((char *)vars->linked_moby), (char *)scratch, 0);
            }
            StepAngleTowardTarget((float *)&vars->grab_turn, 0, 0.0f, 0.10471977f);
            if (UpdateBouncingMoby(moby) != 0) {
                if (g_hero.state.current != HERO_STATE_SURFACE_HURT && (fast_dec_word_timer(&vars->choice) == 1 || g_yeedil_boss_debug_flag != 0)) {
                    if ((vars->timer_1810) > 0) {
                        (vars->timer_1810) = -1;
                        yeedil_boss_spawn_minion_at_point(moby);
                    }
                    enemy_choose_next_state(moby);
                    (moby->ray_collision) = 2;
                } else {
                    moby_set_state(moby, 2, 1);
                }
            }
            break;
        case 4:
            if (flag_set_first_pending(moby) != 0) {
                moby_set_motion_limits_range(moby, g_yeedil_boss_motion_range);
                if ((moby->next_seq) != 2) {
                    anim_start_blended(moby, 2, 0, 0x14);
                }
            }
            { char *p = (vars->prey);
            moby_chase_target_update(moby, p + 0x10, fast_arc_tan((*(f32 *)((char *)(p) + 0x10)) - (moby->position[0]), (*(f32 *)((char *)(p) + 0x14)) - (moby->position[1]))); }
            if (enemy_is_valid_target(moby, (vars->prey)) == 0) {
                moby_set_state(moby, 1, -1);
            } else {
                if ((vars->move.target_distance) <= g_yeedil_boss_motion_range || (moby->state_time) >= 0x12DU) {
                    moby_set_state(moby, 5, -1);
                }
            }
            break;
        case 5:
            if (flag_set_first_pending(moby) != 0 && (moby->next_seq) != 0xB) {
                anim_start_blended(moby, 0xB, 0, 0xF);
            }
            if (moby_get_anim_value(moby) < 31.0f) {
                { char *p = (vars->prey);
                moby_start_effect_from_entry(moby, fast_arc_tan((*(f32 *)((char *)(p) + 0x10)) - (moby->position[0]), (*(f32 *)((char *)(p) + 0x14)) - (moby->position[1]))); }
                if (enemy_is_valid_target(moby, (vars->prey)) == 0) {
                    moby_set_state(moby, 1, -1);
                }
            } else if (math_is_value_within_step_us2((u8 *)moby, 32.0f) != 0) {
                thrown_moby = (vars->prey);
                if (thrown_moby < g_moby_l20_list_end) {
                    FastVecScale(scratch, g_yeedil_boss_vec, g_yeedil_boss_scale);
                    matrix_mul_vec3(scratch, scratch, moby->rot_rows);
                    FastVecAdd(scratch, scratch, moby->position);
                    (vars->prey) = yeedil_boss_spawn_lobbed_object(thrown_moby, (*(s16 *)((char *)(thrown_moby) + 0xAA)), (char *)scratch);
                    (vars->target_class) = (*(s16 *)((char *)(thrown_moby) + 0xAA));
                    moby_run_type_update(thrown_moby);
                    (moby->anim_speed) = g_yeedil_boss_anim_value;
                }
            } else if (math_is_value_within_step_us2((u8 *)moby, 50.0f) != 0) {
                (moby->anim_speed) = 1.0f;
            }
            if (moby_get_anim_value(moby) >= 60.0f) {
                yeedil_boss_choose_attack(moby);
                moby_set_state(moby, 6, 3);
            }
            break;
        case 6:
            if (flag_set_first_pending(moby) != 0) {
                if ((moby->next_seq) != 2) {
                    anim_start_blended(moby, 2, 0, 0x14);
                }
                moby_set_motion_limits_range(moby, (vars->attack_angle) * 0.5f);
            }
            hero_pos_a = (char *)(&g_hero.motion);
            moby_chase_target_update(moby, hero_pos_a, fast_arc_tan(g_hero.motion.pos[0] - (moby->position[0]), g_hero.motion.pos[1] - (moby->position[1])));
            if ((vars->move.target_distance) < (vars->attack_angle) && FastDiffRots((moby->rot[2]), fast_arc_tan(g_hero.motion.pos[0] - (moby->position[0]), g_hero.motion.pos[1] - (moby->position[1]))) < 0.087266475f) {
                moby_set_state(moby, (vars->next_state), -1);
            }
            break;
        case 7: {
            int n;
            if (flag_set_first_pending(moby) != 0) {
                if ((moby->next_seq) != 0x11) {
                    anim_start_blended(moby, 0x11, 0, 0x14);
                }
                (vars->state_delay) = 0;
            }
            moby_start_effect_from_entry(moby, fast_arc_tan(g_hero.motion.pos[0] - (moby->position[0]), g_hero.motion.pos[1] - (moby->position[1])));
            (vars->last_frame) = g_frame_l20_counter[0];
            matrix_mul_vec3(scratch, g_yeedil_boss_local_vec, moby->rot_rows);
            FastVecAdd(scratch, scratch, moby->position);
            for (n = 1; n >= 0; n -= 1) {
                qcopy(&scratch[4], scratch);
                vec_add_random_offset(&scratch[4], 1.5f);
                scratch[2] -= 0.5f;
                part_spawn_growing_puff((char *)&scratch[4], g_effect_color_table, 0x60309030, 0x107090, 0x2D, math_random_float_range(2.0f, 3.0f) * 210000.0f);
            }
            if ((moby->seq) == (moby->next_seq) && fast_dec_word_timer(&vars->state_delay) != 0) {
                (vars->state_delay) = g_yeedil_boss_state_value;
                yeedil_boss_compute_shot_launch(moby, (char *)&scratch[4], (char *)&scratch[8], &scratch[12]);
                scratch[6] += 1.5f;
                yeedil_enemy_spawn_shot(moby, (char *)&scratch[4], 0x78, (f32)(vars->info.attack_damage[0]), math_random_int_below(2), (int)&vars->last_frame);
            }
            if (g_yeedil_boss_frame_limit < (s32)(moby->state_time)) {
                moby_set_state(moby, 1, -1);
            }
            break;
        }
        case 11:
            if (flag_set_first_pending(moby) != 0) {
                if ((moby->next_seq) != 0x11) {
                    anim_start_blended(moby, 0x11, 0, 0x14);
                }
                (vars->blink_delay) = math_random_int_range(0xA, 0xF);
            }
            enemy_compute_aim_turn_angle(moby, (float *)(&g_hero.motion));
            if ((moby->seq) == (moby->next_seq) && ((moby->state_time) % 60U) == 0x1E) {
                yeedil_boss_launch_damage_shot(moby);
                fast_dec_word_timer(&vars->blink_delay);
            }
            if ((vars->blink_delay) == 0) {
                moby_set_state(moby, 1, -1);
            }
            break;
        case 10:
            if (flag_set_first_pending(moby) != 0) {
                if ((moby->next_seq) != 0x11) {
                    anim_start_blended(moby, 0x11, 0, 0x14);
                }
                (vars->blink_delay) = math_random_int_range(0x1E, 0x32);
            }
            if ((moby->seq) == (moby->next_seq) && (g_frame_l20_counter[0] & 7) == (((s32)moby >> 8) & 7)) {
                enemy_fire_projectile_along_aim(moby);
                fast_dec_word_timer(&vars->blink_delay);
            }
            if ((vars->blink_delay) == 0) {
                moby_set_state(moby, 1, -1);
            }
            break;
        case 8:
            if (flag_set_first_pending(moby) != 0) {
                if ((moby->next_seq) != 0x11) {
                    anim_start_blended(moby, 0x11, 0, 0x14);
                }
                (vars->blink_delay) = math_random_int_range(0xA, 0x14);
            }
            if ((moby->seq) == (moby->next_seq) && (g_frame_l20_counter[0] & 0x1F) == (((s32)moby >> 8) & 0x1F)) {
                yeedil_boss_fire_lobbed_projectile(moby);
                fast_dec_word_timer(&vars->blink_delay);
            }
            if ((vars->blink_delay) == 0) {
                moby_set_state(moby, 1, -1);
            }
            break;
        case 9:
            if (flag_set_first_pending(moby) != 0) {
                if ((moby->next_seq) != 0x11) {
                    anim_start_blended(moby, 0x11, 0, 0x14);
                }
                (vars->blink_delay) = math_random_int_range(4, 5);
            }
            if ((moby->seq) == (moby->next_seq) && (g_frame_l20_counter[0] & 0x1F) == (((s32)moby >> 8) & 0x1F)) {
                if (yeedil_boss_launch_group_shot(moby) != 0) {
                    fast_dec_word_timer(&vars->blink_delay);
                } else {
                    (vars->blink_delay) = 0;
                }
            }
            if ((vars->blink_delay) == 0) {
                moby_set_state(moby, 1, -1);
            }
            break;
        case 12:
            if (flag_set_first_pending(moby) != 0 && (moby->next_seq) != 0x11) {
                anim_start_blended(moby, 0x11, 0, 0x14);
            }
            if ((g_frame_l20_counter[0] & 7) == (((s32)moby >> 8) & 7)) {
                if (g_yeedil_boss_flag != 0) {
                    moby_set_state(moby, 0xD, -1);
                } else if (group_activate_member_along_aim(moby) == 0 || group_count_active_members((vars->group_21C)) >= 0x15) {
                    moby_set_state(moby, 0xD, -1);
                }
            }
            break;
        case 13:
            first_frame_a = flag_set_first_pending(moby);
            side_vec_a = ((char *)&vars->aim_offset_x);
            if (first_frame_a != 0) {
                if ((moby->next_seq) != 2) {
                    anim_start_blended(moby, 2, 0, 0x14);
                }
                yeedil_boss_compute_side_step(moby, side_vec_a);
                moby_set_motion_limits_range(moby, 1.0f);
            }
            moby_chase_target_update(moby, side_vec_a, fast_arc_tan(g_hero.motion.pos[0] - (moby->position[0]), g_hero.motion.pos[1] - (moby->position[1])));
            if ((vars->move.target_distance) < 1.0f && FastDiffRots((moby->rot[2]), fast_arc_tan(g_hero.motion.pos[0] - (moby->position[0]), g_hero.motion.pos[1] - (moby->position[1]))) < 0.087266475f) {
                moby_set_state(moby, 0xE, -1);
            } else if (group_count_active_members((vars->group_21C)) < 3) {
                moby_set_state(moby, 1, -1);
            }
            break;
        case 14:
            if (flag_set_first_pending(moby) != 0 && (moby->next_seq) != 1) {
                anim_start_blended(moby, 1, 0, 0x14);
            }
            enemy_compute_aim_turn_angle(moby, (float *)(&g_hero.motion));
            if (vec_distance_xy(moby->position, g_hero.motion.pos) < g_yeedil_boss_hero_distance) {
                moby_set_state(moby, 0xD, -1);
            }
            if (group_count_active_members((vars->group_21C)) < 3) {
                moby_set_state(moby, 1, -1);
            }
            break;
        case 15:
            if (flag_set_first_pending(moby) != 0 && (moby->next_seq) != 0x15) {
                anim_start_blended(moby, 0x15, 0, 0xA);
            }
            { float t = coll_probe_ground_height_below(moby->position, 0, 0.5f); ApproachValue((f32 *)&moby->position[2], t, 0.16666667f); }
            if ((moby->anim_flags) & 2) {
                if ((moby->command) != 0) {
                    moby_set_state(moby, 1, 0);
                } else {
                    moby_set_state(moby, 0x10, -1);
                }
                (moby->command) = 0;
            }
            break;
        case 16: {
            f32 dist;
            if (flag_set_first_pending(moby) != 0) {
                if ((moby->next_seq) != 7) {
                    anim_start_blended(moby, 7, 0, 0x14);
                }
                moby_set_motion_limits_range(moby, 1.0f);
                (vars->hit_count) = 0;
            }
            if ((moby->anim_flags) & 2) {
                switch ((moby->seq)) {
                case 7:
                    if ((moby->next_seq) != 8) {
                        anim_start_blended(moby, 8, 0, 1);
                    }
                    break;
                case 8:
                    if ((moby->next_seq) != 9) {
                        anim_start_blended(moby, 9, 0, 1);
                    }
                    break;
                case 9:
                    (vars->hit_count) = (vars->hit_count) + 1;
                    break;
                }
            }
            if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
                g_hero.move_lock_timer = 0xF;
            }
            dist = moby_get_anim_value(moby);
            if ((moby->seq) == (moby->next_seq)) {
                if (((moby->seq) == 8 && dist < 9.0f) || ((moby->seq) == 9 && dist > 12.0f && dist < 30.0f)) {
                    hero_pos_b = (char *)(&g_hero.motion);
                    moby_chase_target_update(moby, hero_pos_b, fast_arc_tan(g_hero.motion.pos[0] - (moby->position[0]), g_hero.motion.pos[1] - (moby->position[1])));
                    if ((moby->seq) == (moby->next_seq)) {
                        if (((moby->seq) == 8 && dist < 9.0f && dist > 7.0f) || ((moby->next_seq) == 9 && dist > 25.0f && dist < 30.0f)) {
                            qcopy(scratch, moby->position);
                            scratch[2] += 1.0f;
                            coll_sweep_from_object(moby, scratch, 0x10008, 0, 1, 0, 5.5f, (f32)(vars->info.damage), 2.0f);
                        }
                    }
                }
            }
            if ((moby->seq) == 8 && math_is_value_within_step_us2((u8 *)moby, 6.0f) != 0) {
                ((Blk200 *)g_hero_l20_extra_state)->i[0x16C / 4] = 0;
                ((Blk200 *)g_hero_l20_extra_state)->i[0x188 / 4] = 0x2D;
                ((Blk200 *)g_hero_l20_extra_state)->f[0x180 / 4] = 0.05f;
            }
            if ((moby->seq) == 9 && math_is_value_within_step_us2((u8 *)moby, 30.0f) != 0) {
                if ((vars->hit_count) >= 2 || g_hero.state.current == HERO_STATE_SURFACE_HURT) {
                    yeedil_boss_explode_death(moby);
                    moby_set_state(moby, 3, -1);
                }
                ((Blk200 *)g_hero_l20_extra_state)->f[0x180 / 4] = (f32)((vars->hit_count) + 1) * 0.05f;
                ((Blk200 *)g_hero_l20_extra_state)->i[0x16C / 4] = 0;
                ((Blk200 *)g_hero_l20_extra_state)->i[0x188 / 4] = 0x2D;
            }
            break;
        }
        case 17:
            if (flag_set_first_pending(moby) != 0) {
                if ((moby->next_seq) != 0x15) {
                    anim_start_blended(moby, 0x15, 0, 0xA);
                }
                list_moby = g_yeedil_moby_list_heads[0];
                vehicle_mode_b = D_L20_001A8F00_gp;
                if (list_moby != 0) {
                    /* Retail keeps these four in saved registers; with literals cc1 folds the two state
                       tests into one range check. */
                    int class_removed = 0xCBC, state_dead = 0xFE, state_dying = 0xFD;
                    int class_reset = 0xD0F;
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
                                SetDeathBits_us2(list_moby, 0, 3);
                                trooper_destroy_parts(list_moby);
                            }
                        }
                        list_moby = (*(char * *)((char *)(list_moby) + 0x28));
                    } while (list_moby != 0);
                    vehicle_mode_b = g_hero_vehicle_mode[0];
                }
            } else {
                vehicle_mode_b = g_hero_vehicle_mode[0];
            }
            if (vehicle_mode_b == 2) {
                ((s32)moby->collision) = 0;
                (moby->flags) = ((moby->flags) | 0x41) & 0xEFFF;
            }
            if ((moby->anim_flags) & 2) {
                (*(s32 *)&moby->anim_speed) = 0;
            }
            break;
        case 18:
            if (flag_set_first_pending(moby) != 0) {
                g_yeedil_boss_state_words[0] = 0;
                request_begin_slot(9, 1, 0, 0, 0);
            }
            if (g_hero_vehicle_mode[0] == 0 && g_boss_timer <= 0 && req_push_queue(g_request_l20_queue, 0x1E) != 0) {
                req_launch_queued(g_request_l20_queue);
                moby_set_state(moby, 0x13, -1);
            }
            break;
        case 19:
            if (g_hero_vehicle_mode[0] == 0) {
                if (g_boss_timer <= 0) {
                    g_yeedil_boss_flags[0] = 1;
                    request_begin_slot(9, 1, 0, 0, 0);
                    moby_set_state(moby, 0x14, -1);
                }
                if (g_hero_vehicle_mode[0] == 0) {
                    gfx_add_draw_callback_third(gfx_start_screen_effect, moby);
                }
            }
            break;
        case 20:
            if (g_hero_vehicle_mode[0] == 0 && g_boss_timer <= 0 && req_push_queue(g_request_l20_queue, 0x1F) != 0) {
                req_launch_queued(g_request_l20_queue);
                moby_set_state(moby, 0x15, -1);
            }
            break;
        case 21:
            if (g_hero_vehicle_mode[0] == 0 && g_boss_timer <= 0) {
                int a, b;
                moby_set_state(moby, 0x16, -1);
                a = GetLocalizedString(0x30F4);
                b = GetLocalizedString(0x30A6);
                settings_store_four(a, b, GetLocalizedString(0xA1F), 1);
                menu_set_size_limits(0x40, 0x20);
                request_begin_slot(4, 1, 9, 0, 0);
            }
            break;
        case 22:
            g_hero_timer_trigger_a[0] = 0;
            if (g_yeedil_boss_flag_shorts[0] == 1) {
                cutscene_start_scene();
                moby_set_state(moby, 0x17, -1);
            } else {
                char *t;
                level_clear_first_table_entry();
                t = g_linked_moby_table[0] + ((vars->cuboid) << 7);
                level_capture_checkpoint_state(t + 0x30, t + 0x70);
                g_yeedil_boss_words[0] = 0;
                hero_record_play_counters();
            }
            break;
        case 24:
            first_frame_b = flag_set_first_pending(moby);
            side_vec_b = ((char *)&vars->aim_offset_x);
            if (first_frame_b != 0) {
                f32 mag = math_random_float_range(5.0f, 15.0f);
                f32 ang = math_random_angle();
                char *target;
                f32 y;
                (vars->aim_offset_x) = FastCos(ang) * mag;
                y = FastSin(ang) * mag;
                target = g_linked_moby_table[0] + ((vars->path_index) << 7);
                (vars->unk_17D8) = 0;
                (vars->offset_y) = y;
                FastVecAdd(side_vec_b, side_vec_b, target + 0x30);
                if ((moby->next_seq) != 2) {
                    anim_start_blended(moby, 2, 0, 0x14);
                }
                moby_set_motion_limits_range(moby, 1.5f);
            }
            moby_chase_target_update(moby, side_vec_b, fast_arc_tan(g_hero.motion.pos[0] - (moby->position[0]), g_hero.motion.pos[1] - (moby->position[1])));
            if ((vars->move.target_distance) <= 1.5f && FastDiffRots((moby->rot[2]), fast_arc_tan(g_hero.motion.pos[0] - (moby->position[0]), g_hero.motion.pos[1] - (moby->position[1]))) < 0.087266475f) {
                moby_set_state(moby, 0x19, -1);
            }
            break;
        case 25: {
            int anim;
            if (flag_set_first_pending(moby) != 0) {
                anim = (math_random_int_below(3) != 0) ? 0x13 : 0x14;
                if ((moby->next_seq) != anim) {
                    anim_start_blended(moby, anim, 0, 0x14);
                }
            }
            if ((moby->anim_flags) & 2) {
                moby_set_state(moby, 0x18, -1);
            }
            break;
        }
        }
        yeedil_boss_frame_upkeep(moby);
        if ((moby->state) != 2) {
            voice_b = (vars->sound);
            if (voice_b != -1) {
                sound_slot_3 = (char *)g_sound_state + voice_b * 0x70;
                if ((*(s32 *)((char *)(sound_slot_3) + 0x88)) == (s32)moby && (*(u8 *)((char *)(sound_slot_3) + 0x74)) != 0) {
                    snd_stop_voice(voice_b);
                }
            }
            (vars->sound) = -1;
        }
    }
}
