#include "common.h"
#include "structs/cuboid.h"
#include "units.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/ui.h"


typedef struct {
    char pad0[32];
    float f20;
    short f24;
    char pad26[8];
    unsigned char f2e;
    char pad2f[105];
    unsigned short f98;
    char pad9a[598];
    int f2f0;
    unsigned char f2f4;
    char pad2f5[3];
    int f2f8;
    int f2fc;
} C0s;

extern int weapon_select_aim_target(void *, int, float, float, int, int);
extern Moby *g_moby_pool_start_l01 __attribute__((sda));
extern Cuboid *g_cuboids_l01 __attribute__((sda));
extern float g_swamp_monster_hit_angle __attribute__((sda));
extern float g_swamp_monster_hit_value_a __attribute__((sda));
extern float g_swamp_monster_hit_value_b __attribute__((sda));

/* Handles damage taken by the Swamp Monster II and moves its linked parts with it. */
void swamp_monster_update_hit_reaction(Moby *moby)
{
    C0s *vars = moby->pvars;
    int old_state = moby->state;

    if (moby_apply_damage_to_object(moby, (char *)vars + 0x60, 0) || vars->f2e == 2) {
        if (vars->f20 <= 0.0f || vars->f2e == 2) {
            vars->f20 = 0.0f;
            if (vars->f2e == 2 && !(vars->f98 & 1)) {
                int zero __attribute__((mode(TI)));

                /* The cleared local is consumed only by the following call. */
                qzero_nc(&zero);
                ApplyObjectReaction(moby, (char *)vars + 0x60, &zero, 4);
                vars->f2e = 3;
                moby->behavior = 6;
                moby->command = 99;
                moby->state = 99;
            }
            if (vars->f2f8 != -1) {
                g_moby_pool_start_l01[vars->f2f8].command = 1;
                if (vars->f2fc != -1) {
                    int index = vars->f2fc;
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
    weapon_select_aim_target(moby, vars->f2f0, 0.0f, 0.0f, 0, 0);
    if (*(char **)((char *)vars + 0x2e4)) {
        FastVecSub(*(char **)((char *)vars + 0x2e4) + 0x20,
                     moby->position, g_hero.motion.pos);
        (*(char **)((char *)vars + 0x2e4))[0x1f] = 1;
        *(float *)(*(char **)((char *)vars + 0x2e4) + 0x10) =
            g_swamp_monster_hit_angle * DEG(1);
        if (vars->f2f4 || (moby->behavior == 3 && moby->state == 2)) {
            *(float *)*(char **)((char *)vars + 0x2e4) = g_swamp_monster_hit_value_b;
            *(int *)(*(char **)((char *)vars + 0x2e4) + 0x34) = 6;
        } else {
            *(float *)*(char **)((char *)vars + 0x2e4) = g_swamp_monster_hit_value_a;
            *(int *)(*(char **)((char *)vars + 0x2e4) + 0x34) = 3;
        }
    }
    if (g_hero.motion.pos[2] < moby->position[2] + 20.0f &&
        (unsigned)(moby->behavior - 2) < 5) {
        hud_start_overlay(2, 0, vars->f20 / IntToFloat(vars->f24));
    }
}
