#include "common.h"
#include "structs/three_part_turret.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/collision.h"
/* three_part_turret_init_update_pal, the PAL copy of three_part_turret_init_update: the same C, where rename anim_start_blended becomes anim_start_blended_pal; rename moby_apply_damage_to_object becomes moby_apply_damage_to_object_pal. */
#include "moby_classes.h"
#include "pvars/three_part_turret.h"
#include "structs/moby.h"
#include "game/particles.h"
#include "game/hero.h"

#define ROTOR_CLASS 0xAA2 /* moby class 2722 */
#define OTHER_CLASS 0x9B4 /* moby class 2484, an enemy of the same group */
#define TURRET_CLASS 0x9B5 /* moby class 2485, this enemy (assumed) */
typedef struct {
    u8 unk_000[0x2A4];
    /* 0x2A4 */ s32 may_attack;
} OtherVars;

/* -G8 unit for three_part_turret_init_update_pal, which reads g_moby_pool_start absolutely
   (spark_destroy_moby_free_slot.c declares it sda). */

/* Notes for this match (USA v1.01 and v2.00, boot and level 00):
   - The tuning stores are written so sched1 keeps retail's order: stores whose
     constant dies issue first, so the shared-constant uses that must come later
     (0x84, 0x9C, 0xCC..0xD2, 0x118) are written before their last use, and
     0x77 = 24 is written last among the bytes so it gets $v1.
   - Retail keeps a copy of data + 0x350 for both qcopy targets: written as an
     expression each time, gcse's reaching register survives because cse does
     not rewrite the qcopy asm inputs.
   - old_position/origin/route are set before the event code; written as expressions,
     gcse would insert them on the group loop's entry edges, and loop.c would no
     longer move the 0x264 exit block out of the loop.
   - The child's 0x38 field is stored as an array element (an in-struct store),
     so the sda scalar g_turret_part_scale is read ahead of it. */

extern u16 *g_moby_group_lists[]; /* each entry: the number of a moby, the last one with the top bit set */
extern Moby *g_moby_pool_start;
extern CollisionHit g_collision_hit;
extern void anim_start_blended_pal(void *, int, int, int);
extern char *g_cuboids; /* records of 0x80 bytes with a position at 0x30 */
extern float g_turret_part_scale __attribute__((sda));
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern int g_moby_group_count __attribute__((sda));

/* Per-frame setup and upkeep of the three-part turret: first-frame setup, part transforms, health and group alerts (PAL: 50 Hz timings). */
void three_part_turret_init_update_pal(Moby *moby)
{
    char joint_matrix[0x40] __attribute__((aligned(16)));
    ThreePartTurretVars *vars = moby->pvars;
    char *position;
    char *start_position;
    int *route;
    char *origin;
    int hit_result;
    u16 *member;
    Moby *other;
    char *other_vars;
    if ((unsigned char)moby->state == 0) {
        vars->unk_018 = ((char *)&vars->unk_110);
        vars->sound = 1;
        vars->angle = 0;
        vars->ticks = 0;
        vars->range *= DEG(1);
        {
            char *spawn = (char *)vars + 0x5A0;
            position = ((unsigned char *)moby->position);
            qcopy(spawn, position);
        }
        vars->open = 0;
        vars->unk_298 = 0;
        vars->unk_090 = 0.5f;
        vars->unk_094 = 0.5f;
        vars->unk_114 = 0.5f;
        vars->unk_084 = 0.006f;
        vars->unk_09C = 0.4f;
        vars->unk_0CC = -1;
        vars->unk_0CD = -1;
        vars->unk_0CE = -1;
        vars->unk_0CF = -1;
        vars->unk_0D2 = -1;
        vars->unk_118 = 0.4f;
        vars->unk_070 = TURRET_HURT;
        vars->unk_0A8 = TURRET_BEHAVIOR_HURT;
        vars->unk_071 = 19;
        vars->unk_072 = 21;
        vars->unk_076 = 23;
        vars->unk_077 = 24;
        vars->unk_07C = 0.120000005f;
        vars->unk_080 = PAL_SPEED(PER_SEC(4));
        vars->unk_088 = 0.012f;
        vars->unk_08C = 0.006f;
        vars->unk_0D3 = -1;
        vars->unk_110 = 0.8f;
        vars->unk_11C = 0.4f;
        vars->unk_120 = DEG(65);
        vars->unk_140 = DEG(30);
        vars->unk_13C = 0.008f;
        moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        qcopy(vars->unk_200, position);
        vars->unk_250 = 0;
        vars->unk_210 = 1.0f;
        vars->unk_21C = 5.0f;
        vars->unk_220 = 10.0f;
        vars->unk_028 = 3;
        moby_transform_joint_to_world(moby, 3, &vars->home);
        vars->home.f[2] += 20.0f;
        moby_transform_joint_to_world(moby, 3, vars->unk_360);
        if (CollLine(vars->unk_360, &vars->home, 0, moby, 0))
            qcopy(&vars->home, g_collision_hit.point.i);
        if (vars->unk_24C == 0 && vars->path == -1) {
            moby->position[2] = coll_probe_ground_height_below(position, 0, 0.5f);
            moby_set_state(moby, TURRET_WAITS, TURRET_BEHAVIOR_WAIT);
            if ((unsigned char)moby->next_seq != 0) anim_start_blended_pal(moby, 0, 0, 0);
        } else {
            moby_set_state(moby, TURRET_HOVERS, TURRET_BEHAVIOR_HOVER);
            if ((unsigned char)moby->next_seq != 12) anim_start_blended_pal(moby, 12, 0, 0);
        }
        if (vars->path != -1) {
            moby_set_state(moby, TURRET_IDLES, TURRET_BEHAVIOR_WAIT);
            qcopy(&vars->home, g_cuboids + (vars->path << 7) + 0x30);
            moby->update_dist = 0x80;
        }
        vars->target_270 = CreateMoby(0xAA2);
        ((char *)vars->target_270)[0x30] = moby->update_dist;
        vars->target_270->draw_dist = moby->draw_dist;
        ((char *)vars->target_270)[0x31] = 1;
        ((long long *)vars->target_270)[7] = (long long)moby->light;
        vars->target_270->scale *= g_turret_part_scale;
        refresh_moby_spatial_bounds(vars->target_270);
        moby_copy_joint_transform_to_object(moby, vars->target_270, 0, 0);
        vars->target_274 = CreateMoby(0xAA2);
        ((char *)vars->target_274)[0x30] = moby->update_dist;
        vars->target_274->draw_dist = moby->draw_dist;
        ((char *)vars->target_274)[0x31] = 1;
        ((long long *)vars->target_274)[7] = (long long)moby->light;
        vars->target_274->scale *= g_turret_part_scale;
        refresh_moby_spatial_bounds(vars->target_274);
        moby_copy_joint_transform_to_object(moby, vars->target_274, 1, 0);
        vars->target_278 = CreateMoby(0xAA2);
        ((char *)vars->target_278)[0x30] = moby->update_dist;
        vars->target_278->draw_dist = moby->draw_dist;
        ((char *)vars->target_278)[0x31] = 1;
        ((long long *)vars->target_278)[7] = (long long)moby->light;
        vars->target_278->scale *= g_turret_part_scale;
        refresh_moby_spatial_bounds(vars->target_278);
        moby_copy_joint_transform_to_object(moby, vars->target_278, 2, 0);
    }
    start_position = (char *)vars + 0x5A0;
    origin = ((unsigned char *)moby->position);
    route = (int *)((char *)vars + 0x248);
    moby_transform_joint_to_world(moby, 3, vars->unk_360);
    moby_transform_joint_to_world(moby, 4, (char *)vars + 0x370);
    moby_transform_joint_to_world(moby, 5, (char *)vars + 0x380);
    moby_transform_joint_point(moby, 6, joint_matrix);
    vec_clear_128(&vars->unk_390);
    vars->unk_398 = 0;
    vars->unk_390 = 0.25f;
    transform_vector(&vars->unk_390, &vars->unk_390, joint_matrix);
    FastVecAdd(&vars->unk_390, &vars->unk_390, joint_matrix + 0x30);
    moby_copy_joint_transform_to_object(moby, vars->target_270, 0, 0);
    moby_copy_joint_transform_to_object(moby, vars->target_274, 1, 0);
    moby_copy_joint_transform_to_object(moby, vars->target_278, 2, 0);
    hit_result = moby_apply_damage_to_object_pal(moby, (char *)vars + 0x60, 0);
    if (hit_result) {
        if (hit_result == 5) {
            vars->unk_0F0 = 0;
            vars->unk_0F4 = PAL_SPEED(PER_SEC(DEG(2880)));
        }
        three_part_turret_alert_group(moby);
        /* 4: the hit killed it. The next one of its group may attack. */
        if (((unsigned)(hit_result - 4) < 2) && (g_moby_group_count >= moby->group)
            && (moby_count_group_not_in_state(moby->group, -1) >= 2)) {
            member = g_moby_group_lists[moby->group];
            for (;;) {
                other = &g_moby_pool_start[*member & 0x7FFF];
                if (other->oclass == OTHER_CLASS) {
                    other_vars = other->pvars;
                    if (((OtherVars *)other_vars)->may_attack == 0) {
                        ((OtherVars *)other_vars)->may_attack = 1;
                        break;
                    }
                } else if (other->oclass == TURRET_CLASS) {
                    other_vars = other->pvars;
                    if (*(int *)(other_vars + 0x264) == 0) {
                        *(int *)(other_vars + 0x264) = 1;
                        goto group_done_0;
                    }
                }
                /* The last entry of the list is negative. */
                if (*(s16 *)member++ < 0) {
                    break;
                }
            }
        group_done_0:;
        }
    }
    if (moby->position[2] - coll_probe_ground_height_below(origin, 0, 0.5f) > 20.0f && g_moby_group_count >= (unsigned char)moby->group && !vars->unk_298) {
        vars->unk_298 = 1;
        if (moby_count_group_not_in_state((unsigned char)moby->group, -1) >= 2) {
            member = g_moby_group_lists[(unsigned char)moby->group];
            for (;;) {
                other = &g_moby_pool_start[*member & 0x7FFF];
                if (other->oclass == OTHER_CLASS) {
                    other_vars = other->pvars;
                    if (((OtherVars *)other_vars)->may_attack == 0) {
                        ((OtherVars *)other_vars)->may_attack = 1;
                        break;
                    }
                } else if (other->oclass == TURRET_CLASS) {
                    other_vars = other->pvars;
                    if (*(int *)(other_vars + 0x264) == 0) {
                        *(int *)(other_vars + 0x264) = 1;
                        goto group_done_1;
                    }
                }
                /* The last entry of the list is negative. */
                if (*(s16 *)member++ < 0) {
                    break;
                }
            }
        group_done_1:;
        }
    }
    vars->unk_244 = hero_check_distance_zones(moby, route, vars->unk_230, vars->unk_234, start_position, vars->near_distance, vars->far_distance);
}
