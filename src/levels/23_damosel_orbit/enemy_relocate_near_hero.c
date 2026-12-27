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

    vec[1] = *(VecQuad *)g_hero.motion.pos;
    mothership_project_point_onto_surface((char *)&vec[1], 0.0f);
    FastVecScale(vec, (char *)g_hero.moby + 0xE0, -80.0f);
    choice = math_random_int_below(8);
    switch (choice) {
    case 0:
            FastVecScale(&vec[6], g_hero.moby->rot_rows[0], 50.0f);
            break;
    case 1:
            FastVecScale(&vec[6], g_hero.moby->rot_rows[0], -50.0f);
            break;
    case 2:
            FastVecScale(&vec[6], (char *)g_hero.moby + 0xD0, 50.0f);
            break;
    case 3:
            FastVecScale(&vec[6], (char *)g_hero.moby + 0xD0, -50.0f);
            break;
    case 4: {
            Hero *hero = ((unsigned char *)&g_hero);

            FastVecScale(&vec[4], (char *)hero->moby + 0xD0, 50.0f);
            FastVecScale(&vec[2], hero->moby->rot_rows[0], 50.0f);
            FastVecAdd(&vec[6], &vec[4], &vec[2]);
            FastVecScale(&vec[6], &vec[6], 0.5f);
            break;
        }
    case 5: {
            Hero *hero = ((unsigned char *)&g_hero);

            FastVecScale(&vec[2], hero->moby->rot_rows[0], 50.0f);
            FastVecScale(&vec[5], (char *)hero->moby + 0xD0, -50.0f);
            FastVecAdd(&vec[6], &vec[2], &vec[5]);
            FastVecScale(&vec[6], &vec[6], 0.5f);
            break;
        }
    case 6: {
            Hero *hero = ((unsigned char *)&g_hero);

            FastVecScale(&vec[5], (char *)hero->moby + 0xD0, -50.0f);
            FastVecScale(&vec[3], hero->moby->rot_rows[0], -50.0f);
            FastVecAdd(&vec[6], &vec[5], &vec[3]);
            FastVecScale(&vec[6], &vec[6], 0.5f);
            break;
        }
    case 7: {
            Hero *hero = ((unsigned char *)&g_hero);

            FastVecScale(&vec[3], hero->moby->rot_rows[0], -50.0f);
            FastVecScale(&vec[4], (char *)hero->moby + 0xD0, 50.0f);
            FastVecAdd(&vec[6], &vec[3], &vec[4]);
            FastVecScale(&vec[6], &vec[6], 0.5f);
        }
    }
    FastVecAdd(vec, vec, &vec[6]);
    FastVecAdd(vec, vec, &vec[1]);
    boss_find_nearest_path_point(moby->position, (char *)vec, 1);
    mothership_project_point_onto_surface(moby->position, 0.0f);
    vec_copy(pvars->start_position, moby->position);
    enemy_reset_calm(moby);
    moby_set_state(moby, DAMOSEL_WALKER_STANDS, DAMOSEL_WALKER_IS_CALM);
    moby_play_anim_and_link(moby, 3, 0, 0x14, 3, 1.0f);
    g_boss_part_index = (g_boss_part_index + 1) % g_enemy_relocate_slot_count;
    g_enemy_relocate_count = g_enemy_relocate_count + 1;
}
