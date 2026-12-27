#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/pair_game.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/text.h"
#include "globals/saved_special_mobys.h"

extern float g_pair_game_centre_pull __attribute__((sda));

typedef struct HelperActiveFlagObject {
    char pad0[0x28];
    int f28;
    char pad1[0x68 - 0x2C];
    struct HelperActiveFlagObject *f68;
} HelperActiveFlagObject;

extern HelperActiveFlagObject *g_active_pickup_object __attribute__((sda));

extern int g_special_moby_count __attribute__((sda));

extern SavedSpecialMobys *g_saved_special_mobys[];

extern int g_special_moby_collision[];

/* Adds a pull toward the middle of the play area to a speed, stronger when close to the middle. */
void pair_game_apply_centre_pull(float x, float y, float unused_step, float *velocity_x, float *velocity_y)
{
    float pull = -(g_pair_game_centre_pull * PER_SEC_SQ(1)) / (x * x + y * y);

    *velocity_x = *velocity_x + x * pull;
    *velocity_y = *velocity_y + y * pull;
}

/* Sets a flag on the current active helper object, if there is one. */
void helper_set_active_flag(void)
{
    HelperActiveFlagObject *p = g_active_pickup_object;
    if (p != 0)
        p->f68->f28 = 1;
}

/* Gives the special objects their collision back. */
void special_mobys_collision_on(void)
{
    int n = g_special_moby_count;
    int i;

    for (i = 0; i < n; i++)
        g_saved_special_mobys[i]->unk_098 = g_special_moby_collision[i];
}

/* Takes the collision away from the special objects and keeps it for later. */
void special_mobys_collision_off(void)
{
    int n = g_special_moby_count;
    int i;

    for (i = 0; i < n; i++) {
        g_special_moby_collision[i] = g_saved_special_mobys[i]->unk_098;
        g_saved_special_mobys[i]->unk_098 = 0;
    }
}

extern int g_pair_game_score_layout_a __attribute__((sda));

extern int g_pair_game_score_layout_b __attribute__((sda));

extern char g_str_pair_game_score_format[];

extern int sprintf();

/* Draws the two players' scores on screen. */
void pair_game_draw_scores(Moby *object)
{
    float text[16];
    int *score = (int *)(object->pvars + 0x58);
    int *position = &g_pair_game_score_layout_a;
    int i;
    int *color = &g_pair_game_score_layout_b;

    for (i = 1; i >= 0; i--) {
        sprintf(text, g_str_pair_game_score_format, *score);
        score++;
        text_draw_coloured(position[0], position[1], color[0], text, -1);
        position += 2;
        color++;
    }
}

extern void *part_spawn_hero_relative(void *, void *, int, float, int, int, int);
extern int g_explosion_particle_count __attribute__((sda));
extern float g_explosion_speed_min_l00 __attribute__((sda));
extern float g_explosion_speed_max_l00;
extern int g_sparkle_kind_ranges[] __attribute__((sda));
extern float g_sparkle_size_b;
extern int g_explosion_particle_colors[2] __attribute__((sda));

/* Throws out a burst of small coloured particles from a position, like an explosion. */
void part_spawn_explosion_particles_l00(char *object, float *position)
{
    float point[4], velocity[4];
    int i;
    for (i = 0; i < g_explosion_particle_count; i++) {
        unsigned char kind, random;
        int *color;
        vec_random_direction(point, 0.0f, 0.333f);
        FastVecAdd(point, point, position);
        vec_random_direction(velocity, g_explosion_speed_min_l00 * (1.0f / 60.0f), g_explosion_speed_max_l00 * (1.0f / 60.0f));
        kind = math_random_int_range(g_sparkle_kind_ranges[1], g_sparkle_kind_ranges[2]);
        color = &g_explosion_particle_colors[(unsigned char)object[0xbc]];
        random = math_random_int_below(255);
        part_spawn_hero_relative(point, velocity, *color, g_sparkle_size_b, kind, random, 0);
    }
}

extern int g_background_particle_count __attribute__((sda));
extern int g_background_particle_colors[2];
extern float g_background_particle_spread_y __attribute__((sda));
extern float g_background_particle_spread_z;
extern float g_background_particle_speed_range[2];
extern CameraSystem g_camera_l00;
extern Vec4 g_zero_vector_l00 MACRO_ADDR;

/* Spawns a few random particles in front of the camera each frame for the minigame background. */
void pair_game_spawn_background_particles(Moby *object)
{
    union { VecQuad q; float f[4]; } vectors[2];
    PairGameVars *state = object->pvars;
    int saved = rand();
    int i = 0;
    srand(state->delay);
    while (i < g_background_particle_count) {
        float speed, blend;
        int color;
        unsigned char random;
        vectors[1].q = 0;
        vectors[1].f[0] = 20.0f;
        i++;
        vectors[1].f[1] = math_random_signed_float_range(0.0f, g_background_particle_spread_y);
        vectors[1].f[2] = math_random_signed_float_range(0.0f, g_background_particle_spread_z);
        vectors[0].q = vectors[1].q;
        matrix_mul_vec3(vectors, vectors, g_camera_l00.matrix[0]);
        FastVecAdd(vectors, vectors, g_camera_l00.pos);
        speed = math_random_float_range(g_background_particle_speed_range[0], g_background_particle_speed_range[1]);
        blend = math_random_float_range(0.0f, 1.0f);
        color = FastTweenColor(g_background_particle_colors[0], g_background_particle_colors[1], blend);
        random = math_random_int_below(255);
        part_spawn_hero_relative(vectors, &g_zero_vector_l00, color, speed, 2, random, 0);
    }
    srand(saved);
}
