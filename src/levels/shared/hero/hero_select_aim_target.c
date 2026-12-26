#include "common.h"
#include "structs/hero.h"
#include "enums/item_id.h"


extern void hero_resolve_stick_direction(int, float);
extern char *SelectBestEligibleTarget(float, float, float, float, float *, int, int);
extern float fast_arc_tan(float, float);
extern void FastVecSub(float *, char *, float *);
extern void cam_set_view_space_height(float *, float *, float);

/* Unless the hero state is 0x20 or a target is already active, selects the best eligible target from the
 * hero position and yaw (or, when the value at 0x24B8 exceeds 0.5, from the alternate position and yaw after
 * clearing the target and marking it active), then aims: the angle and offset to the chosen target, else the
 * saved yaw and vector. Finally passes the aim vector to a helper. */
/* Picks the best thing in front of the hero to aim at and turns the aim toward it. */
void hero_l00_select_aim_target(float range, float cone_angle, float pitch_limit)
{
    Hero *hero = &g_hero;
    char *best_target;
    float yaw;
    float search_origin[4];

    if (hero->items[0].item_id == ITEM_SPIDERBOT_GLOVE || hero->heading_locked != 0)
        return;
    yaw = hero->motion.rot[2];
    qcopy(search_origin, (hero->rot_matrix));
    if (0.5f < hero->stick_magnitude) {
        hero_resolve_stick_direction(0, 1.0f);
        yaw = hero->motion.move_yaw;
        qcopy(search_origin, (hero->motion.move_dir));
        hero->melee_target = 0;
        hero->heading_locked = 1;
    }
    best_target = SelectBestEligibleTarget(range, yaw, cone_angle, pitch_limit, search_origin, -1, 0);
    if (best_target != 0 && (hero->melee_target == 0 || hero->heading_locked != 0)) {
        hero->attack_target_yaw = fast_arc_tan(*(float *)(best_target + 0x10) - hero->motion.pos[0],
                                    *(float *)(best_target + 0x14) - hero->motion.pos[1]);
        FastVecSub((hero->melee_target_dir), best_target + 0x10, (&hero->motion));
        hero->melee_target = best_target;
    } else {
        g_hero.attack_target_yaw = yaw;
        qcopy((g_hero.melee_target_dir), search_origin);
    }
    cam_set_view_space_height((g_hero.melee_target_dir), (g_hero.melee_target_dir), 0.0f);
}
