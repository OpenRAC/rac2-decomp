#include "common.h"
#include "vector_math.h"
/* part_pick_random_wind_and_count_pal, the PAL copy of part_pick_random_wind_and_count: the same C, where the rate constant
   becomes 0.020000001f and both swing bounds take the 50 Hz scale, the 10.0f bound through a local. */

/* Sets the random swing band and derives its duration from the resulting speed. */
extern float g_wind_min_count SDATA(D_L01_001AF638);

extern float g_wind_max_count SDATA(D_L01_001AF63C);

extern float g_wind_x SDATA(D_L01_001B2EF0);

extern float g_wind_change_delay SDATA(D_L01_001B2F00);

extern float g_wind_y[] NOT_SDA;

extern int g_wind_particle_count MACRO_ADDR;


extern float swing_vector __asm__("D_L01_001B2EF0") MACRO_ADDR;
void part_pick_random_wind_and_count_pal(int weather_type)
{
    float wind_speed, change_delay_min, change_delay_max, min_count, max_count;

    if (weather_type == 0) {
        wind_speed = 5.0f;
        change_delay_max = 10.0f;
        change_delay_min = 2.0f;
        max_count = 8.0f;
        min_count = 4.0f;
    } else {
        wind_speed = 2.5f;
        change_delay_max = 10.0f;
        change_delay_min = 20.0f;
        max_count = 3.0f;
        min_count = 2.0f;
    }

    if (g_wind_min_count >= 0.0f)
        min_count = g_wind_min_count;
    if (g_wind_max_count >= 0.0f)
        max_count = g_wind_max_count;

    {
        float max_speed = wind_speed * 0.020000001f;
        float strongest_wind[4];

        g_wind_x = math_random_float_range(-max_speed, max_speed);
        g_wind_y[0] = math_random_float_range(-max_speed, max_speed);
        g_wind_change_delay = math_random_float_range((change_delay_min * 5.0f + 2.0f) * 0.16666667f,
                                       (change_delay_max * 5.0f + 2.0f) * 0.16666667f);
        strongest_wind[0] = max_speed;
        strongest_wind[1] = max_speed;
        g_wind_particle_count = (int)((vec_length_xy((char *)&swing_vector) /
                            FastVecLength(strongest_wind)) *
                               (max_count - min_count) +
                           min_count);
    }
}
