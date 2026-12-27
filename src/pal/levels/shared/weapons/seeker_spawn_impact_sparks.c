#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "structs/particle.h"

extern char *part_spawn_spinning_spark_pal(void *, int, void *, float, float, unsigned int, float, float, int);
extern Vec4 g_zero_vector_l00 __attribute__((section(".sdata")));

/* Spawns two coloured sparks and two white ones at an impact point. */
void seeker_spawn_impact_sparks_pal(void *unused, void *position)
{
    int i, sign;
    Particle *particle;
    char *payload;
    for (i=1; i>=0; i--) {
        int n=math_random_int_below(16);
        sign=math_random_int_below(2);
        particle=part_spawn_spinning_spark_pal(position, sign ? -n : n, &g_zero_vector_l00, 0.04f, 1.0f, 0x7f204080, 0.9f, 50000.0f, 1);
        payload=particle->data;
        if(particle) {
            particle->timer=8;
            particle->draw_range=FloatToInt(4.0f)+64;
            *(int *)(payload+4)=2;
            payload[10]=127;
            payload[11]=*(unsigned char *)(((char *)particle)+0xA);
        }
    }
    { int n=16;
    int j;
    for(j=0;j<2;j++) {
        particle=part_spawn_spinning_spark_pal(position,n,&g_zero_vector_l00,0.02f,1.0f,0x7fffffff,0.97f,15000.0f,1);
        n=-n;
        payload=particle->data;
        if(particle) {
            particle->draw_range=FloatToInt(4.0f)+64;
            particle->timer=2;
            particle->spin=math_random_int_below(255);
            *(int *)(payload+4)=2;
            payload[10]=127;
            payload[11]=*(unsigned char *)(((char *)particle)+0xA);
        }
    }
    }
}

extern unsigned char g_seeker_weapon_index[];
extern CameraSystem g_camera_l00;
extern void vec_compute_object_to_target(void *, void *, void *, int, float);
extern Moby *effect_spawn_owned_moby_pal(void *, void *, void *, void *);

/* Spawns the hero's seeker effect, aimed along the camera, the hero's facing or the lock-on target (PAL: 50 Hz speed). */
char *hero_fire_effect_from_facing_pal(char *position, Moby *moby) {
    float velocity[4];
    float angle;
    WeaponRow *timing;
    Moby *owner;

    timing = (WeaponRow *)&g_weapon_table_l00[g_seeker_weapon_index[0]].is_weapon;
    angle = timing->shot_speed * PAL_SPEED(PER_SEC(1));
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        vec_scale_to_length(velocity, g_camera_l00.matrix[0], angle);
    } else if (g_hero.item_near_wall == 1) {
        vec_scale_to_length(velocity, moby->rot_rows[1], -angle);
    } else {
        vec_scale_to_length(velocity, g_hero.facing, angle);
    }
    owner = 0;
    if (g_hero.aim_target != 0) {
        vec_compute_object_to_target(g_hero.aim_target, position, velocity, 0, angle);
        owner = g_hero.aim_target;
    }
    return effect_spawn_owned_moby_pal(position, velocity, moby, owner);
}
