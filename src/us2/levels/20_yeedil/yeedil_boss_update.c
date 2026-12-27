#include "common.h"
#include "enums/text_id_us2.h"
#include "enums/message_mode.h"
#include "structs/cuboid.h"
#include "structs/vector.h"
#include "globals/request_queue.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "enums/game_mode.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/particles.h"
#include "game/hero.h"
#include "game/render.h"
#include "game/save.h"
#include "game/ui.h"
#include "structs/camera.h"
/* yeedil_boss_update_us2, the USA v2.00 copy of yeedil_boss_update: the same C, where the two text ids
   0x325E and 0x3210 become 0x30F4 and 0x30A6, and state 5's spawn is guarded by a test of the saved
   object pointer against the word after g_moby_pool_start_l20 (the object table's base). */
#include "structs/moby.h"
#include "pvars/yeedil_boss.h"
#include "structs/hero.h"
#include "structs/voice.h"

extern void SetDeathBits_us2(void *, int, int);
extern int coll_sweep_from_object(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern s32 moby_anim_passes_us2(u8 *, f32);
extern void cutscene_start_scene(void);
extern void trooper_destroy_parts(char *arg0);
extern void electric_orb_set_position_mode(char *arg0, char *arg1, int arg2);
extern void moby_set_motion_limits(char *moby);
extern void yeedil_boss_start_jump(char *actor);
extern void moby_set_motion_limits_range(char *moby, float f);
extern void moby_chase_target_update(char *moby, char *arg1, float f);
extern void enemy_choose_next_state(char *moby);
extern void moby_run_type_update(char *moby);
extern int enemy_is_valid_target(char *moby, char *arg1);
extern Moby *yeedil_boss_spawn_lobbed_object(char *arg0, int arg1, char *arg2);
extern void yeedil_boss_compute_shot_launch(char *, char *, char *, float *);
extern void yeedil_boss_launch_damage_shot(char *arg0);
extern void enemy_compute_aim_turn_angle(char *moby, float *arg1);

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
extern char *g_moby_pool_end_l20 __attribute__((sda));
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

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ u8 unk_74;
    /* 0x75 */ u8 pad_75[0x13];
    /* 0x88 */ s32 unk_88;
} YeedilBossUpdateSoundSlot;

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ u8 unk_74;
    /* 0x75 */ u8 pad_75[0x13];
    /* 0x88 */ s32 unk_88;
} YeedilBossUpdateSoundSlotCheck;

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ u8 unk_74;
    /* 0x75 */ u8 pad_75[0x13];
    /* 0x88 */ s32 unk_88;
} YeedilBossUpdateSoundSlotEnd;

/* Runs the Yeedil boss each frame (moby class 4576): the main state machine that picks attacks, lobs shots, spawns minions and handles its death (USA v2.00). */
void yeedil_boss_update_us2(Moby *self) {
    float vecs[16] __attribute__((aligned(16)));
    YeedilBossVars *vars;
    int level_mode = g_level_chunks_l20.current;
    int sound_index, anim_done, game_mode, anim_done_b, sound_index_end;
    int mode_now;
    Moby *hero_moby;
    YeedilBossUpdateSoundSlot *sound_slot;
    YeedilBossUpdateSoundSlotCheck *sound_slot_check;
    YeedilBossUpdateSoundSlotEnd *sound_slot_end;
    char *hero_pos, *side_offset, *hero_pos_near, *side_offset_copy;
    Moby *iter;
    Moby *thrown_moby;

    if (level_mode == 2) {
        vars = self->pvars;
        yeedil_boss_init_damage(self);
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
                    self->flags = (self->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                    ((s32)self->collision) = self->pclass->collision;
                }
            }
            if (g_level_chunks_l20.current == 2) {
                g_death_height_l20[0] = self->position[2] - 2.0f;
            }
        }
        switch (self->state) {
        case YEEDIL_BOSS_STANDS:
            if (moby_enters_state(self) != 0 && self->next_seq != 0x13) {
                anim_start_blended(self, 0x13, 0, 0x14);
            }
            hero_moby = g_hero.moby;
            moby_turn_to_yaw(self, fast_arc_tan(hero_moby->position[0] - self->position[0], hero_moby->position[1] - self->position[1]));
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                enemy_choose_next_state(self);
            }
            break;
        case YEEDIL_BOSS_HOLDS_ORB:
            if (moby_enters_state(self) != 0) {
                if (self->next_seq != 6) {
                    anim_start_blended(self, 6, 0, 0x14);
                }
                moby_set_motion_limits(self);
                self->ray_collision = 1;
            }
            sound_slot = (char *)&g_sound_state + vars->sound * 0x70;
            if ((sound_slot->unk_88) != (s32)self || (sound_slot->unk_74) == 0) {
                vars->sound = PlayMobySound(1, 4, self);
            }
            if ((vars->linked_moby) != 0) {
                matrix_mul_vec3(vecs, g_local_to_world_vec, self->rot_rows);
                FastVecAdd(vecs, vecs, self->position);
                electric_orb_set_position_mode(((char *)vars->linked_moby), (char *)vecs, 1);
            }
            if (yeedil_boss_update_grab(self) != 0) {
                moby_set_state(self, YEEDIL_BOSS_JUMPS, -1);
                sound_index = vars->sound;
                if (sound_index != -1 && (sound_slot_check = (char *)&g_sound_state + sound_index * 0x70, (sound_slot_check->unk_88) == (s32)self)) {
                    if ((sound_slot_check->unk_74) != 0) {
                        snd_stop_voice(sound_index);
                    }
                }
                vars->sound = -1;
            }
            break;
        case YEEDIL_BOSS_JUMPS:
            if (moby_enters_state(self) != 0) {
                yeedil_boss_start_jump(self);
                if (self->next_seq != 6) {
                    anim_start_blended(self, 6, 0, 0x14);
                }
                self->ray_collision = 1;
                if ((vars->linked_moby) == 0) {
                    if (vars->choice != 0) {
                        ((char *)vars->linked_moby) = electric_orb_spawn(self, self->position);
                    }
                }
            }
            if ((vars->linked_moby) != 0) {
                matrix_mul_vec3(vecs, g_local_to_world_vec, self->rot_rows);
                FastVecAdd(vecs, vecs, self->position);
                electric_orb_set_position_mode(((char *)vars->linked_moby), (char *)vecs, 0);
            }
            StepAngleTowardTarget(&vars->grab_turn, 0, 0.0f, PER_SEC(DEG(360)));
            if (UpdateBouncingMoby(self) != 0) {
                if (g_hero.state.current != HERO_STATE_SURFACE_HURT && (fast_dec_word_timer(&vars->choice) == 1 || g_yeedil_boss_debug_flag != 0)) {
                    if (vars->timer_1810 > 0) {
                        vars->timer_1810 = -1;
                        yeedil_boss_spawn_minion_at_point(self);
                    }
                    enemy_choose_next_state(self);
                    self->ray_collision = 2;
                } else {
                    moby_set_state(self, YEEDIL_BOSS_HOLDS_ORB, 1);
                }
            }
            break;
        case YEEDIL_BOSS_CHASES:
            if (moby_enters_state(self) != 0) {
                moby_set_motion_limits_range(self, g_yeedil_boss_motion_range);
                if (self->next_seq != 2) {
                    anim_start_blended(self, 2, 0, 0x14);
                }
            }
            { Moby *p = vars->prey;
            moby_chase_target_update(self, (char *)p->position, fast_arc_tan((p->position[0]) - self->position[0], (p->position[1]) - self->position[1])); }
            if (enemy_is_valid_target(self, vars->prey) == 0) {
                moby_set_state(self, YEEDIL_BOSS_STANDS, -1);
            } else {
                if (vars->move.target_distance <= g_yeedil_boss_motion_range || self->state_time >= 0x12D) {
                    moby_set_state(self, YEEDIL_BOSS_LOBS_OBJECT, -1);
                }
            }
            break;
        case YEEDIL_BOSS_LOBS_OBJECT:
            if (moby_enters_state(self) != 0 && self->next_seq != 0xB) {
                anim_start_blended(self, 0xB, 0, 0xF);
            }
            if (moby_get_anim_value(self) < 31.0f) {
                { Moby *p = vars->prey;
                moby_turn_to_yaw(self, fast_arc_tan((p->position[0]) - self->position[0], (p->position[1]) - self->position[1])); }
                if (enemy_is_valid_target(self, vars->prey) == 0) {
                    moby_set_state(self, YEEDIL_BOSS_STANDS, -1);
                }
            } else if (moby_anim_passes_us2((u8 *)self, 32.0f) != 0) {
                thrown_moby = vars->prey;
                if (thrown_moby < g_moby_pool_end_l20) {
                    FastVecScale(vecs, g_yeedil_boss_vec, g_yeedil_boss_scale);
                    matrix_mul_vec3(vecs, vecs, self->rot_rows);
                    FastVecAdd(vecs, vecs, self->position);
                    vars->prey = yeedil_boss_spawn_lobbed_object(thrown_moby, thrown_moby->oclass, (char *)vecs);
                    vars->target_class = thrown_moby->oclass;
                    moby_run_type_update(thrown_moby);
                    self->anim_speed = g_yeedil_boss_anim_value;
                }
            } else if (moby_anim_passes_us2((u8 *)self, 50.0f) != 0) {
                self->anim_speed = 1.0f;
            }
            if (moby_get_anim_value(self) >= 60.0f) {
                yeedil_boss_choose_attack(self);
                moby_set_state(self, YEEDIL_BOSS_MOVES, 3);
            }
            break;
        case YEEDIL_BOSS_MOVES:
            if (moby_enters_state(self) != 0) {
                if (self->next_seq != 2) {
                    anim_start_blended(self, 2, 0, 0x14);
                }
                moby_set_motion_limits_range(self, vars->attack_angle * 0.5f);
            }
            hero_pos = (char *)g_hero.motion.pos;
            moby_chase_target_update(self, hero_pos, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
            if (vars->move.target_distance < vars->attack_angle && FastDiffRots(self->rot[2], fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1])) < DEG(5)) {
                moby_set_state(self, vars->next_state, -1);
            }
            break;
        case YEEDIL_BOSS_FIRES_SHOTS: {
            int puff;
            if (moby_enters_state(self) != 0) {
                if (self->next_seq != 0x11) {
                    anim_start_blended(self, 0x11, 0, 0x14);
                }
                vars->state_delay = 0;
            }
            moby_turn_to_yaw(self, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
            vars->last_frame = g_level_frame_count_l20[0];
            matrix_mul_vec3(vecs, g_yeedil_boss_local_vec, self->rot_rows);
            FastVecAdd(vecs, vecs, self->position);
            for (puff = 1; puff >= 0; puff -= 1) {
                qcopy(&vecs[4], vecs);
                vec_add_random_offset(&vecs[4], 1.5f);
                vecs[2] -= 0.5f;
                part_spawn_growing_puff(&vecs[4], &g_zero_vector_l20, 0x60309030, 0x107090, 0x2D, math_random_float_range(2.0f, 3.0f) * 210000.0f);
            }
            if (self->seq == self->next_seq && fast_dec_word_timer(&vars->state_delay) != 0) {
                vars->state_delay = g_yeedil_boss_state_value;
                yeedil_boss_compute_shot_launch(self, (char *)&vecs[4], (char *)&vecs[8], &vecs[12]);
                vecs[6] += 1.5f;
                yeedil_enemy_spawn_shot(self, (char *)&vecs[4], 0x78, (f32)vars->info.attack_damage[0], math_random_int_below(2), &vars->last_frame);
            }
            if (g_yeedil_boss_frame_limit < (s32)self->state_time) {
                moby_set_state(self, YEEDIL_BOSS_STANDS, -1);
            }
            break;
        }
        case YEEDIL_BOSS_FIRES_DAMAGE_SHOTS:
            if (moby_enters_state(self) != 0) {
                if (self->next_seq != 0x11) {
                    anim_start_blended(self, 0x11, 0, 0x14);
                }
                vars->blink_delay = math_random_int_range(0xA, 0xF);
            }
            enemy_compute_aim_turn_angle(self, g_hero.motion.pos);
            if (self->seq == self->next_seq && (self->state_time % 60) == 0x1E) {
                yeedil_boss_launch_damage_shot(self);
                fast_dec_word_timer(&vars->blink_delay);
            }
            if (vars->blink_delay == 0) {
                moby_set_state(self, YEEDIL_BOSS_STANDS, -1);
            }
            break;
        case YEEDIL_BOSS_FIRES_AT_PLAYER:
            if (moby_enters_state(self) != 0) {
                if (self->next_seq != 0x11) {
                    anim_start_blended(self, 0x11, 0, 0x14);
                }
                vars->blink_delay = math_random_int_range(0x1E, 0x32);
            }
            if (self->seq == self->next_seq && (g_level_frame_count_l20[0] & 7) == (((s32)self >> 8) & 7)) {
                enemy_fire_projectile_along_aim(self);
                fast_dec_word_timer(&vars->blink_delay);
            }
            if (vars->blink_delay == 0) {
                moby_set_state(self, YEEDIL_BOSS_STANDS, -1);
            }
            break;
        case YEEDIL_BOSS_LOBS_SHOTS:
            if (moby_enters_state(self) != 0) {
                if (self->next_seq != 0x11) {
                    anim_start_blended(self, 0x11, 0, 0x14);
                }
                vars->blink_delay = math_random_int_range(0xA, 0x14);
            }
            if (self->seq == self->next_seq && (g_level_frame_count_l20[0] & 0x1F) == (((s32)self >> 8) & 0x1F)) {
                yeedil_boss_fire_lobbed_projectile(self);
                fast_dec_word_timer(&vars->blink_delay);
            }
            if (vars->blink_delay == 0) {
                moby_set_state(self, YEEDIL_BOSS_STANDS, -1);
            }
            break;
        case YEEDIL_BOSS_FIRES_GROUP_SHOT:
            if (moby_enters_state(self) != 0) {
                if (self->next_seq != 0x11) {
                    anim_start_blended(self, 0x11, 0, 0x14);
                }
                vars->blink_delay = math_random_int_range(4, 5);
            }
            if (self->seq == self->next_seq && (g_level_frame_count_l20[0] & 0x1F) == (((s32)self >> 8) & 0x1F)) {
                if (yeedil_boss_launch_group_shot(self) != 0) {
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
            if (moby_enters_state(self) != 0 && self->next_seq != 0x11) {
                anim_start_blended(self, 0x11, 0, 0x14);
            }
            if ((g_level_frame_count_l20[0] & 7) == (((s32)self >> 8) & 7)) {
                if (g_yeedil_boss_flag != 0) {
                    moby_set_state(self, YEEDIL_BOSS_STEPS_ASIDE, -1);
                } else if (group_activate_member_along_aim(self) == 0 || group_count_active_members(vars->group_21C) >= 0x15) {
                    moby_set_state(self, YEEDIL_BOSS_STEPS_ASIDE, -1);
                }
            }
            break;
        case YEEDIL_BOSS_STEPS_ASIDE:
            anim_done = moby_enters_state(self);
            side_offset = ((char *)&vars->aim_offset_x);
            if (anim_done != 0) {
                if (self->next_seq != 2) {
                    anim_start_blended(self, 2, 0, 0x14);
                }
                yeedil_boss_compute_side_step(self, side_offset);
                moby_set_motion_limits_range(self, 1.0f);
            }
            moby_chase_target_update(self, side_offset, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
            if (vars->move.target_distance < 1.0f && FastDiffRots(self->rot[2], fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1])) < DEG(5)) {
                moby_set_state(self, YEEDIL_BOSS_WATCHES_MINIONS, -1);
            } else if (group_count_active_members(vars->group_21C) < 3) {
                moby_set_state(self, YEEDIL_BOSS_STANDS, -1);
            }
            break;
        case YEEDIL_BOSS_WATCHES_MINIONS:
            if (moby_enters_state(self) != 0 && self->next_seq != 1) {
                anim_start_blended(self, 1, 0, 0x14);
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
            if (moby_enters_state(self) != 0 && self->next_seq != 0x15) {
                anim_start_blended(self, 0x15, 0, 0xA);
            }
            { float cuboid = coll_probe_ground_height_below(self->position, 0, 0.5f); ApproachValue(&self->position[2], cuboid, PER_SEC(10)); }
            if (self->anim_flags & MOBY_ANIM_ENDED) {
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
            if (moby_enters_state(self) != 0) {
                if (self->next_seq != 7) {
                    anim_start_blended(self, 7, 0, 0x14);
                }
                moby_set_motion_limits_range(self, 1.0f);
                vars->hit_count = 0;
            }
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                switch (self->seq) {
                case 7:
                    if (self->next_seq != 8) {
                        anim_start_blended(self, 8, 0, 1);
                    }
                    break;
                case 8:
                    if (self->next_seq != 9) {
                        anim_start_blended(self, 9, 0, 1);
                    }
                    break;
                case 9:
                    vars->hit_count = vars->hit_count + 1;
                    break;
                }
            }
            if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
                g_hero.move_lock_timer = 0xF;
            }
            dist = moby_get_anim_value(self);
            if (self->seq == self->next_seq) {
                if ((self->seq == 8 && dist < 9.0f) || (self->seq == 9 && dist > 12.0f && dist < 30.0f)) {
                    hero_pos_near = (char *)g_hero.motion.pos;
                    moby_chase_target_update(self, hero_pos_near, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
                    if (self->seq == self->next_seq) {
                        if ((self->seq == 8 && dist < 9.0f && dist > 7.0f) || (self->next_seq == 9 && dist > 25.0f && dist < 30.0f)) {
                            qcopy(vecs, self->position);
                            vecs[2] += 1.0f;
                            coll_sweep_from_object(self, vecs, 0x10008, 0, 1, 0, 5.5f, (f32)vars->info.damage, 2.0f);
                        }
                    }
                }
            }
            if (self->seq == 8 && moby_anim_passes_us2((u8 *)self, 6.0f) != 0) {
                g_camera_l20.shake[0].frames_max = 0;
                g_camera_l20.shake[2].frames = 0x2D;
                g_camera_l20.shake[2].amplitude = 0.05f;
            }
            if (self->seq == 9 && moby_anim_passes_us2((u8 *)self, 30.0f) != 0) {
                if (vars->hit_count >= 2 || g_hero.state.current == HERO_STATE_SURFACE_HURT) {
                    yeedil_boss_explode_death(self);
                    moby_set_state(self, YEEDIL_BOSS_JUMPS, -1);
                }
                g_camera_l20.shake[2].amplitude = (f32)((vars->hit_count) + 1) * 0.05f;
                g_camera_l20.shake[0].frames_max = 0;
                g_camera_l20.shake[2].frames = 0x2D;
            }
            break;
        }
        case YEEDIL_BOSS_DIES:
            if (moby_enters_state(self) != 0) {
                if (self->next_seq != 0x15) {
                    anim_start_blended(self, 0x15, 0, 0xA);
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
                                SetDeathBits_us2(iter, 0, 3);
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
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                self->anim_speed = 0;
            }
            break;
        case YEEDIL_BOSS_STARTS_ENDING:
            if (moby_enters_state(self) != 0) {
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
                first_text = GetLocalizedString(TEXT_CHALLENGE_MODE);
                second_text = GetLocalizedString(TEXT_TIMEWARP_TO_BEFORE_THE_LAST_BOSS);
                settings_store_four(first_text, second_text, GetLocalizedString(TEXT_CHALLENGE_MODE_HELP), 1);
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
                hero_record_death();
            }
            break;
        case YEEDIL_BOSS_WANDERS:
            anim_done_b = moby_enters_state(self);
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
                    anim_start_blended(self, 2, 0, 0x14);
                }
                moby_set_motion_limits_range(self, 1.5f);
            }
            moby_chase_target_update(self, side_offset_copy, fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]));
            if (vars->move.target_distance <= 1.5f && FastDiffRots(self->rot[2], fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1])) < DEG(5)) {
                moby_set_state(self, YEEDIL_BOSS_GESTURES, -1);
            }
            break;
        case YEEDIL_BOSS_GESTURES: {
            int anim;
            if (moby_enters_state(self) != 0) {
                anim = (math_random_int_below(3) != 0) ? 0x13 : 0x14;
                if (self->next_seq != anim) {
                    anim_start_blended(self, anim, 0, 0x14);
                }
            }
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                moby_set_state(self, YEEDIL_BOSS_WANDERS, -1);
            }
            break;
        }
        }
        yeedil_boss_frame_upkeep(self);
        if (self->state != YEEDIL_BOSS_HOLDS_ORB) {
            sound_index_end = vars->sound;
            if (sound_index_end != -1) {
                sound_slot_end = (char *)&g_sound_state + sound_index_end * 0x70;
                if ((sound_slot_end->unk_88) == (s32)self && (sound_slot_end->unk_74) != 0) {
                    snd_stop_voice(sound_index_end);
                }
            }
            vars->sound = -1;
        }
    }
}
