#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"

/* func_US2_L00_003ACCF0, the USA v2.00 copy of func_L00_003AB8B8: the same C, where the last call
 * becomes func_US2_L00_003AB8F8 and gains a fifth argument, 5. */

typedef struct {
    char pad[0x50];
    float angle;
    char tail[0x8C];
} AngleRecord;


extern unsigned char g_seeker_weapon_index[];
extern WeaponRow g_weapon_l00_table[];
extern char g_cam_follow_matrix[];
extern void vec_scale_to_length(void *, void *, float);
extern void vec_compute_object_to_target(void *, void *, void *, int, float);
extern char *effect_spawn_owned_moby_us2(void *, void *, void *, void *, int);

/* Fires the seeker effect from the hero's facing, aimed at the locked target when there is one (US2 copy of hero_fire_effect_from_facing). */
void hero_fire_effect_from_facing_us2(char *position, char *owner) {
    float velocity[4];
    float angle;
    AngleRecord *weapon;
    Hero *hero;
    void *target;

    weapon = (AngleRecord *)&g_weapon_l00_table[g_seeker_weapon_index[0]].is_weapon;
    angle = weapon->angle * 0.01666666753590107f;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        vec_scale_to_length(velocity, g_cam_follow_matrix, angle);
    } else if (g_hero.item_near_wall == 1) {
        vec_scale_to_length(velocity, owner + 0xD0, -angle);
    } else {
        vec_scale_to_length(velocity, g_hero.facing, angle);
    }
    hero = &g_hero;
    target = 0;
    if (hero->aim_target != 0) {
        vec_compute_object_to_target(hero->aim_target, position, velocity, 0, angle);
        target = hero->aim_target;
    }
    effect_spawn_owned_moby_us2(position, velocity, owner, target, 5);
}
