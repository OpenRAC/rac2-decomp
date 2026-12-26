#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "globals/explosion_spark_colors.h"

extern ExplosionSparkColors g_explosion_spark_colors, g_explosion_spark_end_colors;
extern float g_explosion_flash_template[];
extern char *part_spawn_firework_spark(void *, void *, int, int, float, int, int, float, int, int);
extern char *part_spawn_shockwave_ring_pal(void *, void *, void *, int, int, int, int, int, float);

/* Creates an explosion at a position with sparks, flashes, a sound and an optional shockwave (PAL). */
void part_spawn_explosion_with_sparks_pal(Moby *object, void *position, int sound, float scale, float radius)
{
    float zero[3];
    ExplosionSparkColors first, second;
    float speed, energy;
    int i, life;
    int *color_a, *color_b;
    vec_clear_128((char *)zero);
    for (i=2;i>=0;i--) {
        speed = math_random_float_range(8.0f,10.0f) * PAL_SPEED(PER_SEC(1));
        energy = scale * 400000.0f;
        first = g_explosion_spark_colors;
        second = g_explosion_spark_end_colors;
        color_a = &first.colors[math_random_int_below(6)];
        color_b = &second.colors[math_random_int_below(6)];
        life = math_random_int_range(12,17);
        part_spawn_firework_spark(position,zero,*color_a,*color_b,energy,life,math_random_int_range(21,25),speed*scale,0,0);
    }
    if (object) {
        part_spawn_shockwave_ring_pal(object,position,zero,17,127,64,0,48,scale*4.0f);
        part_spawn_shockwave_ring_pal(object,position,zero,24,96,32,0,32,scale*3.0f);
        if (object->state != 0xfe)
            if (object->state != 0xfd)
                if (sound != -1) PlayMobySound(sound,0,object);
    }
    if (radius != 0.0f) {
        if (radius > 0.0f) {
            g_explosion_flash_template[9]=radius;
            g_explosion_flash_template[10]=radius;
            g_explosion_flash_template[8]=radius;
        } else {
            g_explosion_flash_template[9]=13.0f;
            g_explosion_flash_template[10]=13.0f;
            g_explosion_flash_template[8]=13.0f;
        }
        moby_spawn_template_effect(g_explosion_flash_template,position,0,0);
    }
}
