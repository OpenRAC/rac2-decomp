#include "names.h"
/* func_PAL_L00_003D9580, the PAL copy of func_L00_003D54B0 (4,496 bytes): the same C, with the 50 Hz values.
 * Timers and blend counts scale by 5/6 (4 to 3, 10 to 8, 15 to 12, and func_002A7820's result written out),
 * and speeds by 6/5. The equal blend counts are why more arm tails cross-jump here than in the USA body.
 */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FlyingL00L00EnemyUpdateVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x2];
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x1FC];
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
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ u8 pad_29C[0x4];
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ u8 pad_2A4[0x8];
    /* 0x2AC */ void *child;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ u8 pad_2B4[0x8];
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ s32 sound;
    /* 0x2C4 */ u8 pad_2C4[0xBC];
    /* 0x380 */ f32 unk_380[4];
} FlyingL00L00EnemyUpdateVars;


extern int g_game_l00_mode MACRO_ADDR;
extern SoundVoices g_sound_state;
extern char g_default_vector[] __attribute__((sda));
extern char g_str_flying_enemy_debug[];

extern int robot_init_check_health_pal(char *);
extern void DeleteMoby(void *);
extern int flag_set_second_pending(char *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern float math_fabs(float);
extern void moby_set_state(char *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern int math_random_int_range(int, int);
extern float vec_distance_xy(void *, void *);
extern void *moby_get_hit(void *, u32, s32);
extern int moby_dispatch_action_by_kind(char *, char *);
extern int PlayMobySound(int, int, char *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void robot_spawn_death_debris_pal(void *);
extern void SetDeathBits_pal(char *, int, int);
extern int moby_step_at_own_position_pal(char *);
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
extern float FastDiffRots(float, float);
extern int moby_turn_toward_target_and_step_pal(char *, void *, float);
extern int moby_step_controller_pal(char *, void *, float);
extern void part_spawn_joint_hit_effects_pal(float, char *, void *, int);
extern void gfx_register_overlay_draw_callback(void (*)(char *), char *);
extern void robot_draw_joint_flash(char *);
extern void robot_update_timers_limbs_pal(char *);
extern void robot_draw_glow_effects(char *);

/* Per-frame update of a flying enemy. It idles, hovers and chases the player, takes hits, and crashes and explodes when its health runs out (PAL: 50 Hz timings). */
void flying_l00_l00_enemy_update_pal(Moby *self)
{
    float point[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    FlyingL00L00EnemyUpdateVars *vars = self->pvars;

    if (robot_init_check_health_pal(self) != 0) {
        DeleteMoby(self);
        return;
    }

    if (g_game_l00_mode == 2) {
        self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        self->flags &= ~MOBY_IS_TARGET;
        self->collision = 0;
        return;
    }

    self->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
    self->flags |= MOBY_IS_TARGET;
    self->collision = self->pclass->collision;

    switch (self->behavior) {
    case 0:
        if (flag_set_second_pending(self) != 0)
            moby_set_controller_speed_limits(self, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
        if (vars->unk_258 == 1 && vars->unk_294 != 0
            && math_fabs(self->position[2] - vars->unk_238) < 2.0f && g_game_l00_mode != 2) {
            moby_set_state(self, 0xB, 4);
            if (self->next_seq != 1)
                anim_start_blended_pal(self, 1, 0, 3);
            if (vars->unk_288 != -1) {
                moby_set_state(self, 0xA, 1);
                if (self->next_seq != 0x1A)
                    anim_start_blended_pal(self, 0x1A, 0, 3);
            }
        } else if (vars->unk_276 != 0) {
            moby_set_state(self, 9, 3);
            vars->unk_276 = 0;
            if (vars->unk_270 < 250)
                vars->unk_270 = (((int)(math_random_int_range(480, 600)) * 5 + 2) / 6);
        }
        break;
    case 2: {
        char *hit;
        if (flag_set_second_pending(self) != 0)
            moby_set_controller_speed_limits(self, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
        if (vars->unk_258 == 1 && vars->unk_294 != 0 && vars->unk_2B0 == 0) {
            moby_set_state(self, 5, -1);
            if (self->next_seq != 0x19)
                anim_start_blended_pal(self, 0x19, 0, 3);
            vars->unk_2B0 = 1;
        } else if (vars->unk_276 != 0 && vars->unk_294 != 0 && vars->unk_2B0 == 0) {
            vars->unk_276 = 0;
            moby_set_state(self, 5, -1);
            if (self->next_seq != 0x19)
                anim_start_blended_pal(self, 0x19, 0, 3);
            vars->unk_2B0 = 1;
        }
        hit = moby_get_hit(vars->child, 0x10000, 0);
        if (hit != 0 && vars->unk_26 <= 0) {
            vars->unk_20 -= *(float *)(hit + 0x2C);
            *(u8 *)(((char *)vars->child) + 0xA8) = 0xFF;
            vars->unk_26 = 0xc;
            if (vars->unk_2B0 == 0) {
                moby_set_state(self, 5, -1);
                if (self->next_seq != 0x19)
                    anim_start_blended_pal(self, 0x19, 0, 3);
                vars->unk_2B0 = 1;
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
        if ((vars->unk_258 == 1 || vars->unk_25C == 1) && vars->unk_294 != 0) {
            moby_set_state(self, 0xB, 4);
            if (self->next_seq != 1)
                anim_start_blended_pal(self, 1, 0, 3);
        } else if (vars->unk_270 == 0) {
            moby_set_state(self, 2, 0);
            if (self->next_seq != 3)
                anim_start_blended_pal(self, 3, 0, 0x8);
        }
        break;
    case 4:
        if (flag_set_second_pending(self) != 0)
            moby_set_controller_speed_limits(self, 0.0064000003f, 0.16000001f, 0.0016755164f, 0.12566373f);
        if (vars->unk_258 != 1 && vars->unk_25C != 1) {
            if (self->state != 5) if (self->state != 4) {
                moby_set_state(self, 9, 3);
                if (self->next_seq != 6)
                    anim_start_blended_pal(self, 6, 0, 0x8);
                vars->unk_270 = (((int)(math_random_int_range(580, 600)) * 5 + 2) / 6);
            }
        }
        break;
    case 5: {
        int flags = moby_dispatch_action_by_kind(self, (char *)vars + 0x60);
        int index = vars->sound;
        if (index != -1) {
            VoicePoolRow *slot = VOICE_ROW(index);
            if ((char *)slot->voice.moby == self && slot->voice.state != VOICE_FREE)
                snd_stop_voice(index);
        }
        vars->sound = -1;
        if ((flags & 1) || vars->unk_20 <= 0.0f) {
            char *child;
            PlayMobySound(0xC, 0, self);
            child = vars->child;
            if (child != 0 && *(s16 *)(child + 0xAA) == 0xAB7)
                DeleteMoby(child);
            *(VecQuad *)point = 0;
            point[2] = 0.75f;
            self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            self->flags &= ~MOBY_IS_TARGET;
            self->collision = 0;
            matrix_mul_vec3(point, point, self->rot_rows);
            FastVecAdd(point, point, self->position);
            SpawnExplosion_pal(point, 0, 5, 5, 5, 0, 0, 0, 0.5f, 20.0f, 1, 0, 0, 0);
            robot_spawn_death_debris_pal(self);
            SetDeathBits_pal(self, 0, 3);
            DeleteMoby(self);
            return;
        }
        if (flags & 2) {
            if (vars->unk_258 == 1 || vars->unk_25C == 1) {
                moby_set_state(self, 0xC, 4);
                if (self->next_seq != 0x1C)
                    anim_start_blended_pal(self, 0x1C, 0, 0x8);
            } else {
                moby_set_state(self, 9, 3);
                if (self->next_seq != 6)
                    anim_start_blended_pal(self, 6, 0, 0x8);
                vars->unk_270 = (((int)(math_random_int_range(580, 600)) * 5 + 2) / 6);
            }
        }
        break;
    }
    }

    switch (self->state) {
    case 1:
        if (vars->unk_2BC == 0)
            moby_step_at_own_position_pal(self);
        break;
    case 3:
        moby_scale_owner_words_by_angles(self, (char *)vars + 0x2A4, (char *)vars + 0x2A8, 0.06981318f, 0.062831864f, 0.015707966f);
        break;
    case 5: {
        VoicePoolRow *slot = VOICE_ROW(vars->sound);
        float height;
        float y;
        vars->unk_2A0 += 1;
        if ((char *)slot->voice.moby != self || slot->voice.state == VOICE_FREE)
            vars->sound = PlayMobySound(0xD, 4, self);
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
            if (self->next_seq != 0xE)
                anim_start_blended_pal(self, 0xE, 0, 2);
        }
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(self, 4, -1);
            if (self->next_seq != 0x1A)
                anim_start_blended_pal(self, 0x1A, 0, 0xc);
        }
        break;
    }
    case 4: {
        float height;
        float above;
        vars->unk_2A0 += 1;
        moby_turn_toward_position(self, vars->target, (char *)vars + 0x28C, 0.001f, 0.01f, 0.1f);
        math_spring_float_to_goal(&self->rot[1], 0.0f, (char *)vars + 0x290, 0.020000001f, 0.0f, 0.080000006f);
        math_spring_float_to_goal(self->rot, 0.0f, (char *)vars + 0x290, 0.020000001f, 0.0f, 0.080000006f);
        height = coll_probe_ground_height_below(self->position, 0, 0.5f);
        above = self->position[2] - height;
        height -= 3.0f;
        if (above > 0.05f) {
            math_step_value_toward_target(&self->position[2], (char *)vars + 0x280, height, 0.020000001f, 0.19600002f, 0.20000002f);
        } else {
            int index;
            char *child;
            STUB_printf(g_str_flying_enemy_debug, vars->unk_2A0);
            index = vars->sound;
            if (index != -1) {
                VoicePoolRow *slot = VOICE_ROW(index);
                if ((char *)slot->voice.moby == self && slot->voice.state != VOICE_FREE)
                    snd_stop_voice(index);
            }
            vars->sound = -1;
            moby_set_state(self, 8, -1);
            if (self->next_seq != 0xE)
                anim_start_blended_pal(self, 0xE, 0, 2);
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
            if (self->next_seq != 0xD)
                anim_start_blended_pal(self, 0xD, 0, 0xc);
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
            if (self->next_seq != 0xE)
                anim_start_blended_pal(self, 0xE, 0, 2);
        }
        break;
    }
    case 8:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(self, 0xC, 4);
            if (self->next_seq != 0x1C)
                anim_start_blended_pal(self, 0x1C, 0, 0xc);
            self->position[2] = coll_probe_ground_height_below(self->position, 0, 0.5f);
        }
        break;
    case 10:
        qcopy(point, vars->unk_380);
        point[2] -= 3.0f;
        FastVecSub(delta, point, self->position);
        self->rot[2] = fast_arc_tan(delta[0], delta[1]);
        self->rot[1] = fast_arc_tan(vec_length_xy(delta), delta[2]);
        euler_rotation_basis(self->rot_rows, self->rot);
        vec_spring_to_target(self->position, point, (char *)vars + 0x280, 0.020000001f, 0.0f, 0.40000004f);
        if (fast_vec_dist(self->position, point) < 0.4f) {
            if (self->next_seq != 0xD)
                anim_start_blended_pal(self, 0xD, 0, 0x8);
            moby_set_state(self, 7, -1);
        }
        break;
    case 11:
        moby_step_at_own_position_pal(self);
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(self, 0.0016000001f, 0.040000003f, 0.0016755164f, 0.12566373f);
            moby_set_state(self, 0xC, -1);
            if (self->next_seq != 0x1C)
                anim_start_blended_pal(self, 0x1C, 0, 0xc);
        }
        break;
    case 12:
        moby_set_controller_speed_limits(self, 0.0016000001f, 0.040000003f, 0.0016755164f, 0.12566373f);
        if (vec_distance_xy(self->position, ((char *)vars->target) + 0x10) < 2.8f
            && FastDiffRots(self->rot[2],
                             fast_arc_tan(vars->unk_230 - self->position[0],
                                           vars->unk_234 - self->position[1])) < 0.38397247f) {
        } else if (vec_distance_xy(self->position, ((char *)vars->target) + 0x10) > 2.8f) {
            moby_turn_toward_target_and_step_pal(self, &vars->unk_230, vars->unk_284);
        } else {
            char *target = vars->target;
            moby_step_controller_pal(self, self->position,
                          fast_arc_tan(*(float *)(target + 0x10) - self->position[0],
                                        *(float *)(target + 0x14) - self->position[1]));
        }
        if (self->seq == 0x1C)
            part_spawn_joint_hit_effects_pal(vars->unk_298, self, g_default_vector, 4);
        break;
    case 13: {
        char *target;
        if (self->seq == 0xF)
            gfx_register_overlay_draw_callback(robot_draw_joint_flash, self);
        target = vars->target;
        moby_step_controller_pal(self, self->position,
                      fast_arc_tan(*(float *)(target + 0x10) - self->position[0],
                                    *(float *)(target + 0x14) - self->position[1]));
        break;
    }
    case 14:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(self->position, ((char *)vars->target) + 0x10) > 4.0f) {
                moby_set_controller_speed_limits(self, 0.0064000003f, 0.16000001f, 0.0016755164f, 0.12566373f);
                moby_set_state(self, 0xC, -1);
                if (self->next_seq != 0x1C)
                    anim_start_blended_pal(self, 0x1C, 0, 0x8);
            } else {
                moby_set_controller_speed_limits(self, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
                moby_set_state(self, 0xC, -1);
                if (self->next_seq != 7)
                    anim_start_blended_pal(self, 7, 0, 0x8);
            }
        }
        break;
    }
    robot_update_timers_limbs_pal(self);
    gfx_register_overlay_draw_callback(robot_draw_glow_effects, self);
}
