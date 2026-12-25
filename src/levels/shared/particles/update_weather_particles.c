#include "structs/moby.h"
#include "vector_math.h"

typedef unsigned int Quad __attribute__((mode(TI)));

/* The camera's state, up to the end of its rotation. */
typedef struct {
    u8 unk_000[0x140];
    /* 0x140 */ f32 position[4];
    /* 0x150 */ f32 rotation[4]; /* pitch in 1, yaw in 2 */
} CameraPose;

typedef struct {
    Quad vec;
} CameraStep;

/* The own data of the weather moby holds the last position of the camera, at 0x30 bytes. */
#define LAST_CAMERA_POSITION 12

enum WeatherState { WEATHER_STARTS = 0, WEATHER_RUNS = 2 };
enum WeatherType { WEATHER_RAIN = 0, WEATHER_LIGHT = 1 }; /* light: probably snow */

#define PER_SECOND 0.016666668f /* 1 / 60 */
#define TWO_PI 6.2831855f
#define NEAR_DISTANCE 8.0f /* within this distance the drops fall at full speed */
#define CAMERA ((CameraPose *)(g_level_origin_vec - 0x140))

extern int g_current_map_index[] __attribute__((sda));
extern int g_weather_saved_word NOT_SDA;
extern int g_weather_hero_ptr SDATA(D_L01_001A94C0);
extern float g_weather_min_value SDATA(D_L01_001AF62C); /* the lowest speed of rain */
extern float g_weather_height_offset SDATA(D_L01_001AF630); /* the drops start this far above the camera */
extern float g_weather_offset_range SDATA(D_L01_001AF634);
extern float g_weather_min_override SDATA(D_L01_001AF640); /* from 0 on, it replaces the lowest speed */
extern int g_weather_flag_value SDATA(D_L01_001AF644);
extern float g_weather_floor_offset SDATA(D_L01_001AF648); /* the lowest ground, below the camera */
extern float g_weather_fade_start SDATA(D_L01_001AF64C);
extern float g_weather_blend_start SDATA(D_L01_001AF650);
extern float g_weather_scale_factor SDATA(D_L01_001AF654);
extern float g_falling_part_floor_height SDATA(D_L01_001B27B0);
extern float g_wind_change_delay[] __attribute__((sda));
extern int g_wind_particle_count;
extern float g_wind_x[] __attribute__((sda));
extern float g_wind_y[] __attribute__((sda));
/* From 0 to 1, how much of the screen something fills (assumed): fewer drops fall then. */
extern float g_breakable_alpha_check_b[] __attribute__((sda));
extern float g_breakable_alpha_check_a[] __attribute__((sda));
extern char g_level_origin_vec[]; /* the position of the camera */
extern CameraStep g_falling_l01_part_gravity __attribute__((sda)); /* how the camera moved in this frame */
extern int moby_is_in_selected_zone(void *position);
extern void part_pick_random_wind_and_count(int weather_type);
extern int vec_fast_helper_b(void *timer); /* counts a float timer down: whether it has run out (assumed) */
extern void vec_add_offset(void *out, void *position, float length, float yaw, float pitch);
extern float coll_get_heightmap_height(void *position);
extern void part_spawn_ground_impact_effect(void *position);
extern void SpawnSpanParticle(void *position, int kind, float ground, void *velocity);
extern void part_l01_spawn_burst_2(void *position, int kind, void *velocity, float ground);

/* Makes the drops of rain or snow that fall around the camera in each frame, and splashes on the ground for rain. */
void UpdateWeatherParticles(Moby *moby)
{
    float position[4], delta[4], center[4], velocity[4], drop_velocity[4];
    int weather_type, has_splashes, count, i, level;
    float speed_falloff, speed, min_speed, jitter;
    f32 *vars;

    if (!moby_is_in_selected_zone(moby->position)) {
        return;
    }
    g_weather_hero_ptr = g_weather_saved_word;
    level = g_current_map_index[0];
    switch (level) {
    case 12:
    case 19:
    case 512:
        weather_type = WEATHER_LIGHT;
        break;
    default:
        weather_type = WEATHER_RAIN;
        break;
    }
    switch (weather_type) {
    case WEATHER_LIGHT:
        speed_falloff = 0.2f;
        speed = 5.0f;
        min_speed = 0.5f;
        jitter = PER_SECOND;
        has_splashes = 0;
        break;
    case WEATHER_RAIN:
    default:
        speed_falloff = 0.15f;
        has_splashes = 1;
        speed = 18.0f;
        min_speed = g_weather_min_value;
        jitter = 0.033333335f;
        break;
    }
    if (g_weather_min_override >= 0.0f) {
        min_speed = g_weather_min_override;
    }

    vars = moby->pvars;
    switch (moby->state) {
    case WEATHER_STARTS:
        moby->state = WEATHER_RUNS;
        moby->update_dist = 255;
        part_pick_random_wind_and_count(weather_type);
        goto finish;
    case WEATHER_RUNS: {
        float cover_a, cover_b, share, full_count, top;

        if (vec_fast_helper_b(g_wind_change_delay)) {
            part_pick_random_wind_and_count(weather_type);
        }
        FastVecSub(delta, g_level_origin_vec, vars + LAST_CAMERA_POSITION);
        g_falling_l01_part_gravity.vec = *(Quad *)delta;
        cover_a = g_breakable_alpha_check_a[0] - g_weather_fade_start;
        cover_b = g_breakable_alpha_check_b[0] - g_weather_blend_start;
        count = g_wind_particle_count;
        if (cover_a < 0.0f) {
            cover_a = 0.0f;
        }
        if (cover_b < 0.0f) {
            cover_b = 0.0f;
        }
        cover_a /= 1.0f - g_weather_fade_start;
        cover_b /= 1.0f - g_weather_blend_start;
        full_count = IntToFloat(count);
        share = 1.0f - (cover_a > cover_b ? cover_a : cover_b) * g_weather_scale_factor;
        count = FloatToInt(full_count * share);

        /* Drops around a place 16 units before the camera: the further away, the slower. */
        *(Quad *)center = *(Quad *)CAMERA->position;
        vec_add_offset(center, center, 16.0f, CAMERA->rotation[2], CAMERA->rotation[1]);
        center[2] = CAMERA->position[2] + g_weather_height_offset;
        for (i = 0; i < count; i++) {
            float offset, distance, ground, floor, drop_speed;

            *(Quad *)position = *(Quad *)center;
            offset = math_fast_sin_or_cos_a(math_random_float_range(0.0f, TWO_PI));
            offset *= math_random_float_range(0.0f, g_weather_offset_range);
            position[0] += offset;
            offset = math_fast_sin_or_cos_b(math_random_float_range(0.0f, TWO_PI));
            offset *= math_random_float_range(0.0f, g_weather_offset_range);
            position[1] += offset;
            FastVecSub(velocity, position, CAMERA->position);
            distance = vec_length_xy(velocity);
            if (distance <= NEAR_DISTANCE) {
                drop_velocity[0] = g_wind_x[0] + math_random_float_range(-jitter, jitter);
                drop_velocity[1] = g_wind_y[0] + math_random_float_range(-jitter, jitter);
                drop_velocity[2] = -(speed * PER_SECOND);
                drop_velocity[3] = 0.0f;
            } else {
                drop_speed = (distance - NEAR_DISTANCE) * speed_falloff;
                drop_speed = speed - drop_speed;
                if (drop_speed < min_speed) {
                    drop_speed = min_speed;
                }
                drop_velocity[0] = g_wind_x[0] + math_random_float_range(-jitter, jitter);
                drop_velocity[1] = g_wind_y[0] + math_random_float_range(-jitter, jitter);
                drop_velocity[2] = -(drop_speed * PER_SECOND);
                drop_velocity[3] = 0.0f;
            }
            g_falling_part_floor_height = CAMERA->position[2] - g_weather_floor_offset;
            ground = coll_get_heightmap_height(position);
            top = CAMERA->position[2] + g_weather_height_offset;
            if (ground < top) {
                int kind = 0;

                floor = ground < g_falling_part_floor_height ? g_falling_part_floor_height : ground;
                if (distance > NEAR_DISTANCE) {
                    kind = g_weather_flag_value;
                }
                if (weather_type == WEATHER_RAIN) {
                    SpawnSpanParticle(position, kind, floor, drop_velocity);
                }
                if (weather_type == WEATHER_LIGHT) {
                    part_l01_spawn_burst_2(position, kind, drop_velocity, floor);
                }
            }
        }

        /* More drops, close around the camera. */
        count = (int)((float)count * 1.4f);
        *(Quad *)center = *(Quad *)CAMERA->position;
        center[2] = CAMERA->position[2] + g_weather_height_offset;
        for (i = 0; i < count; i++) {
            float offset, ground, floor;

            velocity[0] = g_wind_x[0] + math_random_float_range(-jitter, jitter);
            velocity[1] = g_wind_y[0] + math_random_float_range(-jitter, jitter);
            velocity[2] = -(speed * PER_SECOND);
            velocity[3] = 0.0f;
            *(Quad *)position = *(Quad *)center;
            offset = math_fast_sin_or_cos_a(math_random_float_range(0.0f, TWO_PI));
            offset *= math_random_float_range(0.0f, NEAR_DISTANCE);
            position[0] += offset;
            offset = math_fast_sin_or_cos_b(math_random_float_range(0.0f, TWO_PI));
            offset *= math_random_float_range(0.0f, NEAR_DISTANCE);
            position[1] += offset;
            g_falling_part_floor_height = CAMERA->position[2] - g_weather_floor_offset;
            ground = coll_get_heightmap_height(position);
            top = CAMERA->position[2] + g_weather_height_offset;
            if (ground < top) {
                floor = ground < g_falling_part_floor_height ? g_falling_part_floor_height : ground;
                if (weather_type == WEATHER_RAIN) {
                    SpawnSpanParticle(position, 0, floor, velocity);
                }
                if (weather_type == WEATHER_LIGHT) {
                    part_l01_spawn_burst_2(position, 0, velocity, floor);
                }
            }
        }
        break;
    }
    default:
        goto finish;
    }

    /* Splashes: some around a place 30 units before the camera and some closer by. */
    if (has_splashes) {
        *(Quad *)center = *(Quad *)g_level_origin_vec;
        vec_add_offset(center, center, 30.0f, CAMERA->rotation[2], CAMERA->rotation[1]);
        center[2] = CAMERA->position[2] + g_weather_height_offset;
        for (i = 0; i < count; i++) {
            float offset;

            *(Quad *)position = *(Quad *)center;
            offset = math_fast_sin_or_cos_a(math_random_float_range(0.0f, TWO_PI));
            offset *= math_random_float_range(0.0f, 30.0f);
            position[0] += offset;
            offset = math_fast_sin_or_cos_b(math_random_float_range(0.0f, TWO_PI));
            offset *= math_random_float_range(0.0f, 30.0f);
            position[1] += offset;
            part_spawn_ground_impact_effect(position);
        }
        *(Quad *)center = *(Quad *)g_level_origin_vec;
        vec_add_offset(center, center, 4.0f, CAMERA->rotation[2], CAMERA->rotation[1]);
        center[2] = CAMERA->position[2] + g_weather_height_offset;
        for (i = 0; i < count; i++) {
            float offset;

            *(Quad *)position = *(Quad *)center;
            offset = math_fast_sin_or_cos_a(math_random_float_range(0.0f, TWO_PI));
            offset *= math_random_float_range(0.0f, 8.0f);
            position[0] += offset;
            offset = math_fast_sin_or_cos_b(math_random_float_range(0.0f, TWO_PI));
            offset *= math_random_float_range(0.0f, 8.0f);
            position[1] += offset;
            part_spawn_ground_impact_effect(position);
        }
    }
finish:
    /* KEPT: the pointer is moved on; an index compiles to another order. */
    vars += LAST_CAMERA_POSITION;
    *(Quad *)vars = *(Quad *)g_level_origin_vec;
}
