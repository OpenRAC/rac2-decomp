#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "vector_math.h"


extern unsigned char g_seeker_weapon_index[];
extern CameraSystem g_camera_l00;
extern void vec_compute_object_to_target(void *, void *, void *, int, float);
extern Moby *effect_spawn_owned_moby_us2(void *, void *, void *, void *, int);

/* Fires the seeker effect from the hero's facing, aimed at the locked target when there is one (US2 copy of hero_fire_effect_from_facing). */
void hero_fire_effect_from_facing_us2(char *position, char *owner) {
    float velocity[4];
    float angle;
    WeaponRow *timing;
    Moby *target;

    timing = (WeaponRow *)&g_weapon_table_l00[g_seeker_weapon_index[0]].is_weapon;
    angle = timing->shot_speed * PER_SEC(1);
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        vec_scale_to_length(velocity, g_camera_l00.matrix[0], angle);
    } else if (g_hero.item_near_wall == 1) {
        vec_scale_to_length(velocity, owner + 0xD0, -angle);
    } else {
        vec_scale_to_length(velocity, g_hero.facing, angle);
    }
    target = 0;
    if (g_hero.aim_target != 0) {
        vec_compute_object_to_target(g_hero.aim_target, position, velocity, 0, angle);
        target = g_hero.aim_target;
    }
    effect_spawn_owned_moby_us2(position, velocity, owner, target, 5);
}
