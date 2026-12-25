#include "common.h"

#define PER_SECOND 0.016666668f /* 1 / 60 */

/* From 0 on, these two replace the weather's own counts. */
extern float g_wind_min_count SDATA(D_L01_001AF638);
extern float g_wind_max_count SDATA(D_L01_001AF63C);
extern float g_wind_x SDATA(D_L01_001B2EF0);
extern float g_wind_y[] NOT_SDA;
extern float g_wind_change_delay SDATA(D_L01_001B2F00);
extern int g_wind_particle_count MACRO_ADDR;
/* The wind as a vector: g_wind_x and g_wind_y. */
extern float swing_vector __asm__("D_L01_001B2EF0") MACRO_ADDR;

/* Aliases that are part of the object. */
extern float func_00310580(float low, float high); /* math_random_float_range */
extern float func_002E35D0(void *vector); /* vec_length_xy (assumed), and the next one the same */
extern float func_002E35A0(void *vector);

/* Picks a new random wind, the delay before the next change, and how many drops fall in each frame: more in a strong
   wind. Type 0 is rain, the others are lighter weather. */
void part_pick_random_wind_and_count(int weather_type)
{
    float wind_speed, change_delay_min, min_count, max_count;

    if (weather_type == 0) {
        wind_speed = 5.0f;
        change_delay_min = 2.0f;
        max_count = 8.0f;
        min_count = 4.0f;
    } else {
        wind_speed = 2.5f;
        change_delay_min = 20.0f;
        max_count = 3.0f;
        min_count = 2.0f;
    }

    if (g_wind_min_count >= 0.0f) {
        min_count = g_wind_min_count;
    }
    if (g_wind_max_count >= 0.0f) {
        max_count = g_wind_max_count;
    }

    {
        float max_speed = wind_speed * PER_SECOND;
        float strongest_wind[4];

        g_wind_x = func_00310580(-max_speed, max_speed);
        g_wind_y[0] = func_00310580(-max_speed, max_speed);
        g_wind_change_delay = func_00310580(change_delay_min, 10.0f);
        strongest_wind[0] = max_speed;
        strongest_wind[1] = max_speed;
        g_wind_particle_count = (int)((func_002E35D0(&swing_vector) / func_002E35A0(strongest_wind))
                                      * (max_count - min_count) + min_count);
    }
}
