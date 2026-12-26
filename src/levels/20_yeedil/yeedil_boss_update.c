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
extern void SetDeathBits(void *, int, int);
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
extern s32 math_is_value_within_step(u8 *, f32);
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

/* Runs the main Yeedil enemy each frame (moby class 4576). It walks, throws things and shoots at the hero, calls in helpers, and plays the scripted end of the fight. */
void yeedil_boss_update(Moby *self) {
    float vecs[16] __attribute__((aligned(16)));
    YeedilBossVars *pvars;
    int level_mode = g_level_mode[0];
    int sound_index, anim_done, game_mode, anim_done_b, sound_index_end;
    int mode_now;
    Moby *hero_moby;
    char *target, *hero_pos, *side_offset, *hero_pos_near, *iter, *side_offset_copy, *sound_slot, *sound_slot_check, *sound_slot_end;

    if (level_mode == 2) {
        pvars = (self->pvars);
        yeedil_boss_init_damage(self);
        if ((self->behavior) == 6) {
            if ((self->state) == 0x18 || (self->state) == 0x19) {
                if (IsPointInCuboid(&g_hero.motion, (pvars->path_index)) != 0) {
                    qcopy(vecs, g_yeedil_boss_vectors);
                    qzero_nc(&vecs[4]);
                    vecs[6] = g_yeedil_boss_vector_tail[0];
                    level_capture_checkpoint_state(vecs, &vecs[4]);
                    g_level_interp_counter = g_level_interp_counter + 1.0f;
                    moby_set_state(self, 1, 0);
                    mode_now = g_hero_vehicle_mode[0];
                } else {
                    mode_now = D_L20_001A8F00_gp;
                }
                /* ctr is 2 here; retail compares against its saved copy. */
                if (mode_now == level_mode) {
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
                anim_start_blended(self, 0x13, 0, 0x14);
            }
            hero_moby = g_hero.moby;
            moby_start_effect_from_entry(self, fast_arc_tan((hero_moby->position[0]) - (self->position[0]), (hero_moby->position[1]) - (self->position[1])));
            if ((self->anim_flags) & 2) {
                enemy_choose_next_state(self);
            }
            break;
        case 2:
            if (flag_set_first_pending(self) != 0) {
                if ((self->next_seq) != 6) {
                    anim_start_blended(self, 6, 0, 0x14);
                }
                moby_set_motion_limits(self);
                (self->ray_collision) = 1;
            }
            sound_slot = (char *)g_sound_state + (pvars->sound) * 0x70;
            if ((*(s32 *)((char *)(sound_slot) + 0x88)) != (s32)self || (*(u8 *)((char *)(sound_slot) + 0x74)) == 0) {
                (pvars->sound) = PlayMobySound(1, 4, self);
            }
            if (((char *)pvars->linked_moby) != 0) {
                matrix_mul_vec3(vecs, g_local_to_world_vec, self->rot_rows);
                FastVecAdd(vecs, vecs, self->position);
                electric_orb_set_position_mode(((char *)pvars->linked_moby), (char *)vecs, 1);
            }
            if (yeedil_boss_update_grab(self) != 0) {
                moby_set_state(self, 3, -1);
                sound_index = (pvars->sound);
                if (sound_index != -1 && (sound_slot_check = (char *)g_sound_state + sound_index * 0x70, (*(s32 *)((char *)(sound_slot_check) + 0x88)) == (s32)self)) {
                    if ((*(u8 *)((char *)(sound_slot_check) + 0x74)) != 0) {
                        snd_stop_voice(sound_index);
                    }
                }
                (pvars->sound) = -1;
            }
            break;
        case 3:
            if (flag_set_first_pending(self) != 0) {
                yeedil_boss_start_jump(self);
                if ((self->next_seq) != 6) {
                    anim_start_blended(self, 6, 0, 0x14);
                }
                (self->ray_collision) = 1;
                if (((char *)pvars->linked_moby) == 0) {
                    if ((pvars->choice) != 0) {
                        ((char *)pvars->linked_moby) = electric_orb_spawn(self, self->position);
                    }
                }
            }
            if (((char *)pvars->linked_moby) != 0) {
                matrix_mul_vec3(vecs, g_local_to_world_vec, self->rot_rows);
                FastVecAdd(vecs, vecs, self->position);
                electric_orb_set_position_mode(((char *)pvars->linked_moby), (char *)vecs, 0);
            }
            StepAngleTowardTarget((float *)&pvars->grab_turn, 0, 0.0f, 0.10471977f);
            if (UpdateBouncingMoby(self) != 0) {
                if (g_hero.state.current != HERO_STATE_SURFACE_HURT && (fast_dec_word_timer(&pvars->choice) == 1 || g_yeedil_boss_debug_flag != 0)) {
                    if ((pvars->timer_1810) > 0) {
                        (pvars->timer_1810) = -1;
                        yeedil_boss_spawn_minion_at_point(self);
                    }
                    enemy_choose_next_state(self);
                    (self->ray_collision) = 2;
                } else {
                    moby_set_state(self, 2, 1);
                }
            }
            break;
        case 4:
            if (flag_set_first_pending(self) != 0) {
                moby_set_motion_limits_range(self, g_yeedil_boss_motion_range);
                if ((self->next_seq) != 2) {
                    anim_start_blended(self, 2, 0, 0x14);
                }
            }
            { char *prey = (pvars->prey);
            moby_chase_target_update(self, prey + 0x10, fast_arc_tan((*(f32 *)((char *)(prey) + 0x10)) - (self->position[0]), (*(f32 *)((char *)(prey) + 0x14)) - (self->position[1]))); }
            if (enemy_is_valid_target(self, (pvars->prey)) == 0) {
                moby_set_state(self, 1, -1);
            } else {
                if ((pvars->move.target_distance) <= g_yeedil_boss_motion_range || (self->state_time) >= 0x12DU) {
                    moby_set_state(self, 5, -1);
                }
            }
            break;
        case 5:
            if (flag_set_first_pending(self) != 0 && (self->next_seq) != 0xB) {
                anim_start_blended(self, 0xB, 0, 0xF);
            }
            if (moby_get_anim_value(self) < 31.0f) {
                { char *prey = (pvars->prey);
                moby_start_effect_from_entry(self, fast_arc_tan((*(f32 *)((char *)(prey) + 0x10)) - (self->position[0]), (*(f32 *)((char *)(prey) + 0x14)) - (self->position[1]))); }
                if (enemy_is_valid_target(self, (pvars->prey)) == 0) {
                    moby_set_state(self, 1, -1);
                }
            } else if (math_is_value_within_step((u8 *)self, 32.0f) != 0) {
                target = (pvars->prey);
                FastVecScale(vecs, g_yeedil_boss_vec, g_yeedil_boss_scale);
                matrix_mul_vec3(vecs, vecs, self->rot_rows);
                FastVecAdd(vecs, vecs, self->position);
                (pvars->prey) = yeedil_boss_spawn_lobbed_object(target, (*(s16 *)((char *)(target) + 0xAA)), (char *)vecs);
                (pvars->target_class) = (*(s16 *)((char *)(target) + 0xAA));
                moby_run_type_update(target);
                (self->anim_speed) = g_yeedil_boss_anim_value;
            } else if (math_is_value_within_step((u8 *)self, 50.0f) != 0) {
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
                    anim_start_blended(self, 2, 0, 0x14);
                }
                moby_set_motion_limits_range(self, (pvars->attack_angle) * 0.5f);
            }
            hero_pos = (char *)(&g_hero.motion);
            moby_chase_target_update(self, hero_pos, fast_arc_tan(g_hero.motion.pos[0] - (self->position[0]), g_hero.motion.pos[1] - (self->position[1])));
            if ((pvars->move.target_distance) < (pvars->attack_angle) && FastDiffRots((self->rot[2]), fast_arc_tan(g_hero.motion.pos[0] - (self->position[0]), g_hero.motion.pos[1] - (self->position[1]))) < 0.087266475f) {
                moby_set_state(self, (pvars->next_state), -1);
            }
            break;
        case 7: {
            int puff;
            if (flag_set_first_pending(self) != 0) {
                if ((self->next_seq) != 0x11) {
                    anim_start_blended(self, 0x11, 0, 0x14);
                }
                (pvars->state_delay) = 0;
            }
            moby_start_effect_from_entry(self, fast_arc_tan(g_hero.motion.pos[0] - (self->position[0]), g_hero.motion.pos[1] - (self->position[1])));
            (pvars->last_frame) = g_frame_l20_counter[0];
            matrix_mul_vec3(vecs, g_yeedil_boss_local_vec, self->rot_rows);
            FastVecAdd(vecs, vecs, self->position);
            for (puff = 1; puff >= 0; puff -= 1) {
                qcopy(&vecs[4], vecs);
                vec_add_random_offset(&vecs[4], 1.5f);
                vecs[2] -= 0.5f;
                part_spawn_growing_puff((char *)&vecs[4], g_effect_color_table, 0x60309030, 0x107090, 0x2D, math_random_float_range(2.0f, 3.0f) * 210000.0f);
            }
            if ((self->seq) == (self->next_seq) && fast_dec_word_timer(&pvars->state_delay) != 0) {
                (pvars->state_delay) = g_yeedil_boss_state_value;
                yeedil_boss_compute_shot_launch(self, (char *)&vecs[4], (char *)&vecs[8], &vecs[12]);
                vecs[6] += 1.5f;
                yeedil_enemy_spawn_shot(self, (char *)&vecs[4], 0x78, (f32)(pvars->info.attack_damage[0]), math_random_int_below(2), (int)&pvars->last_frame);
            }
            if (g_yeedil_boss_frame_limit < (s32)(self->state_time)) {
                moby_set_state(self, 1, -1);
            }
            break;
        }
        case 11:
            if (flag_set_first_pending(self) != 0) {
                if ((self->next_seq) != 0x11) {
                    anim_start_blended(self, 0x11, 0, 0x14);
                }
                (pvars->blink_delay) = math_random_int_range(0xA, 0xF);
            }
            enemy_compute_aim_turn_angle(self, (float *)(&g_hero.motion));
            if ((self->seq) == (self->next_seq) && ((self->state_time) % 60U) == 0x1E) {
                yeedil_boss_launch_damage_shot(self);
                fast_dec_word_timer(&pvars->blink_delay);
            }
            if ((pvars->blink_delay) == 0) {
                moby_set_state(self, 1, -1);
            }
            break;
        case 10:
            if (flag_set_first_pending(self) != 0) {
                if ((self->next_seq) != 0x11) {
                    anim_start_blended(self, 0x11, 0, 0x14);
                }
                (pvars->blink_delay) = math_random_int_range(0x1E, 0x32);
            }
            if ((self->seq) == (self->next_seq) && (g_frame_l20_counter[0] & 7) == (((s32)self >> 8) & 7)) {
                enemy_fire_projectile_along_aim(self);
                fast_dec_word_timer(&pvars->blink_delay);
            }
            if ((pvars->blink_delay) == 0) {
                moby_set_state(self, 1, -1);
            }
            break;
        case 8:
            if (flag_set_first_pending(self) != 0) {
                if ((self->next_seq) != 0x11) {
                    anim_start_blended(self, 0x11, 0, 0x14);
                }
                (pvars->blink_delay) = math_random_int_range(0xA, 0x14);
            }
            if ((self->seq) == (self->next_seq) && (g_frame_l20_counter[0] & 0x1F) == (((s32)self >> 8) & 0x1F)) {
                yeedil_boss_fire_lobbed_projectile(self);
                fast_dec_word_timer(&pvars->blink_delay);
            }
            if ((pvars->blink_delay) == 0) {
                moby_set_state(self, 1, -1);
            }
            break;
        case 9:
            if (flag_set_first_pending(self) != 0) {
                if ((self->next_seq) != 0x11) {
                    anim_start_blended(self, 0x11, 0, 0x14);
                }
                (pvars->blink_delay) = math_random_int_range(4, 5);
            }
            if ((self->seq) == (self->next_seq) && (g_frame_l20_counter[0] & 0x1F) == (((s32)self >> 8) & 0x1F)) {
                if (yeedil_boss_launch_group_shot(self) != 0) {
                    fast_dec_word_timer(&pvars->blink_delay);
                } else {
                    (pvars->blink_delay) = 0;
                }
            }
            if ((pvars->blink_delay) == 0) {
                moby_set_state(self, 1, -1);
            }
            break;
        case 12:
            if (flag_set_first_pending(self) != 0 && (self->next_seq) != 0x11) {
                anim_start_blended(self, 0x11, 0, 0x14);
            }
            if ((g_frame_l20_counter[0] & 7) == (((s32)self >> 8) & 7)) {
                if (g_yeedil_boss_flag != 0) {
                    moby_set_state(self, 0xD, -1);
                } else if (group_activate_member_along_aim(self) == 0 || group_count_active_members((pvars->group_21C)) >= 0x15) {
                    moby_set_state(self, 0xD, -1);
                }
            }
            break;
        case 13:
            anim_done = flag_set_first_pending(self);
            side_offset = ((char *)&pvars->aim_offset_x);
            if (anim_done != 0) {
                if ((self->next_seq) != 2) {
                    anim_start_blended(self, 2, 0, 0x14);
                }
                yeedil_boss_compute_side_step(self, side_offset);
                moby_set_motion_limits_range(self, 1.0f);
            }
            moby_chase_target_update(self, side_offset, fast_arc_tan(g_hero.motion.pos[0] - (self->position[0]), g_hero.motion.pos[1] - (self->position[1])));
            if ((pvars->move.target_distance) < 1.0f && FastDiffRots((self->rot[2]), fast_arc_tan(g_hero.motion.pos[0] - (self->position[0]), g_hero.motion.pos[1] - (self->position[1]))) < 0.087266475f) {
                moby_set_state(self, 0xE, -1);
            } else if (group_count_active_members((pvars->group_21C)) < 3) {
                moby_set_state(self, 1, -1);
            }
            break;
        case 14:
            if (flag_set_first_pending(self) != 0 && (self->next_seq) != 1) {
                anim_start_blended(self, 1, 0, 0x14);
            }
            enemy_compute_aim_turn_angle(self, (float *)(&g_hero.motion));
            if (vec_distance_xy(self->position, g_hero.motion.pos) < g_yeedil_boss_hero_distance) {
                moby_set_state(self, 0xD, -1);
            }
            if (group_count_active_members((pvars->group_21C)) < 3) {
                moby_set_state(self, 1, -1);
            }
            break;
        case 15:
            if (flag_set_first_pending(self) != 0 && (self->next_seq) != 0x15) {
                anim_start_blended(self, 0x15, 0, 0xA);
            }
            { float cuboid = coll_probe_ground_height_below(self->position, 0, 0.5f); ApproachValue((f32 *)&self->position[2], cuboid, 0.16666667f); }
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
                    anim_start_blended(self, 7, 0, 0x14);
                }
                moby_set_motion_limits_range(self, 1.0f);
                (pvars->hit_count) = 0;
            }
            if ((self->anim_flags) & 2) {
                switch ((self->seq)) {
                case 7:
                    if ((self->next_seq) != 8) {
                        anim_start_blended(self, 8, 0, 1);
                    }
                    break;
                case 8:
                    if ((self->next_seq) != 9) {
                        anim_start_blended(self, 9, 0, 1);
                    }
                    break;
                case 9:
                    (pvars->hit_count) = (pvars->hit_count) + 1;
                    break;
                }
            }
            if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
                g_hero.move_lock_timer = 0xF;
            }
            dist = moby_get_anim_value(self);
            if ((self->seq) == (self->next_seq)) {
                if (((self->seq) == 8 && dist < 9.0f) || ((self->seq) == 9 && dist > 12.0f && dist < 30.0f)) {
                    hero_pos_near = (char *)(&g_hero.motion);
                    moby_chase_target_update(self, hero_pos_near, fast_arc_tan(g_hero.motion.pos[0] - (self->position[0]), g_hero.motion.pos[1] - (self->position[1])));
                    if ((self->seq) == (self->next_seq)) {
                        if (((self->seq) == 8 && dist < 9.0f && dist > 7.0f) || ((self->next_seq) == 9 && dist > 25.0f && dist < 30.0f)) {
                            qcopy(vecs, self->position);
                            vecs[2] += 1.0f;
                            coll_sweep_from_object(self, vecs, 0x10008, 0, 1, 0, 5.5f, (f32)(pvars->info.damage), 2.0f);
                        }
                    }
                }
            }
            if ((self->seq) == 8 && math_is_value_within_step((u8 *)self, 6.0f) != 0) {
                ((Blk200 *)g_hero_l20_extra_state)->i[0x16C / 4] = 0;
                ((Blk200 *)g_hero_l20_extra_state)->i[0x188 / 4] = 0x2D;
                ((Blk200 *)g_hero_l20_extra_state)->f[0x180 / 4] = 0.05f;
            }
            if ((self->seq) == 9 && math_is_value_within_step((u8 *)self, 30.0f) != 0) {
                if ((pvars->hit_count) >= 2 || g_hero.state.current == HERO_STATE_SURFACE_HURT) {
                    yeedil_boss_explode_death(self);
                    moby_set_state(self, 3, -1);
                }
                ((Blk200 *)g_hero_l20_extra_state)->f[0x180 / 4] = (f32)((pvars->hit_count) + 1) * 0.05f;
                ((Blk200 *)g_hero_l20_extra_state)->i[0x16C / 4] = 0;
                ((Blk200 *)g_hero_l20_extra_state)->i[0x188 / 4] = 0x2D;
            }
            break;
        }
        case 17:
            if (flag_set_first_pending(self) != 0) {
                if ((self->next_seq) != 0x15) {
                    anim_start_blended(self, 0x15, 0, 0xA);
                }
                iter = g_yeedil_moby_list_heads[0];
                game_mode = D_L20_001A8F00_gp;
                if (iter != 0) {
                    /* Retail keeps these four in saved registers; with literals cc1 folds the two state
                       tests into one range check. */
                    int class_removed = MOBY_CLASS_MEGACORP_HOVER_TANK, state_dead = 0xFE, state_dying = 0xFD;
                    int class_reset = MOBY_CLASS_MEGACORP_TROOPER_LEGS;
                    int id;
                    do {
                        id = (*(s16 *)((char *)(iter) + 0xAA));
                        if (id == class_removed && iter != 0) {
                            u8 moby_state = (*(u8 *)((char *)(iter) + 0x20));
                            if (moby_state != state_dead && moby_state != state_dying) {
                                DeleteMoby(iter);
                            }
                            id = (*(s16 *)((char *)(iter) + 0xAA));
                        }
                        if (id == class_reset && iter != 0) {
                            u8 moby_state = (*(u8 *)((char *)(iter) + 0x20));
                            if (moby_state != state_dead && moby_state != state_dying && (*(u8 *)((char *)(iter) + 0x21)) == (pvars->group_21C)) {
                                SetDeathBits(iter, 0, 3);
                                trooper_destroy_parts(iter);
                            }
                        }
                        iter = (*(char * *)((char *)(iter) + 0x28));
                    } while (iter != 0);
                    game_mode = g_hero_vehicle_mode[0];
                }
            } else {
                game_mode = g_hero_vehicle_mode[0];
            }
            if (game_mode == 2) {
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
                int first_text, second_text;
                moby_set_state(self, 0x16, -1);
                first_text = GetLocalizedString(0x325E);
                second_text = GetLocalizedString(0x3210);
                settings_store_four(first_text, second_text, GetLocalizedString(0xA1F), 1);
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
                char *cuboid;
                level_clear_first_table_entry();
                cuboid = g_linked_moby_table[0] + ((pvars->cuboid) << 7);
                level_capture_checkpoint_state(cuboid + 0x30, cuboid + 0x70);
                g_yeedil_boss_words[0] = 0;
                hero_record_play_counters();
            }
            break;
        case 24:
            anim_done_b = flag_set_first_pending(self);
            side_offset_copy = ((char *)&pvars->aim_offset_x);
            if (anim_done_b != 0) {
                f32 radius = math_random_float_range(5.0f, 15.0f);
                f32 angle = math_random_angle();
                char *target;
                f32 offset_y;
                (pvars->aim_offset_x) = FastCos(angle) * radius;
                offset_y = FastSin(angle) * radius;
                target = g_linked_moby_table[0] + ((pvars->path_index) << 7);
                (pvars->unk_17D8) = 0;
                (pvars->offset_y) = offset_y;
                FastVecAdd(side_offset_copy, side_offset_copy, target + 0x30);
                if ((self->next_seq) != 2) {
                    anim_start_blended(self, 2, 0, 0x14);
                }
                moby_set_motion_limits_range(self, 1.5f);
            }
            moby_chase_target_update(self, side_offset_copy, fast_arc_tan(g_hero.motion.pos[0] - (self->position[0]), g_hero.motion.pos[1] - (self->position[1])));
            if ((pvars->move.target_distance) <= 1.5f && FastDiffRots((self->rot[2]), fast_arc_tan(g_hero.motion.pos[0] - (self->position[0]), g_hero.motion.pos[1] - (self->position[1]))) < 0.087266475f) {
                moby_set_state(self, 0x19, -1);
            }
            break;
        case 25: {
            int anim;
            if (flag_set_first_pending(self) != 0) {
                anim = (math_random_int_below(3) != 0) ? 0x13 : 0x14;
                if ((self->next_seq) != anim) {
                    anim_start_blended(self, anim, 0, 0x14);
                }
            }
            if ((self->anim_flags) & 2) {
                moby_set_state(self, 0x18, -1);
            }
            break;
        }
        }
        yeedil_boss_frame_upkeep(self);
        if ((self->state) != 2) {
            sound_index_end = (pvars->sound);
            if (sound_index_end != -1) {
                sound_slot_end = (char *)g_sound_state + sound_index_end * 0x70;
                if ((*(s32 *)((char *)(sound_slot_end) + 0x88)) == (s32)self && (*(u8 *)((char *)(sound_slot_end) + 0x74)) != 0) {
                    snd_stop_voice(sound_index_end);
                }
            }
            (pvars->sound) = -1;
        }
    }
}
