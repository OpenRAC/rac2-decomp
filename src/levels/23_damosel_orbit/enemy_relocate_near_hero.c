#include "common.h"
#include "structs/hero.h"
#include "pvars/damosel_enemy2.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"

/* enemy_relocate_near_hero is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it. */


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
/* Moves the enemy to a random spot near the hero and restarts its attack. The spawn counters go up by one. */
void enemy_relocate_near_hero(Moby *moby) {
    DamoselEnemy2Vars *pvars = moby->pvars;
    VecQuad vec[7];
    unsigned int choice;

    vec[1] = *(VecQuad *)g_hero_position;
    mothership_project_point_onto_surface((char *)&vec[1], 0.0f);
    FastVecScale((char *)vec, *(char **)(g_hero_position + 0x2210) + 0xE0, -80.0f);
    choice = math_random_int_below(8);
    switch (choice) {
    case 0:
            FastVecScale((char *)&vec[6], g_hero_moby + 0xC0, 50.0f);
            break;
    case 1:
            FastVecScale((char *)&vec[6], g_hero_moby + 0xC0, -50.0f);
            break;
    case 2:
            FastVecScale((char *)&vec[6], g_hero_moby + 0xD0, 50.0f);
            break;
    case 3:
            FastVecScale((char *)&vec[6], g_hero_moby + 0xD0, -50.0f);
            break;
    case 4: {
            char *hero = ((u8 *)&g_hero);

            FastVecScale((char *)&vec[4], *(char **)(hero + 0x2290) + 0xD0, 50.0f);
            FastVecScale((char *)&vec[2], *(char **)(hero + 0x2290) + 0xC0, 50.0f);
            FastVecAdd((char *)&vec[6], (char *)&vec[4], (char *)&vec[2]);
            FastVecScale((char *)&vec[6], (char *)&vec[6], 0.5f);
            break;
        }
    case 5: {
            char *hero = ((u8 *)&g_hero);

            FastVecScale((char *)&vec[2], *(char **)(hero + 0x2290) + 0xC0, 50.0f);
            FastVecScale((char *)&vec[5], *(char **)(hero + 0x2290) + 0xD0, -50.0f);
            FastVecAdd((char *)&vec[6], (char *)&vec[2], (char *)&vec[5]);
            FastVecScale((char *)&vec[6], (char *)&vec[6], 0.5f);
            break;
        }
    case 6: {
            char *hero = ((u8 *)&g_hero);

            FastVecScale((char *)&vec[5], *(char **)(hero + 0x2290) + 0xD0, -50.0f);
            FastVecScale((char *)&vec[3], *(char **)(hero + 0x2290) + 0xC0, -50.0f);
            FastVecAdd((char *)&vec[6], (char *)&vec[5], (char *)&vec[3]);
            FastVecScale((char *)&vec[6], (char *)&vec[6], 0.5f);
            break;
        }
    case 7: {
            char *hero = ((u8 *)&g_hero);

            FastVecScale((char *)&vec[3], *(char **)(hero + 0x2290) + 0xC0, -50.0f);
            FastVecScale((char *)&vec[4], *(char **)(hero + 0x2290) + 0xD0, 50.0f);
            FastVecAdd((char *)&vec[6], (char *)&vec[3], (char *)&vec[4]);
            FastVecScale((char *)&vec[6], (char *)&vec[6], 0.5f);
        }
    }
    FastVecAdd((char *)vec, (char *)vec, (char *)&vec[6]);
    FastVecAdd((char *)vec, (char *)vec, (char *)&vec[1]);
    boss_find_nearest_path_point(moby->position, (char *)vec, 1);
    mothership_project_point_onto_surface(moby->position, 0.0f);
    *(VecQuad *)pvars->start_position = *(VecQuad *)moby->position;
    enemy_reset_calm(moby);
    moby_set_state(moby, 5, 0);
    moby_play_anim_and_link(moby, 3, 0, 0x14, 3, 1.0f);
    g_boss_part_index = (g_boss_part_index + 1) % g_enemy_relocate_slot_count;
    g_enemy_relocate_count = g_enemy_relocate_count + 1;
}
