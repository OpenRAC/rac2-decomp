#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "pvars/damosel_enemy2.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"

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

    v[1] = *(VecQuad *)g_hero.motion.pos;
    mothership_project_point_onto_surface((char *)&v[1], 0.0f);
    FastVecScale(v, (char *)g_hero.moby + 0xE0, -80.0f);
    sel = math_random_int_below(8);
    switch (sel) {
    case 0:
            FastVecScale(&v[6], (char *)g_hero.moby + 0xC0, 50.0f);
            break;
    case 1:
            FastVecScale(&v[6], (char *)g_hero.moby + 0xC0, -50.0f);
            break;
    case 2:
            FastVecScale(&v[6], (char *)g_hero.moby + 0xD0, 50.0f);
            break;
    case 3:
            FastVecScale(&v[6], (char *)g_hero.moby + 0xD0, -50.0f);
            break;
    case 4: {
            Hero *b = ((unsigned char *)&g_hero);

            FastVecScale(&v[4], (char *)b->moby + 0xD0, 50.0f);
            FastVecScale(&v[2], (char *)b->moby + 0xC0, 50.0f);
            FastVecAdd(&v[6], &v[4], &v[2]);
            FastVecScale(&v[6], &v[6], 0.5f);
            break;
        }
    case 5: {
            Hero *b = ((unsigned char *)&g_hero);

            FastVecScale(&v[2], (char *)b->moby + 0xC0, 50.0f);
            FastVecScale(&v[5], (char *)b->moby + 0xD0, -50.0f);
            FastVecAdd(&v[6], &v[2], &v[5]);
            FastVecScale(&v[6], &v[6], 0.5f);
            break;
        }
    case 6: {
            Hero *b = ((unsigned char *)&g_hero);

            FastVecScale(&v[5], (char *)b->moby + 0xD0, -50.0f);
            FastVecScale(&v[3], (char *)b->moby + 0xC0, -50.0f);
            FastVecAdd(&v[6], &v[5], &v[3]);
            FastVecScale(&v[6], &v[6], 0.5f);
            break;
        }
    case 7: {
            Hero *b = ((unsigned char *)&g_hero);

            FastVecScale(&v[3], (char *)b->moby + 0xC0, -50.0f);
            FastVecScale(&v[4], (char *)b->moby + 0xD0, 50.0f);
            FastVecAdd(&v[6], &v[3], &v[4]);
            FastVecScale(&v[6], &v[6], 0.5f);
        }
    }
    FastVecAdd(v, v, &v[6]);
    FastVecAdd(v, v, &v[1]);
    boss_find_nearest_path_point(moby->position, (char *)v, 1);
    mothership_project_point_onto_surface(moby->position, 0.0f);
    vec_copy(vars->start_position, moby->position);
    enemy_reset_calm(moby);
    moby_set_state(moby, 5, 0);
    moby_play_anim_and_link(moby, 3, 0, 0x11, 3, 1.0f);
    g_boss_part_index = (g_boss_part_index + 1) % g_enemy_relocate_slot_count;
    g_enemy_relocate_count = g_enemy_relocate_count + 1;
}
