#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"

extern int math_random_int_below(int);
extern int FloatToInt(float);
extern char *part_spawn_spinning_spark_pal(void *, int, void *, float, float, unsigned int, float, float, int);
extern char g_default_vector[] __attribute__((section(".sdata")));

/* Spawns two coloured sparks and two white ones at an impact point. */
void seeker_spawn_impact_sparks_pal(void *unused, void *position)
{
    int i, sign;
    char *p, *q;
    for (i=1; i>=0; i--) {
        int n=math_random_int_below(16);
        sign=math_random_int_below(2);
        p=part_spawn_spinning_spark_pal(position, sign ? -n : n, g_default_vector, 0.04f, 1.0f, 0x7f204080, 0.9f, 50000.0f, 1);
        q=p+32;
        if(p) {
            *(short *)(p+0xA)=8;
            p[9]=FloatToInt(4.0f)+64;
            *(int *)(q+4)=2;
            q[10]=127;
            q[11]=*(unsigned char *)(p+0xA);
        }
    }
    { int n=16;
    int j;
    for(j=0;j<2;j++) {
        p=part_spawn_spinning_spark_pal(position,n,g_default_vector,0.02f,1.0f,0x7fffffff,0.97f,15000.0f,1);
        n=-n;
        q=p+32;
        if(p) {
            p[9]=FloatToInt(4.0f)+64;
            *(short *)(p+0xA)=2;
            p[8]=math_random_int_below(255);
            *(int *)(q+4)=2;
            q[10]=127;
            q[11]=*(unsigned char *)(p+0xA);
        }
    }
    }
}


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
extern char *effect_spawn_owned_moby_pal(void *, void *, void *, void *);

/* Spawns the hero's seeker effect, aimed along the camera, the hero's facing or the lock-on target (PAL: 50 Hz speed). */
char *hero_fire_effect_from_facing_pal(char *position, char *moby) {
    float velocity[4];
    float angle;
    AngleRecord *entry;
    Hero *hero;
    void *target;

    entry = (AngleRecord *)&g_weapon_l00_table[g_seeker_weapon_index[0]].is_weapon;
    angle = entry->angle * 0.020000001f;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        vec_scale_to_length(velocity, g_cam_follow_matrix, angle);
    } else if (g_hero.item_near_wall == 1) {
        vec_scale_to_length(velocity, moby + 0xD0, -angle);
    } else {
        vec_scale_to_length(velocity, g_hero.facing, angle);
    }
    hero = &g_hero;
    target = 0;
    if (hero->aim_target != 0) {
        vec_compute_object_to_target(hero->aim_target, position, velocity, 0, angle);
        target = hero->aim_target;
    }
    return effect_spawn_owned_moby_pal(position, velocity, moby, target);
}





