#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"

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
extern char *effect_spawn_owned_moby(void *, void *, void *, void *);

/* Fires a weapon effect from the hero in the direction the hero is facing. */
char *hero_fire_effect_from_facing(char *position, char *moby) {
    float velocity[4];
    float angle;
    AngleRecord *timing;
    Hero *hero;
    void *owner;

    timing = (AngleRecord *)&g_weapon_l00_table[g_seeker_weapon_index[0]].is_weapon;
    angle = timing->angle * 0.01666666753590107f;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        vec_scale_to_length(velocity, g_cam_follow_matrix, angle);
    } else if (g_hero.item_near_wall == 1) {
        vec_scale_to_length(velocity, moby + 0xD0, -angle);
    } else {
        vec_scale_to_length(velocity, g_hero.facing, angle);
    }
    hero = &g_hero;
    owner = 0;
    if (hero->unk_BF8 != 0) {
        vec_compute_object_to_target(hero->unk_BF8, position, velocity, 0, angle);
        owner = hero->unk_BF8;
    }
    return effect_spawn_owned_moby(position, velocity, moby, owner);
}


