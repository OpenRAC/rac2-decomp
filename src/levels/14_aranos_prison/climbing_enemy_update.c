#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ClimbingEnemyVars {
    /* 0x00 */ u8 pad_00[0x210];
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ f32 unk_214;
    /* 0x218 */ u8 pad_218[0xA0];
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ u8 pad_2C0[0x30];
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ u8 pad_2F4[0xC];
    /* 0x300 */ void *unk_300;
    /* 0x304 */ void *unk_304;
    /* 0x308 */ u8 pad_308[0x4];
    /* 0x30C */ s32 unk_30C;
    /* 0x310 */ u8 pad_310[0xC];
    /* 0x31C */ s32 unk_31C;
    /* 0x320 */ s32 unk_320;
} ClimbingEnemyVars;



extern int enemy_update_common(void *);
extern int flag_set_second_pending(void *);
extern int moby_dispatch_action_by_kind(void *, void *);
extern int flag_set_first_pending(void *);
extern int moby_l01_turn_toward_target(void *, void *);
extern int coll_point_inside_region(void *, int);
extern int moby_start_effect_from_entry(void *, float);
extern int math_random_int_range(int, int);
extern int math_random_int_below(int);
/* Integer and FP arguments retain their respective EE register-bank order. */
extern int coll_sweep_from_object(void *, void *, float, float, int, float, int, int, int);
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern float moby_get_anim_value(void *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void moby_explode_into_parts(void *);
extern void DeleteMoby(void *);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern int moby_step_at_own_position(void *);
extern void moby_l14_set_state_value(void *, int);
extern void actor_update_walk_motion(void *);

extern float g_climbing_enemy_rate_a __attribute__((sda));
extern float g_climbing_enemy_rate_b __attribute__((sda));
extern float g_climbing_enemy_rate_c __attribute__((sda));
extern float g_climbing_enemy_rate_d __attribute__((sda));
extern int g_frame_tick_counter;
extern u8 *g_moby_l14_pool;
extern int g_climbing_enemy_choices[4];
extern char *g_climbing_enemy_moby_list[];


/* Updates the prison enemy that walks, climbs up and down to ledges and attacks the player, and is removed when destroyed. */
void climbing_enemy_update(Moby *self)
{
    ClimbingEnemyVars *vars = self->pvars;
    int result, i;
    float angle, anim_time;
    union {
        int choices[4];
        float pos[4];
    } scratch;

    if (enemy_update_common(self)) {
        DeleteMoby(self);
        return;
    }
    {
        switch (*(u8 *)((u8 *)self + 0x95)) {
        case 0:
            if (vars->unk_2F0 == 1 && *(u8 *)((u8 *)self + 0x20) == 1)
                moby_set_state(self, 5, 1);
            break;
        case 1:
            if (flag_set_second_pending(self))
                moby_set_controller_speed_limits(self,
                    g_climbing_enemy_rate_a * 0.0002777777845f,
                    g_climbing_enemy_rate_b * 0.0166666675359f,
                    g_climbing_enemy_rate_c * 4.848137450608192e-06f,
                    g_climbing_enemy_rate_d * 0.0002908882452175021f);
            if (vars->unk_2F0 != 1) {
                moby_set_state(self, 1, 0);
                vars->unk_30C = math_random_int_range(580, 600);
            }
            break;
        case 2:
            result = moby_dispatch_action_by_kind(self, (char *)vars + 0x140);
            if (result & 1) {
                moby_explode_into_parts(self);
                DeleteMoby(self);
                return;
            }
            if (result & 2) {
                if (vars->unk_2F0 == 1)
                    moby_set_state(self, 5, 1);
                else {
                    moby_set_state(self, 1, 0);
                    vars->unk_30C = math_random_int_range(580, 600);
                }
            }
            break;
        }
    }

    switch (*(u8 *)((u8 *)self + 0x20)) {
    case 1:
        if (flag_set_first_pending(self) && *(u8 *)((u8 *)self + 0x43) != 6)
            anim_start_blended(self, 6, 0, 20);
        if (*(u8 *)((u8 *)self + 0x60) & 2) {
            __builtin_memcpy(scratch.choices, g_climbing_enemy_choices, 16);
            if (*(u8 *)((u8 *)self + 0x43) != scratch.choices[math_random_int_below(4)])
                anim_start_blended(self, scratch.choices[math_random_int_below(4)], 0, 20);
        }
        if (vars->unk_2B8 != -1)
            moby_step_at_own_position(self);
        if ((g_frame_tick_counter & 15) == (((int)self >> 8) & 15)) {
            if (vars->unk_2B8 == -1)
                break;
            if (vars->unk_31C && g_hero.motion.pos[2] + 2.0f < *(float *)((u8 *)self + 0x18) &&
                vec_distance_xy(self->position, ((&g_hero.motion))) < 16.0f) {
                moby_set_state(self, 2, -1);
                break;
            }
            if (!vars->unk_31C && *(float *)((u8 *)self + 0x18) < g_hero.motion.pos[2] - 2.0f &&
                vec_distance_xy(self->position, ((&g_hero.motion))) < 8.0f)
                moby_set_state(self, 3, -1);
        } else {
            angle = fast_arc_tan(g_hero.motion.pos[0] - *(float *)((u8 *)self + 0x10),
                                 g_hero.motion.pos[1] - *(float *)((u8 *)self + 0x14));
            if (FastDiffRots(*(float *)((u8 *)self + 0xF8), angle) > 0.7853982449f)
                moby_set_state(self, 4, -1);
        }
        break;
    case 4:
        if (flag_set_first_pending(self) && *(u8 *)((u8 *)self + 0x43) != 8)
            anim_start_blended(self, 8, 0, 20);
        angle = fast_arc_tan(g_hero.motion.pos[0] - *(float *)((u8 *)self + 0x10),
                             g_hero.motion.pos[1] - *(float *)((u8 *)self + 0x14));
        moby_start_effect_from_entry(self, angle);
        if (FastDiffRots(*(float *)((u8 *)self + 0xF8), angle) < 0.05235988274f)
            moby_set_state(self, 1, -1);
        break;
    case 2:
        if (flag_set_first_pending(self)) {
            if (*(u8 *)((u8 *)self + 0x43) != 8)
                anim_start_blended(self, 8, 0, 20);
            moby_l14_set_state_value(g_moby_l14_pool + vars->unk_2B8 * 256, 0);
        }
        if (moby_l01_turn_toward_target(self, g_moby_l14_pool + vars->unk_2B8 * 256 + 0x10) & 128) {
            moby_l14_set_state_value(g_moby_l14_pool + vars->unk_2B8 * 256, 1);
            vars->unk_31C = 0;
            moby_set_state(self, 1, -1);
        }
        break;
    case 3:
        if (flag_set_first_pending(self)) {
            if (*(u8 *)((u8 *)self + 0x43) != 8)
                anim_start_blended(self, 8, 0, 20);
            moby_l14_set_state_value(g_moby_l14_pool + vars->unk_2B8 * 256, 0);
        }
        if (moby_l01_turn_toward_target(self, (char *)vars + 0x2E0) & 128) {
            vars->unk_31C = 1;
            moby_set_state(self, 1, -1);
        }
        break;
    case 5:
        if (flag_set_first_pending(self) && *(u8 *)((u8 *)self + 0x43) != 16)
            anim_start_blended(self, 16, 7, 7);
        anim_time = moby_get_anim_value(self);
        if (anim_time < 19.0f) {
            angle = fast_arc_tan(vars->unk_210 - *(float *)((u8 *)self + 0x10),
                                 vars->unk_214 - *(float *)((u8 *)self + 0x14));
            moby_start_effect_from_entry(self, angle);
            vars->unk_320 = 1;
        } else if (anim_time <= 22.0f && vars->unk_320) {
            coll_sweep_from_object(self, ((char *)vars->unk_300) + 0x10,
                          0.57f, 2.0f, 1, 1.5f, 0, 1, 0);
            coll_sweep_from_object(self, ((char *)vars->unk_304) + 0x10,
                          0.57f, 2.0f, 1, 1.5f, 0, 1, 0);
            moby_transform_joint_to_world(self, 6, scratch.pos);
            result = coll_sweep_from_object(self, scratch.pos, 0.57f, 2.0f, 1, 2.0f, 0, 1, 0);
            for (i = 0; i < result; i++)
                if (*(short *)(g_climbing_enemy_moby_list[i] + 0xAA) == MOBY_CLASS_GADGEBOT)
                    vars->unk_320 = 0;
        }
        break;
    case 7:
        if (coll_point_inside_region(((&g_hero.motion)), vars->unk_2BC))
            moby_set_state(self, 8, -1);
        break;
    case 8:
        if (flag_set_first_pending(self) && *(u8 *)((u8 *)self + 0x43) != 1)
            anim_start_blended(self, 1, 0, 2);
        if (*(u8 *)((u8 *)self + 0x60) & 2)
            moby_set_state(self, 1, 0);
        break;
    }
    actor_update_walk_motion(self);
}
