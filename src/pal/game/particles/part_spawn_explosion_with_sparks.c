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
void part_spawn_explosion_with_sparks_pal(Moby *moby, void *position, int sound, float scale, float effect_size)
{
    float zero_velocity[3];
    ExplosionSparkColors color_choices, end_color_choices;
    float burst_speed, spark_size;
    int i, spark_life;
    int *color, *end_color;
    vec_clear_128(zero_velocity);
    for (i=2;i>=0;i--) {
        burst_speed = math_random_float_range(8.0f,10.0f) * PAL_SPEED(PER_SEC(1));
        spark_size = scale * 400000.0f;
        color_choices = g_explosion_spark_colors;
        end_color_choices = g_explosion_spark_end_colors;
        color = &color_choices.colors[math_random_int_below(6)];
        end_color = &end_color_choices.colors[math_random_int_below(6)];
        spark_life = math_random_int_range(12,17);
        part_spawn_firework_spark(position,zero_velocity,*color,*end_color,spark_size,spark_life,math_random_int_range(21,25),burst_speed*scale,0,0);
    }
    if (moby) {
        part_spawn_shockwave_ring_pal(moby,position,zero_velocity,17,127,64,0,48,scale*4.0f);
        part_spawn_shockwave_ring_pal(moby,position,zero_velocity,24,96,32,0,32,scale*3.0f);
        if (moby->state != 0xfe)
            if (moby->state != 0xfd)
                if (sound != -1) PlayMobySound(sound,0,moby);
    }
    if (effect_size != 0.0f) {
        if (effect_size > 0.0f) {
            g_explosion_flash_template[9]=effect_size;
            g_explosion_flash_template[10]=effect_size;
            g_explosion_flash_template[8]=effect_size;
        } else {
            g_explosion_flash_template[9]=13.0f;
            g_explosion_flash_template[10]=13.0f;
            g_explosion_flash_template[8]=13.0f;
        }
        moby_spawn_template_effect(g_explosion_flash_template,position,0,0);
    }
}
