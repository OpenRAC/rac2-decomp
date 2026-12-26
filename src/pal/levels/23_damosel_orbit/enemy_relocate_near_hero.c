#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "pvars/damosel_enemy2.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"

extern char g_hero_position[];
extern char *g_hero_moby;
extern int g_enemy_relocate_slot_count __attribute__((sda));
extern int g_boss_part_index __attribute__((sda));
extern int g_enemy_relocate_count __attribute__((sda));
extern void mothership_project_point_onto_surface(char *, float);
extern void boss_find_nearest_path_point(char *, char *, int);
extern void enemy_reset_calm(char *);

/* Eight ways to place the offset vector v[6] (which of the two vectors at 0xC0 and 0xD0 of the
   target, or the average of two of them), picked by math_random_int_below(8). */
void enemy_relocate_near_hero_pal(Moby *moby) {
    DamoselEnemy2Vars *vars = moby->pvars;
    VecQuad v[7];
    unsigned int sel;

    v[1] = *(VecQuad *)g_hero_position;
    mothership_project_point_onto_surface((char *)&v[1], 0.0f);
    FastVecScale((char *)v, *(char **)(g_hero_position + 0x2210) + 0xE0, -80.0f);
    sel = math_random_int_below(8);
    switch (sel) {
    case 0:
            FastVecScale((char *)&v[6], g_hero_moby + 0xC0, 50.0f);
            break;
    case 1:
            FastVecScale((char *)&v[6], g_hero_moby + 0xC0, -50.0f);
            break;
    case 2:
            FastVecScale((char *)&v[6], g_hero_moby + 0xD0, 50.0f);
            break;
    case 3:
            FastVecScale((char *)&v[6], g_hero_moby + 0xD0, -50.0f);
            break;
    case 4: {
            char *b = ((u8 *)&g_hero);

            FastVecScale((char *)&v[4], *(char **)(b + 0x2290) + 0xD0, 50.0f);
            FastVecScale((char *)&v[2], *(char **)(b + 0x2290) + 0xC0, 50.0f);
            FastVecAdd((char *)&v[6], (char *)&v[4], (char *)&v[2]);
            FastVecScale((char *)&v[6], (char *)&v[6], 0.5f);
            break;
        }
    case 5: {
            char *b = ((u8 *)&g_hero);

            FastVecScale((char *)&v[2], *(char **)(b + 0x2290) + 0xC0, 50.0f);
            FastVecScale((char *)&v[5], *(char **)(b + 0x2290) + 0xD0, -50.0f);
            FastVecAdd((char *)&v[6], (char *)&v[2], (char *)&v[5]);
            FastVecScale((char *)&v[6], (char *)&v[6], 0.5f);
            break;
        }
    case 6: {
            char *b = ((u8 *)&g_hero);

            FastVecScale((char *)&v[5], *(char **)(b + 0x2290) + 0xD0, -50.0f);
            FastVecScale((char *)&v[3], *(char **)(b + 0x2290) + 0xC0, -50.0f);
            FastVecAdd((char *)&v[6], (char *)&v[5], (char *)&v[3]);
            FastVecScale((char *)&v[6], (char *)&v[6], 0.5f);
            break;
        }
    case 7: {
            char *b = ((u8 *)&g_hero);

            FastVecScale((char *)&v[3], *(char **)(b + 0x2290) + 0xC0, -50.0f);
            FastVecScale((char *)&v[4], *(char **)(b + 0x2290) + 0xD0, 50.0f);
            FastVecAdd((char *)&v[6], (char *)&v[3], (char *)&v[4]);
            FastVecScale((char *)&v[6], (char *)&v[6], 0.5f);
        }
    }
    FastVecAdd((char *)v, (char *)v, (char *)&v[6]);
    FastVecAdd((char *)v, (char *)v, (char *)&v[1]);
    boss_find_nearest_path_point(moby->position, (char *)v, 1);
    mothership_project_point_onto_surface(moby->position, 0.0f);
    *(VecQuad *)vars->start_position = *(VecQuad *)moby->position;
    enemy_reset_calm(moby);
    moby_set_state(moby, 5, 0);
    moby_play_anim_and_link(moby, 3, 0, 0x11, 3, 1.0f);
    g_boss_part_index = (g_boss_part_index + 1) % g_enemy_relocate_slot_count;
    g_enemy_relocate_count = g_enemy_relocate_count + 1;
}
