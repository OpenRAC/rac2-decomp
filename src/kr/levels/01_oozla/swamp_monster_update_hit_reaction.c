#include "common.h"
#include "pvars/swamp_monster.h"
#include "structs/cuboid.h"
#include "units.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/ui.h"

extern void hud_start_overlay_kr(int icon_id, int result_code, float fade);

extern int weapon_select_aim_target(void *, int, float, float, int, int);
extern Moby *g_moby_pool_start_l01 __attribute__((sda));
extern Cuboid *g_cuboids_l01 __attribute__((sda));
extern float g_swamp_monster_hit_angle __attribute__((sda));
extern float g_swamp_monster_hit_value_a __attribute__((sda));
extern float g_swamp_monster_hit_value_b __attribute__((sda));

/* Handles damage taken by the Swamp Monster II and moves its linked parts with it. */
void swamp_monster_update_hit_reaction_kr(Moby *moby)
{
    SwampMonsterVars *vars = moby->pvars;
    int old_state = moby->state;

    if (moby_apply_damage_to_object(moby, &vars->reaction, 0) || vars->info.morph == 2) {
        if (vars->info.health <= 0.0f || vars->info.morph == 2) {
            vars->info.health = 0.0f;
            if (vars->info.morph == 2 && !(vars->reaction.flags & 1)) {
                int zero __attribute__((mode(TI)));

                /* The cleared local is consumed only by the following call. */
                qzero_nc(&zero);
                moby_start_hit_reaction(moby, &vars->reaction, &zero, 4);
                vars->info.morph = 3;
                moby->behavior = SWAMP_MONSTER_IS_HIT;
                moby->command = 99;
                moby->state = 99;
            }
            if (vars->held_link_id != -1) {
                g_moby_pool_start_l01[vars->held_link_id].command = 1;
                if (vars->restart_cuboid != -1) {
                    int index = vars->restart_cuboid;
                    Cuboid *base = g_cuboids_l01;

                    /* Copying position leaves the separate transform row intact. */
                    qcopy_nc(moby->position, (char *)&base->position[index * 32]);
                    qcopy(moby->rot, (char *)&base->rotation[index * 32]);
                }
            }
        }
    }
    if (moby->state == 255) {
        moby->state = old_state;
    }
    weapon_select_aim_target(moby, vars->sight_area, 0.0f, 0.0f, 0, 0);
    if (vars->camera) {
        FastVecSub(*(char **)((char *)vars + 0x2e4) + 0x20,
                     moby->position, g_hero.motion.pos);
        (*(char **)((char *)vars + 0x2e4))[0x1f] = 1;
        *(float *)(*(char **)((char *)vars + 0x2e4) + 0x10) =
            g_swamp_monster_hit_angle * DEG(1);
        if (vars->has_grabbed || (moby->behavior == SWAMP_MONSTER_ATTACKS && moby->state == 2)) {
            *(float *)vars->camera = g_swamp_monster_hit_value_b;
            *(int *)(*(char **)((char *)vars + 0x2e4) + 0x34) = 6;
        } else {
            *(float *)vars->camera = g_swamp_monster_hit_value_a;
            *(int *)(*(char **)((char *)vars + 0x2e4) + 0x34) = 3;
        }
    }
    if (g_hero.motion.pos[2] < moby->position[2] + 20.0f &&
        (unsigned)(moby->behavior - 2) < 5) {
        hud_start_overlay_kr(2, 0, vars->info.health / IntToFloat(vars->info.max_health));
    }
}
