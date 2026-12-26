#include "names.h"
/* func_PAL_L02_003F639C, the PAL copy of func_00322CC0: the same C at 50 Hz, where frame counts become
 * (x * 5 + 2) / 6 (func_002A7820 results at run time, literals such as animation blends in place), per-frame
 * rates become x * 6 / 5 (and x * 36 / 25 for accelerations), and PAL's own callees take their names.
 */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RobotL02UpdateVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x2];
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0xAC];
    /* 0xE0 */ f32 unk_E0[4];
    /* 0xF0 */ u8 pad_F0[0x140];
    /* 0x230 */ f32 unk_230;
    /* 0x234 */ f32 unk_234;
    /* 0x238 */ f32 unk_238;
    /* 0x23C */ u8 pad_23C[0x4];
    /* 0x240 */ void *target;
    /* 0x244 */ u8 pad_244[0x14];
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ u8 pad_260[0x10];
    /* 0x270 */ s16 unk_270;
    /* 0x272 */ u8 pad_272[0x4];
    /* 0x276 */ s16 unk_276;
    /* 0x278 */ u8 pad_278[0xC];
    /* 0x284 */ f32 unk_284;
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ u8 pad_28C[0x8];
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ u8 pad_298[0x8];
    /* 0x2A0 */ void *entries;
    /* 0x2A4 */ void *unk_2A4;
    /* 0x2A8 */ u8 pad_2A8[0x8];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ u8 pad_2B4[0x8];
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ s32 sound;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ u8 pad_2C8[0x4];
    /* 0x2CC */ f32 unk_2CC;
    /* 0x2D0 */ u8 pad_2D0[0x8];
    /* 0x2D8 */ s32 timer;
    /* 0x2DC */ u8 pad_2DC[0x4];
    /* 0x2E0 */ void *child;
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ f32 unk_2E8;
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ u8 pad_2F4[0x4];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 pad_2FC[0x4];
    /* 0x300 */ f32 unk_300[4];
} RobotL02UpdateVars;


extern int g_current_game_mode MACRO_ADDR;
extern SoundVoices g_sound_state;
extern u32 g_path_table[];
extern char g_str_robot_debug[];

extern int group_enemy_init_update_pal(char *);
extern void DeleteMoby(void *);
extern int moby_step_at_own_position_factor_pal(char *object, float factor);
extern int flag_set_second_pending(char *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int fast_dec_word_timer(void *);
extern void moby_set_state(char *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern float vec_distance_xy(void *, void *);
extern void *moby_get_hit(void *, u32, s32);
extern int moby_dispatch_action_by_kind(char *, char *);
extern int PlayMobySound(int, int, char *);
extern void group_destroy_attached_parts(char *, char *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void vec_scale_to_length(void *, void *, float);
extern void part_spawn_masked_debris_pal(char *, int, float *, float, float, float, float, unsigned char);
extern void SetDeathBits_pal(char *, int, int);
extern int coll_sweep_from_object(char *, char *, int, int, int, int, float, float, float);
extern void part_spawn_explosion_with_sparks_pal(char *, char *, float, float, int);
extern int moby_step_at_own_position_pal(char *);
extern float ApproachValue(void *, float, float);
extern void moby_wander_around_home_point_pal(char *, char *, float, float);
extern void moby_scale_owner_words_by_angles(char *, char *, char *, float, float, float);
extern float moby_turn_toward_position(char *, char *, char *, float, float, float);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern float coll_probe_ground_height_below(void *, int, float);
extern void snd_stop_voice(s32);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void STUB_printf(const char *, ...);
extern void euler_rotation_basis(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float fast_arc_tan(float, float);
extern float vec_length_xy(void *);
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern float fast_vec_dist(void *, void *);
extern int path_follow_nodes_pal(char *, u32);
extern float FastDiffRots(float, float);
extern int moby_turn_toward_target_and_step_pal(char *, void *, float);
extern int moby_step_controller_pal(char *, void *, float);
extern float moby_get_anim_value(char *);
extern int coll_test_hit_at_bone(void *, int, float, float, int, float, int, int, int);
extern void gfx_add_draw_callback_first(void (*)(char *), char *);
extern void enemy_record_position_trail(char *);
extern void robot_draw_trails(char *);
extern void group_enemy_update_turn_joints_pal(char *);

/* Updates a robot enemy: picks its behaviour state, walks and attacks, and explodes when destroyed
   (PAL: 50 Hz timings). */
void robot_l02_update_pal(Moby *self)
{
    float v[4] __attribute__((aligned(16)));
    float w[4] __attribute__((aligned(16)));
    RobotL02UpdateVars *vars = self->pvars;

    if (group_enemy_init_update_pal(self) != 0) {
        DeleteMoby(self);
        return;
    }

    if (self->state != 0xC && self->behavior != 2)
        moby_step_at_own_position_factor_pal(self, self->rot[2]);

    if (g_current_game_mode == 2) {
        self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        self->flags &= ~MOBY_IS_TARGET;
        self->collision = 0;
        if (vars->entries != 0 && vars->unk_2A4 != 0) {
            *(u16 *)(((char *)vars->unk_2A4) + 0x34) |= 0x41;
            *(u16 *)(((char *)vars->unk_2A4) + 0x34) &= ~0x1000;
            *(int *)(((char *)vars->unk_2A4) + 0x98) = 0;
            *(u16 *)(((char *)vars->entries) + 0x34) |= 0x41;
            *(u16 *)(((char *)vars->entries) + 0x34) &= ~0x1000;
            *(int *)(((char *)vars->entries) + 0x98) = 0;
        }
        return;
    }

    self->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
    self->flags |= MOBY_IS_TARGET;
    self->collision = self->pclass->collision;
    if (vars->entries != 0 && vars->unk_2A4 != 0) {
        *(u16 *)(((char *)vars->unk_2A4) + 0x34) &= ~0x41;
        *(u16 *)(((char *)vars->unk_2A4) + 0x34) |= 0x1000;
        *(int *)(((char *)vars->unk_2A4) + 0x98) = *(int *)(*(char **)(((char *)vars->unk_2A4) + 0x24) + 0x10);
        *(u16 *)(((char *)vars->entries) + 0x34) &= ~0x41;
        *(u16 *)(((char *)vars->entries) + 0x34) |= 0x1000;
        *(int *)(((char *)vars->entries) + 0x98) = *(int *)(*(char **)(((char *)vars->entries) + 0x24) + 0x10);
    }

    switch (self->behavior) {
    case 0:
        if (flag_set_second_pending(self) != 0)
            moby_set_controller_speed_limits(self, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
        if (vars->unk_258 == 1 && vars->unk_294 != 0 && g_current_game_mode != 2) {
            if (fast_dec_word_timer((char *)vars + 0x2D0) != 0) {
                moby_set_state(self, 0xB, 4);
                if (self->seq == 0) {
                    if (self->next_seq != 1)
                        anim_start_blended_pal(self, 1, 0, 3);
                } else if (self->next_seq != 5) {
                    int variant = math_random_int_below(2);
                    anim_start_blended_pal(self, 5, variant, (math_random_int_range(10, 20) * 5 + 2) / 6);
                }
                if (vars->unk_288 != -1) {
                    moby_set_state(self, 0xA, 1);
                    if (self->next_seq != 0x1A)
                        anim_start_blended_pal(self, 0x1A, 0, 3);
                }
            }
        } else if (vec_distance_xy(self->position, ((char *)vars->target) + 0x10) <= 3.4f) {
            moby_set_state(self, 0xB, 4);
            if (self->seq == 0) {
                if (self->next_seq != 1)
                    anim_start_blended_pal(self, 1, 0, 3);
            } else if (self->next_seq != 5) {
                int variant = math_random_int_below(2);
                anim_start_blended_pal(self, 5, variant, (math_random_int_range(10, 20) * 5 + 2) / 6);
            }
            vars->unk_294 = 1;
        } else if (vars->unk_276 != 0 && vars->unk_294 != 0) {
            moby_set_state(self, 9, 3);
            vars->unk_276 = 0;
            if (vars->unk_270 < 250)
                vars->unk_270 = (math_random_int_range(480, 600) * 5 + 2) / 6;
        }
        break;
    case 2: {
        char *hit;
        if (flag_set_second_pending(self) != 0)
            moby_set_controller_speed_limits(self, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
        self->collision = 0;
        if (vars->unk_258 == 1 && vars->unk_294 != 0 && vars->unk_2E4 == 0) {
            if (fast_dec_word_timer((char *)vars + 0x2D0) != 0) {
                moby_set_state(self, 5, -1);
                if (self->next_seq != 0x19)
                    anim_start_blended_pal(self, 0x19, 0, 3);
                vars->unk_2E4 = 1;
            }
        } else if (vars->unk_276 != 0 && vars->unk_294 != 0 && vars->unk_2E4 == 0) {
            vars->unk_276 = 0;
            moby_set_state(self, 5, -1);
            if (self->next_seq != 0x19)
                anim_start_blended_pal(self, 0x19, 0, 3);
            vars->unk_2E4 = 1;
        }
        hit = moby_get_hit(vars->child, 0x10000, 0);
        if (hit != 0 && vars->unk_26 <= 0) {
            vars->unk_20 -= *(float *)(hit + 0x2C);
            *(u8 *)(((char *)vars->child) + 0xA8) = 0xFF;
            vars->unk_26 = 0xC;
            if (vars->unk_2E4 == 0) {
                moby_set_state(self, 5, -1);
                if (self->next_seq != 0x19)
                    anim_start_blended_pal(self, 0x19, 0, 3);
                vars->unk_2E4 = 1;
            }
            if (vars->unk_20 <= 0.0f)
                moby_set_state(self, 0xF, 5);
        }
        qcopy(((char *)vars->child) + 0x10, self->position);
        break;
    }
    case 3:
        if (flag_set_second_pending(self) != 0)
            moby_set_controller_speed_limits(self, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
        if ((vars->unk_258 == 1 || vars->unk_25C == 1) && vars->unk_294 != 0
            && g_hero.motion.pos[2] - self->position[2] < 3.25f) {
            moby_set_state(self, 0xB, 4);
            if (self->seq == 0) {
                if (self->next_seq != 1)
                    anim_start_blended_pal(self, 1, 0, 3);
            } else if (self->next_seq != 5) {
                int variant = math_random_int_below(2);
                anim_start_blended_pal(self, 5, variant, (math_random_int_range(10, 20) * 5 + 2) / 6);
            }
        } else if (vars->unk_270 == 0) {
            moby_set_state(self, 2, 0);
            if (self->next_seq != 4)
                anim_start_blended_pal(self, 4, 0, 0x8);
        }
        break;
    case 4:
        if (flag_set_second_pending(self) != 0)
            moby_set_controller_speed_limits(self, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
        if ((vars->unk_258 != 1 && vars->unk_25C != 1)
            || vars->unk_238 - self->position[2] >= 3.25f) {
            if (self->state != 5) if (self->state != 4) {
                moby_set_state(self, 9, 3);
                if (self->next_seq != 7) {
                    int variant = math_random_int_below(2);
                    anim_start_blended_pal(self, 7, variant, (math_random_int_range(10, 20) * 5 + 2) / 6);
                }
                vars->unk_270 = (math_random_int_range(580, 600) * 5 + 2) / 6;
            }
        }
        break;
    case 5: {
        int flags = moby_dispatch_action_by_kind(self, (char *)vars + 0x60);
        if ((flags & 1) || (vars->unk_20 <= 0.0f && vars->unk_2EC == 0)) {
            char *child;
            PlayMobySound(0xD, 0, self);
            group_destroy_attached_parts(self, &vars->entries);
            child = vars->child;
            if (child != 0 && *(s16 *)(child + 0xAA) == 0xAB7)
                DeleteMoby(child);
            *(VecQuad *)v = 0;
            v[2] = 0.75f;
            matrix_mul_vec3(v, v, self->rot_rows);
            FastVecAdd(v, v, self->position);
            SpawnExplosion_pal(v, 0, 5, 5, 5, 0, 0, 0, 0.5f, 20.0f, 1, 0, 0, 0);




            vec_scale_to_length(w, vars->unk_E0, 0.060000002f);
            part_spawn_masked_debris_pal(self, 0x3F8, w, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);

            SetDeathBits_pal(self, 0, 3);
            DeleteMoby(self);
            return;
        }
        if (flags & 2) {
            if (vars->unk_258 == 1 || vars->unk_25C == 1) {
                moby_set_state(self, 0xC, 4);
                if (self->next_seq != 0xB)
                    anim_start_blended_pal(self, 0xB, 0, 0x8);
            } else {
                moby_set_state(self, 9, 3);
                if (self->next_seq != 7)
                    anim_start_blended_pal(self, 7, 0, 0x8);
                vars->unk_270 = (math_random_int_range(580, 600) * 5 + 2) / 6;
            }
            if (vars->unk_294 != 1)
                vars->unk_294 = 1;
        }
        if (vars->unk_2EC != 0)
            coll_sweep_from_object(self, self->position, 0x10000, 0, 1, 0, 0.9f, 0.1f, 1.0f);
        break;
    }
    case 6:
        moby_dispatch_action_by_kind(self, (char *)vars + 0x60);
        if ((self->anim_flags & MOBY_ANIM_ENDED) || self->position[2] < 100.0f) {
            group_destroy_attached_parts(self, &vars->entries);
            part_spawn_explosion_with_sparks_pal(self, self->position, 0.5f, 13.0f, -1);
            SetDeathBits_pal(self, 0, 3);
            DeleteMoby(self);
            return;
        }
        v[0] = 0.0f;
        v[1] = -0.4f;
        v[2] = 0.0f;
        FastVecAdd(self->position, self->position, v);
        break;
    }

    switch (self->state) {
    case 1:
        if (vars->unk_2F0 != 0)
            moby_step_at_own_position_pal(self);
        break;
    case 2: {
        int anim;
        fast_dec_word_timer(&vars->timer);
        anim = self->next_seq;
        if (anim != 8 && anim != 2 && anim != 4 && anim != 8)
            anim_start_blended_pal(self, 8, 0, 0xC);
        if (vars->timer > 17)
            ApproachValue((char *)vars + 0x214, 0.060000002f, 0.0012f);
        else
            ApproachValue((char *)vars + 0x214, 0.0f, 0.0012f);
        anim = self->next_seq;
        if (anim == 8) {
            if (vars->timer == 0) {
                anim_start_blended_pal(self, 4, 0, 0xA);
                if (math_random_int_below(3) == 1 && self->next_seq != 2)
                    anim_start_blended_pal(self, 2, 0, 0xA);
            }
            moby_wander_around_home_point_pal(self, (char *)vars + 0x200, 0.35f, 0.25f);
        } else if (anim == 2 || anim == 4) {
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                vars->timer = math_random_int_range(100, 583);
                if (self->next_seq != 8)
                    anim_start_blended_pal(self, 8, 0, 0xA);
            }
        }
        break;
    }
    case 3:
        moby_scale_owner_words_by_angles(self, (char *)vars + 0x298, (char *)vars + 0x29C, 0.06981318f, 0.062831864f, 0.015707966f);
        break;
    case 5: {
        VoicePoolRow *slot = VOICE_ROW(vars->sound);
        float height;
        float y;
        if ((char *)slot->voice.moby != self || slot->voice.state == VOICE_FREE)
            vars->sound = PlayMobySound(0xB, 4, self);
        vars->unk_2BC += 1;
        moby_turn_toward_position(self, vars->target, (char *)vars + 0x28C, 0.001f, 0.01f, 0.1f);
        math_spring_float_to_goal(&self->rot[1], 0.0f, (char *)vars + 0x290, 0.020000001f, 0.0f, 0.080000006f);
        math_spring_float_to_goal(self->rot, 0.0f, (char *)vars + 0x290, 0.020000001f, 0.0f, 0.080000006f);
        height = coll_probe_ground_height_below(self->position, 0, 0.5f);
        y = self->position[2];
        if (y - height > 0.05f) {
            self->position[2] = y - height * 0.00025f;
        } else {
            int index = vars->sound;
            if (index != -1) {
                VoicePoolRow *other = VOICE_ROW(index);
                if ((char *)other->voice.moby == self && other->voice.state != VOICE_FREE)
                    snd_stop_voice(index);
            }
            vars->sound = -1;
            moby_set_state(self, 8, -1);
            if (self->next_seq != 0xF)
                anim_start_blended_pal(self, 0xF, 0, 2);
        }
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(self, 4, -1);
            if (self->next_seq != 0x1A)
                anim_start_blended_pal(self, 0x1A, 0, 0xC);
        }
        break;
    }
    case 4: {
        float height;
        float above;
        vars->unk_2BC += 1;
        moby_turn_toward_position(self, vars->target, (char *)vars + 0x28C, 0.001f, 0.01f, 0.1f);
        math_spring_float_to_goal(&self->rot[1], 0.0f, (char *)vars + 0x290, 0.020000001f, 0.0f, 0.080000006f);
        math_spring_float_to_goal(self->rot, 0.0f, (char *)vars + 0x290, 0.020000001f, 0.0f, 0.080000006f);
        height = coll_probe_ground_height_below(self->position, 0, 0.5f);
        above = self->position[2] - height;
        height -= 3.0f;
        if (above > 0.05f) {
            math_step_value_toward_target(&self->position[2], (char *)vars + 0x280, height, 0.020000001f, 0.19600002f, 0.20000002f);
        } else {
            int index = vars->sound;
            char *child;
            if (index != -1) {
                VoicePoolRow *slot = VOICE_ROW(index);
                if ((char *)slot->voice.moby == self && slot->voice.state != VOICE_FREE)
                    snd_stop_voice(index);
            }
            vars->sound = -1;
            STUB_printf(g_str_robot_debug, vars->unk_2BC);
            moby_set_state(self, 8, -1);
            if (self->next_seq != 0xF)
                anim_start_blended_pal(self, 0xF, 0, 2);
            self->collision = self->pclass->collision;
            child = vars->child;
            if (*(s16 *)(child + 0xAA) == 0xAB7)
                DeleteMoby(child);
            vars->unk_30 = 0.5f;
            self->flags |= MOBY_IS_TARGET;
        }
        break;
    }
    case 6:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(self, 7, -1);
            if (self->next_seq != 0xE)
                anim_start_blended_pal(self, 0xE, 0, 0xC);
        }
        break;
    case 7: {
        float height;
        float above;
        math_spring_float_to_goal(&self->rot[1], 0.0f, (char *)vars + 0x290, 0.020000001f, 0.0f, 0.080000006f);
        euler_rotation_basis(self->rot_rows, self->rot);
        moby_turn_toward_position(self, vars->target, (char *)vars + 0x28C, 0.001f, 0.01f, 0.1f);
        height = coll_probe_ground_height_below(self->position, 0, 0.5f);
        above = self->position[2] - height;
        height -= 3.0f;
        if (above > 0.05f) {
            math_step_value_toward_target(&self->position[2], (char *)vars + 0x280, height, 0.030000001f, 0.19600002f, 0.3f);
        } else {
            moby_set_state(self, 8, -1);
            if (self->next_seq != 0xF)
                anim_start_blended_pal(self, 0xF, 0, 2);
        }
        break;
    }
    case 8:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(self, 0xC, 4);
            if (self->next_seq != 8)
                anim_start_blended_pal(self, 8, 0, 0xC);
            self->collision = self->pclass->collision;
            self->position[2] = coll_probe_ground_height_below(self->position, 0, 0.5f);
        }
        break;
    case 9: {
        u8 anim;
        fast_dec_word_timer(&vars->timer);
        anim = self->next_seq;
        if (anim != 0xB && anim != 6 && anim != 7 && anim != 0xB)
            anim_start_blended_pal(self, 0xB, 0, 0xC);
        if (vars->timer > 17)
            ApproachValue((char *)vars + 0x214, 0.120000005f, 0.0024f);
        else
            ApproachValue((char *)vars + 0x214, 0.0f, 0.0024f);
        if (self->next_seq == 0xB) {
            if (vars->timer == 0) {
                anim_start_blended_pal(self, 6, 0, 0xA);
                if (math_random_int_below(3) == 1 && self->next_seq != 7)
                    anim_start_blended_pal(self, 7, 0, 0xA);
            }
            moby_wander_around_home_point_pal(self, (char *)vars + 0x200, 0.35f, 0.25f);
        } else if (self->next_seq == 6 || self->next_seq == 7) {
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                vars->timer = math_random_int_range(100, 167);
                if (self->next_seq != 0xB)
                    anim_start_blended_pal(self, 0xB, 0, 0xA);
            }
        }
        break;
    }
    case 10:
        qcopy(v, vars->unk_300);
        v[2] -= 3.0f;
        FastVecSub(w, v, self->position);
        self->rot[2] = fast_arc_tan(w[0], w[1]);
        self->rot[1] = fast_arc_tan(vec_length_xy(w), w[2]);
        euler_rotation_basis(self->rot_rows, self->rot);
        vec_spring_to_target(self->position, v, (char *)vars + 0x280, 0.020000001f, 0.0f, 0.40000004f);
        if (fast_vec_dist(self->position, v) < 0.4f) {
            if (self->next_seq != 0xE)
                anim_start_blended_pal(self, 0xE, 0, 0x8);
            moby_set_state(self, 7, -1);
        }
        break;
    case 11:
        moby_step_at_own_position_pal(self);
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(self, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
            moby_set_state(self, 0xC, -1);
            if (self->next_seq != 0xB)
                anim_start_blended_pal(self, 0xB, 0, 0xC);
        }
        break;
    case 12:
        if (vars->unk_2F8 != -1) {
            if (path_follow_nodes_pal(self, g_path_table[vars->unk_2F8]) != 0
                || vec_distance_xy(self->position, ((char *)vars->target) + 0x10) <= 3.4f)
                vars->unk_2F8 = -1;
        } else if (vec_distance_xy(self->position, ((char *)vars->target) + 0x10) < 2.8f
                   && FastDiffRots(self->rot[2],
                                    fast_arc_tan(vars->unk_230 - self->position[0],
                                                  vars->unk_234 - self->position[1])) < 0.20943953f) {
            moby_set_state(self, 0xD, -1);
            if (self->next_seq != 0x1B)
                anim_start_blended_pal(self, 0x1B, 0, 5);
            if (math_random_int_below(2) == 1) {
                if (self->next_seq != 0x10)
                    anim_start_blended_pal(self, 0x10, 0, 5);
            }
            vars->unk_2B0 = 0;
        } else if (vec_distance_xy(self->position, ((char *)vars->target) + 0x10) > 2.8f) {
            moby_turn_toward_target_and_step_pal(self, &vars->unk_230, vars->unk_284);
        } else {
            char *target = vars->target;
            moby_step_controller_pal(self, self->position,
                          fast_arc_tan(*(float *)(target + 0x10) - self->position[0],
                                        *(float *)(target + 0x14) - self->position[1]));
        }
        if (vec_distance_xy(self->position, ((char *)vars->target) + 0x10) > 5.0f && self->seq == 8) {
            if (self->next_seq != 0xB)
                anim_start_blended_pal(self, 0xB, 0, 3);
            moby_set_controller_speed_limits(self, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
        }
        break;
    case 13: {
        float frame;
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            vars->unk_2E8 = 8.0f;
            if (g_hero.damage_source_moby == self) {
                moby_set_state(self, 0xE, -1);
                if (self->next_seq != 0x11)
                    anim_start_blended_pal(self, 0x11, 0, 6);
            } else if (vec_distance_xy(self->position, ((char *)vars->target) + 0x10) > 4.0f) {
                moby_set_controller_speed_limits(self, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
                moby_set_state(self, 0xC, -1);
                if (self->next_seq != 0xB)
                    anim_start_blended_pal(self, 0xB, 0, 0x8);
            } else {
                moby_set_controller_speed_limits(self, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
                moby_set_state(self, 0xC, -1);
                if (self->next_seq != 8)
                    anim_start_blended_pal(self, 8, 0, 0x8);
            }
        }
        moby_step_at_own_position_pal(self);
        frame = moby_get_anim_value(self);
        if (self->seq == 0x1B || self->seq == 0x10) {
            if (frame >= 19.0f && frame <= 25.0f) {
                coll_test_hit_at_bone(self, 0, 0.35f, vars->unk_2CC, 1, 1.0f, 0, 1, 0);
                coll_test_hit_at_bone(self, 1, 0.15f, vars->unk_2CC, 1, 1.0f, 0, 1, 0);
                coll_test_hit_at_bone(self, 2, 0.15f, vars->unk_2CC, 1, 1.0f, 0, 1, 0);
                coll_test_hit_at_bone(self, 9, 0.35f, vars->unk_2CC, 1, 1.0f, 0, 1, 0);
            }
        }
        if ((self->seq == 0x1B || self->seq == 0x10) && frame >= 17.0f && frame <= 25.0f) {
            gfx_add_draw_callback_first(robot_draw_trails, self);
            enemy_record_position_trail(self);
            vars->unk_2E8 = 25.0f;
        }
        break;
    }
    case 14: {
        float frame;
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(self->position, ((char *)vars->target) + 0x10) > 4.0f) {
                moby_set_controller_speed_limits(self, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
                moby_set_state(self, 0xC, -1);
                if (self->next_seq != 0xB)
                    anim_start_blended_pal(self, 0xB, 0, 0x8);
            } else {
                moby_set_controller_speed_limits(self, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
                moby_set_state(self, 0xC, -1);
                if (self->next_seq != 8)
                    anim_start_blended_pal(self, 8, 0, 0x8);
            }
        }
        moby_step_at_own_position_pal(self);
        frame = moby_get_anim_value(self);
        if (self->seq == 0x11 && (frame <= 5.0f || (frame >= 12.0f && frame <= 15.0f)))
            vars->unk_2C4 = 1;
        else
            vars->unk_2C4 = 0;
        break;
    }
    }
    group_enemy_update_turn_joints_pal(self);
}
