#include "include_asm.h"
#include "names.h"
/* Picks the aim target: the indexed one, or the nearest candidate of four kinds (player,
 * two moby lists and a table) within range, and records it in the aim block. */
#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern int g_ground_check_inhibit __attribute__((sda));
extern int weapon_is_target_in_range(char *p, char *q, float f12, float f13);
extern float weapon_rate_aim_target(char *object, char *target);




extern int g_current_game_mode __attribute__((sda));
extern short g_projectile_moby_index_list[2] __attribute__((sda));
extern short g_explosion_moby_index_list[2] __attribute__((sda));
extern char *g_moby_pool_start __attribute__((sda));
extern int g_aim_target_count __attribute__((sda));
extern char *g_weapon_target_candidates_2[];
extern char *weapon_pick_best_linked_target(char *, int, int *);
extern float *moby_get_private_value_0(char *);
extern void vec_add_transformed_point(char *, char *, float, float, float);

/* Picks what the object should aim at: a chosen target, or the best-rated one among the player, decoys, other objects in a table and a fourth group, and records it. */
int weapon_select_aim_target(Moby *self, int index, VecQuad *point, int force, float range, float height)
{
    float origin[4] __attribute__((aligned(16)));
    int kind;
    AimTarget *aim;
    Moby *best;
    Moby *mob;
    float best_distance;
    int best_kind;
    int i;

    if ((self->flags & MOBY_HAS_BLOCKS) == 0)
        return 0;
    aim = ((MobyBlocks *)self->pvars)->aim;
    if (point != 0)
        *(VecQuad *)origin = *point;
    else
        *(VecQuad *)origin = *(VecQuad *)self->position;
    aim->moby = g_hero.moby;
    qcopy(aim->position, g_hero.motion.near_ground_point);
    aim->kind = 0;
    aim->found = 0;
    if (force == 0) {
        if (g_current_game_mode != 0)
            return 0;
        if (g_hero.state.current == HERO_STATE_STAND_STILL)
            return 0;
    }
    if (index != -1) {
        mob = weapon_pick_best_linked_target(self, index, &kind);
        if (mob != 0) {
            aim->moby = mob;
            aim->found = 1;
            aim->kind = kind;
            if (mob != g_hero.moby) {
                float *info;
                qcopy(aim->position, mob->position);
                info = moby_get_private_value_0(mob);
                if (info != 0) {
                    if (g_ground_check_inhibit == 0)
                        aim->position[2] += info[4];
                    else
                        vec_add_transformed_point(mob, (char *)aim, 0.0f, 0.0f, info[4]);
                }
            }
        }
        return aim->found;
    } else {
        best_distance = 9999999.0f;
        best = 0;
        best_kind = 0;
        mob = g_hero.moby;
        if (weapon_is_target_in_range(mob, (char *)origin, range, height)) {
            float distance = weapon_rate_aim_target(self, mob);
            if (distance < best_distance) {
                best = mob;
                best_distance = distance;
                best_kind = 1;
            }
        }
        for (i = 1; i <= g_projectile_moby_index_list[0]; i++) {
            mob = g_moby_pool_start + (g_projectile_moby_index_list[i] << 8);
            if (mob != 0 && mob->oclass == MOBY_CLASS_DECOY
                && mob->state != 0xFE
                && mob->state != 0xFD
                && mob->state == 3
                && weapon_is_target_in_range(mob, (char *)origin, range, height)) {
                float distance = weapon_rate_aim_target(self, mob);
                if (distance < best_distance) {
                    best = mob;
                    best_distance = distance;
                    best_kind = 2;
                }
            }
        }
        for (i = 0; i < g_aim_target_count; i++) {
            mob = g_weapon_target_candidates_2[i];
            if (weapon_is_target_in_range(mob, (char *)origin, range, height)) {
                float distance = weapon_rate_aim_target(self, mob);
                if (distance < best_distance) {
                    best = mob;
                    best_distance = distance;
                    best_kind = 3;
                }
            }
        }
        for (i = 1; i <= g_explosion_moby_index_list[0]; i++) {
            mob = g_moby_pool_start + (g_explosion_moby_index_list[i] << 8);
            if (mob != 0 && mob->oclass == MOBY_CLASS_DARK_SHEEP
                && mob->state != 0xFE
                && mob->state != 0xFD
                && weapon_is_target_in_range(mob, (char *)origin, range, height)) {
                float distance = weapon_rate_aim_target(self, mob);
                if (distance < best_distance) {
                    best = mob;
                    best_distance = distance;
                    best_kind = 4;
                }
            }
        }
        if (best != 0) {
            aim->kind = best_kind;
            aim->found = 1;
            aim->moby = best;
            if (best == g_hero.moby) {
                qcopy(aim->position, g_hero.motion.near_ground_point);
            } else {
                float *info;
                qcopy(aim->position, best->position);
                info = moby_get_private_value_0(best);
                if (info != 0) {
                    if (g_ground_check_inhibit != 0)
                        vec_add_transformed_point(best, (char *)aim, 0.0f, 0.0f, info[4]);
                    else
                        aim->position[2] += info[4];
                }
            }
        }
    }
    return aim->found;
}
