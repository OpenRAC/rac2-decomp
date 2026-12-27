#include "enums/text_id_pal.h"
#include "names.h"
/* brawler_legs_update_pal, the PAL copy of brawler_legs_update: the same C at 50 Hz. Most animation
 * blend times are rescaled (10 to 8, 15 to 12), the attack timer takes ((s32)(x) * 5 + 2) / 6, and
 * the rates and launch arguments have their PAL values. Animation numbers do not change.
 * PROXY is pointer arithmetic on an array of 0x100-byte actors: a field access expands with
 * the shift first in the addu, a direct argument keeps the global first.
 * g_zero_vector_l02 goes through the assembler's address macro (MACRO_ADDR). Its unsplit la is
 * one insn shorter in flow, so the launch-vector pseudo outranks state for $s2 in global-alloc.
 * SpawnExplosion_pal and part_spawn_masked_debris_pal use integer/FP interleavings: each register bank, stack
 * argument and return contract is that of their definitions, and the declared order sets the
 * argument setup order (see AGENTS.md).
 */
#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "pvars/brawler_legs.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "structs/camera.h"
#include "enums/skill_point.h"

typedef struct {
    u8 pad000[0x30];
    float x30;
    u8 pad034[0x48];
    float x7C;
    u8 pad080[0x70];
    VecQuad xF0;
    u8 pad100[0xF2];
    u8 x1F2;
    u8 pad1F3[0x1D];
    float scale[3];
    u8 pad21C[0x14];
    float home[4];
    Moby *target;
    int proxy;
    u8 pad248[4];
    float x24C;
    u8 pad250[0x10];
    Moby *launcher;
    Moby *child;
    u8 pad268[4];
    int sound;
    u8 pad270[0x10];
    short x280;
    u8 pad282[6];
    short timer;
    short saved_mode;
    short saved_anim;
    u8 saved_phase;
    u8 pad28F;
    short forced;
    short x292;
} SentryState;
extern CameraSystem g_camera_l02;
extern int g_scene_trigger_flag_l02;
extern u8 g_skill_points[] MACRO_ADDR;
extern Moby *g_moby_pool_start_l02;
extern float g_brawler_target_position[4] __attribute__((sda));
extern float g_brawler_home_position[4] __attribute__((sda));
extern Vec4 g_zero_vector_l02 MACRO_ADDR;
extern void anim_start_blended_pal(Moby *, int, int, int);
extern void arena_set_current_boss(Moby *, Moby *);
extern void moby_set_anim_type_three_pal(void *, int, int);
extern void msg_box_show_short_text_id_pal(int, int);
extern void walker_boss_update_damage_pal(Moby *);
extern float *arena_get_camera_point(Moby *);
extern void boss_rebuild_joint_widgets(Moby *);
extern void brawler_clear_damage_stage_latch(Moby *);
extern void chainblade_advance_health_phase(Moby *);
extern void moby_switch_to_state_seven(Moby *);
extern int brawler_is_health_below_stage(Moby *);
extern void boss_spawn_joint_sparks_pal(Moby *);
extern char *part_spawn_flying_fragment_pal(Moby *, int, void *, void *, int, int, void *, void *, void *, float);
extern void part_spawn_green_glitter_pal(Moby *, void *);
extern void *SpawnExplosion_pal(void *, int, int, float, int, int, int, int, int, float, int, int, int, void *);
extern void part_spawn_masked_debris_pal(Moby *, int, float *, float, float, float, float, unsigned char);
extern void brawler_switch_off_actor(Moby *);
extern void turret_update_linked_object(Moby *);

/* Drive this actor's emergence, movement, attacks and destruction. */
void brawler_legs_update_pal(Moby *self)
{
    SentryState *state;
    VoicePoolRow *slot;
    Moby *child;
    float target[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float curve[4] __attribute__((aligned(16)));
    float distance, yaw, frame, facing, value;
    short damageKind;
    int sound;

    walker_boss_update_damage_pal(self);
    state = self->pvars;
    *(VecQuad *)target = 0;
    if (state->target) {
        qcopy(target, state->target->position);
    }
    distance = vec_distance_xy(self->position, target);
    yaw = fast_arc_tan(target[0] - self->position[0], target[1] - self->position[1]);
    frame = moby_get_anim_value(self);
    damageKind = MOBY_CLASS_RATCHET;
    if (g_hero.damage_source_moby) {
        damageKind = g_hero.damage_source_moby->oclass;
    }
    if (g_hero.state.control_mode == HERO_MODE_HURT || g_hero.damage_source_moby == self || damageKind == MOBY_CLASS_BEAM_ENDPOINT_AND_PARTICLES) {
        state->forced = 1;
    }
    switch (self->state) {
    case 0:
    case 1:
        break;
    case 2:
        state->forced = 0;
        if (moby_enters_state(self)) {
            self->command = 0;
            self->state_time = 0;
            anim_start_blended_pal(self, 0, 0, 3);
            if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq) {
                anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 0, 0, 8);
                break;
            }
            break;
        }
        if (self->command == 0 && self->state_time > 50) {
            self->command = 1;
            if (self->next_seq != 3) {
                anim_start_blended_pal(self, 3, 0, 8);
            }
            if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 6) {
                anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 6, 0, 8);
            }
            self->position[2] = coll_probe_ground_height_below(self->position, 0, 10.0f);
            FastVecSub(direction, arena_get_camera_point(self->parent), self->position);
            direction[2] = 0.0f;
            vec_scale_to_length(direction, direction, 30.0f);
            FastVecAdd(direction, direction, self->position);
            direction[2] = arena_get_camera_point(self->parent)[2];
            moby_aim_move_record_at_target(self, direction, PAL_SPEED(PER_SEC(20)), state->x7C);
            break;
        }
        else if (self->command == 1 && (self->anim_flags & MOBY_ANIM_ENDED)) {
            self->command = 2;
            if (self->next_seq != 4) {
                anim_start_blended_pal(self, 4, 0, 6);
            }
            if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 7) {
                anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 7, 0, 8);
                break;
            }
            break;
        }
        else if (self->command == 2 && self->position[2] < arena_get_camera_point(self->parent)[2] + 0.05f) {
            vec_clear_128(&state->xF0);
            self->command = 3;
            state->x292 = 0;
            if (self->next_seq != 5) {
                anim_start_blended_pal(self, 5, 3, 2);
            }
            if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 8) {
                anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 8, 0, 8);
            }
            boss_rebuild_joint_widgets(self);
            break;
        }
        else if (self->command == 3) {
            value = moby_get_anim_value(self);
            if (value > 2.0f && !state->x292) {
                state->x292 = 1;
                PlayMobySound(0, 0, self);
            }
            if (self->anim_flags & MOBY_ANIM_ENDED) {
                g_camera_l02.shake[0].amplitude = 0.35f;
                g_camera_l02.shake[0].frames = PAL_FRAMES(25);
                g_camera_l02.shake[0].frames_max = 0;
                vec_clear_128(&state->xF0);
                if (self->next_seq) {
                    anim_start_blended_pal(self, 0, 0, 0);
                }
                if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq) {
                    anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 0, 0, 0);
                }
                moby_set_state(self, 5, 1);
                state->timer = PAL_FRAMES(FloatToInt(math_random_float_range(600.0f, 1200.0f)));
            }
        }
        break;
    case 3:
        if (moby_enters_state(self)) {
            self->command = 0;
            qcopy(state->home, g_brawler_home_position);
            if (self->next_seq != 1) {
                anim_start_blended_pal(self, 1, 0, 8);
            }
            brawler_clear_damage_stage_latch(self);
            chainblade_advance_health_phase(state->child);
            arena_set_current_boss(self->parent, state->child);
            vec_clear_128(&state->xF0);
            self->state_time = 0;
            break;
        }
        if (self->command == 0) {
            value = vec_distance_xy(self->position, state->home);
            if (value < 0.01f) {
                self->command = 1;
                if (self->next_seq != 3) {
                    anim_start_blended_pal(self, 3, 0, 8);
                }
                if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 6) {
                    anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 6, 0, 8);
                }
                vec_clear_128(&state->xF0);
                moby_aim_move_record_at_target(self, g_brawler_target_position, PAL_SPEED(PER_SEC(20)), state->x7C);
                break;
            }
        }
        if (self->command == 1 && (self->anim_flags & MOBY_ANIM_ENDED)) {
            self->command = 2;
            self->state_time = 0;
            if (self->next_seq != 4) {
                anim_start_blended_pal(self, 4, 0, 8);
            }
            if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 7) {
                anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 7, 0, 8);
                break;
            }
        } else if (self->command == 2) {
            value = fast_vec_dist(self->position, g_brawler_target_position);
            if (!(value < 1.0f) && self->state_time < 251) {
                break;
            }
            self->command = 3;
            if (self->next_seq != 5) {
                anim_start_blended_pal(self, 5, 0, 8);
            }
            if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 8) {
                anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 8, 0, 8);
                break;
            }
        } else if (self->command == 3 && (self->anim_flags & MOBY_ANIM_ENDED)) {
            moby_set_state(self, 4, -1);
        }
        break;
    case 4:
        if (moby_enters_state(self)) {
            if (self->next_seq) {
                anim_start_blended_pal(self, 0, 0, 8);
            }
            if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq) {
                anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 0, 0, 8);
            }
        }
        vec_step_toward_target_limited(self->position, g_brawler_target_position, PAL_SPEED(PER_SEC(10)));
        if (state->x280 == 1 && vec_distance_xy(self->position, g_brawler_target_position) < 0.001f) {
            moby_set_state(self, 2, 1);
        }
        break;
    case 5:
        if (moby_enters_state(self)) {
            if (self->next_seq != 1) {
                anim_start_blended_pal(self, 1, 0, 12);
            }
            if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 1) {
                anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 1, 0, 8);
            }
            self->command = 1;
        }
        facing = FastDiffRots(yaw, self->rot[2]);
        if (self->command == 1 && facing > DEG(45)) {
            self->command = 2;
            if (self->next_seq != 2) {
                anim_start_blended_pal(self, 2, 0, 12);
            }
            if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 3) {
                anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 3, 0, 8);
            }
        }
        if (self->command == 2 && facing < DEG(10)) {
            self->command = 1;
            if (self->next_seq != 1) {
                anim_start_blended_pal(self, 1, 0, 12);
            }
            if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 1) {
                anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 1, 0, 8);
            }
        }
        if (self->command == 1 && distance < 10.0f) {
            self->command = 0;
            if (self->next_seq) {
                anim_start_blended_pal(self, 0, 0, 12);
            }
        }
        if (self->command == 0 && distance > 20.0f) {
            self->command = 1;
            if (self->next_seq != 1) {
                anim_start_blended_pal(self, 1, 0, 8);
            }
        }
        if (g_hero.damage_source_moby) {
            moby_switch_to_state_seven(self);
        }
        if (FastDecTimer(&state->timer)) {
            state->timer = PAL_FRAMES(FloatToInt(math_random_float_range(600.0f, 1200.0f)));
            moby_set_state(self, 6, -1);
        }
        if (brawler_is_health_below_stage(self)) {
            moby_set_state(self, 3, 0);
        }
        break;
    case 6:
        if (moby_enters_state(self)) {
            if (self->seq == 7) {
                self->command = 1;
                if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 10) {
                    anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 10, 0, 8);
                }
            } else if (self->seq == 6) {
                self->command = 0;
                self->flags &= ~MOBY_IS_TARGET;
            } else {
                if (self->next_seq != 6) {
                    anim_start_blended_pal(self, 6, 0, 0);
                }
                if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 9) {
                    anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 9, 0, 8);
                }
                self->command = 0;
                self->flags &= ~MOBY_IS_TARGET;
            }
        } else if (self->command == 0 && frame > 28.0f) {
            if (self->next_seq != 7) {
                anim_start_blended_pal(self, 7, 0, 0);
            }
            if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 10) {
                anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 10, 0, 8);
            }
            self->command = 1;
            state->x30 = 1.5f;
            self->flags |= MOBY_IS_TARGET;
            if (!snd_is_voice_playing_for_owner(self, state->sound)) {
                state->sound = PlayMobySound(6, 4, self);
            }
        } else if (self->command == 1) {
            self->ray_collision = 1;
            if (FastDecTimer(&state->timer) || brawler_is_health_below_stage(self)) {
                if (self->next_seq != 8) {
                    anim_start_blended_pal(self, 8, 0, 0);
                }
                if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 11) {
                    anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 11, 0, 8);
                }
                self->command = 2;
                self->flags &= ~MOBY_IS_TARGET;
            }
        }
        if (self->command == 1 && g_hero.damage_source_moby) {
            moby_switch_to_state_seven(self);
            break;
        }
        if (self->command == 2 && frame > 45.0f) {
            state->x30 = 11.0f;
            self->ray_collision = 0;
            self->flags |= MOBY_IS_TARGET;
            state->timer = PAL_FRAMES(FloatToInt(math_random_float_range(600.0f, 1200.0f)));
            moby_set_state(self, 5, -1);
            sound = state->sound;
            if (sound != -1) {
                slot = VOICE_ROW(sound);
                if (slot->voice.moby == self && slot->voice.state) {
                    snd_stop_voice(sound);
                }
            }
            state->sound = -1;
        }
        break;
    case 7:
        if (moby_enters_state(self)) {
            if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 7) {
                anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 7, 0, 12);
            }
            state->x24C += PAL_ACCEL(0.1939255f);
            self->state_time = 0;
        } else if (self->state_time >= 181) {
            moby_set_state(self, 6, -1);
        }
        break;
    case 8:
        if (moby_enters_state(self)) {
            if (self->next_seq != 8) {
                anim_start_blended_pal(self, 8, 0, 17);
            }
            if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 9) {
                anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 9, 0, 12);
            }
            state->x24C += PAL_ACCEL(0.1939255f);
        } else if (frame > 45.0f) {
            moby_set_state(self, state->saved_mode, -1);
        }
        break;
    case 9:
        if (moby_enters_state(self)) {
            if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 12) {
                anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 12, 0, 12);
            }
        }
        boss_spawn_joint_sparks_pal(self);
        if (!((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->anim_flags & 2)) {
            break;
        }
        self->state = state->saved_mode;
        self->command = state->saved_phase;
        if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != state->saved_anim) {
            anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), state->saved_anim, 0, 12);
        }
        break;
    case 10:
        if (moby_enters_state(self)) {
            sound = state->sound;
            if (sound != -1) {
                slot = VOICE_ROW(sound);
                if (slot->voice.moby == self && slot->voice.state) {
                    snd_stop_voice(sound);
                }
            }
            state->sound = -1;
            if (self->seq == 7) {
                self->command = 1;
                if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 13) {
                    anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 13, 0, 12);
                }
                break;
            }
            else {
                self->command = 0;
                if (self->seq != 6 && self->next_seq != 9) {
                    anim_start_blended_pal(self, 9, 0, 12);
                }
            }
            if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 13) {
                anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 13, 0, 12);
            }
            break;
        }
        if (self->command == 0 && (self->anim_flags & MOBY_ANIM_ENDED)) {
            self->command = 1;
            if ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->next_seq != 13) {
                anim_start_blended_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 13, 0, 12);
            }
            if (self->next_seq != 7) {
                anim_start_blended_pal(self, 7, 0, 8);
                break;
            }
        } else if (self->command == 1 && ((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->anim_flags & 2)) {
            moby_set_state(self, 11, -1);
        }
        break;
    case 11:
        if (moby_enters_state(self)) {
            if (!state->forced && !g_skill_points[SKILL_POINT_2B_OR_NOT_2B_HIT]) {
                g_skill_points[SKILL_POINT_2B_OR_NOT_2B_HIT] = 1;
                snd_play_from_global_bank(1, 0, 0);
                msg_box_show_short_text_id_pal(TEXT_YOU_GOT_A_SKILL_POINT, -1);
                g_scene_trigger_flag_l02 = 1;
            }
            self->anim_speed = 0.0f;
            (g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->anim_speed = 0.0f;
            self->state_time = 0;
            FastVecSub(direction, g_camera_l02.pos, (g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->position);
            vec_scale_to_length(direction, direction, math_random_float_range(PAL_SPEED(PER_SEC(5)), PAL_SPEED(PER_SEC(7))));
            direction[2] += PAL_SPEED(PER_SEC(4));
            if (((BrawlerLegsVars *)self->pvars)->top) {
                part_spawn_flying_fragment_pal(((BrawlerLegsVars *)self->pvars)->top, 0xA4C, ((BrawlerLegsVars *)self->pvars)->top->position, ((BrawlerLegsVars *)self->pvars)->top->rot, 250, 0, direction,
                        (float *)&g_zero_vector_l02, &g_zero_vector_l02, PAL_ACCEL(PER_SEC_SQ(5)));
                part_spawn_green_glitter_pal(self, &g_zero_vector_l02);
                DeleteMoby(((BrawlerLegsVars *)self->pvars)->top);
                ((BrawlerLegsVars *)self->pvars)->top = 0;
                snd_play_from_class_bank(5, 0, self, 0xA44);
            }
            moby_set_anim_type_three_pal(self, 0, -1);
            state->x1F2 = 1;
            state->scale[0] = state->scale[1] = state->scale[2] = 2.0f;
            self->flags &= ~MOBY_IS_TARGET;
        }
        value = IntToFloat(self->state_time) * -0.013333267f + 2.0f;
        if (value < 0.0f) {
            value = 0.0f;
        }
        state->scale[0] = state->scale[1] = state->scale[2] = value;
        if (self->state_time > 150) {
            self->anim_speed = 1.0f;
            (g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body)->anim_speed = 1.0f;
            SpawnExplosion_pal(self->position, 1, 25, 2.0f, 20, 30, 40, 45, 1, 20.0f, 0, 1, 0, 0);
            moby_transform_joint_to_world(self, 2, direction);
            SpawnExplosion_pal(self->position, 0, 10, 0.7f, 5, 10, 5, 20, 1, 20.0f, 0, 0, 0, 0);
            moby_transform_joint_to_world(self, 6, direction);
            SpawnExplosion_pal(self->position, 0, 0, 0.7f, 10, 20, 15, 45, 1, 20.0f, 0, 0, 0, 0);
            moby_transform_joint_to_world(self, 4, direction);
            SpawnExplosion_pal(self->position, 0, 20, 0.7f, 0, 15, 10, 30, 1, 20.0f, 0, 0, 0, 0);
            moby_transform_joint_to_world(self, 8, direction);
            SpawnExplosion_pal(self->position, 0, 5, 0.7f, 15, 5, 25, 25, 1, 20.0f, 0, 0, 0, 0);
            vec_random_direction(curve, PAL_ACCEL(PER_SEC(5)), PAL_ACCEL(PER_SEC(10)));
            part_spawn_masked_debris_pal(self, 0xFFF, curve, 3.0f, 6.0f, 3.0f, 6.0f, 255);
            vec_random_direction(curve, PAL_SPEED(PER_SEC(8)), PAL_SPEED(PER_SEC(16)));
            part_spawn_masked_debris_pal((g_moby_pool_start_l02 + ((BrawlerLegsVars *)self->pvars)->body), 0x1F, curve, 3.0f, 6.0f, 3.0f, 6.0f, 255);
            snd_play_from_class_bank(5, 0, self, 0xA44);
            brawler_switch_off_actor(self);
            state->scale[0] = state->scale[1] = state->scale[2] = 1.0f;
            state->x1F2 = 0;
            child = state->child;
            if (child && child->state != MOBY_FREE && child->state != MOBY_DELETED && child->state > 2) {
                chainblade_advance_health_phase(child);
                arena_set_current_boss(self->parent, state->child);
            }
        }
        break;
    }
    turret_update_linked_object(self);
}
