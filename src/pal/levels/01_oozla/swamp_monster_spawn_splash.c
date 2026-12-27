#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"

extern int g_level_frame_count_l01 __attribute__((sda));
extern char g_str_swamp_splash[];
extern void STUB_printf(char *, int, int);
extern float level_get_water_height_pal(void);
extern void *part_spawn_water_drop_pal(void *, void *, int, int);
extern float g_water_height_l01[] __attribute__((sda));

/* Spawns a splash at the swamp monster: an optional ring effect, drifting bubbles and flying drops, spaced out by a timer (PAL). */
void swamp_monster_spawn_splash_pal(Moby *object, int bubbles, int drops, int splash)
{
    float velocity[4], position[4];
    float height, angle, radius, size;
    void *effect;
    int i, j, type, lifetime;
    int *timer = 0;
    int dropCount = drops;
    int currentFrame;
    if (object->oclass == MOBY_CLASS_SWAMP_MONSTER_I_ARM) {
        timer = (int *)(object->pvars + 0xF4);
    } else if (object->oclass == MOBY_CLASS_SWAMP_MONSTER_I_EYE) {
        timer = (int *)(object->pvars + 0xC8);
    }
    if (timer == 0)
        STUB_printf(g_str_swamp_splash, object->oclass, object->uid);
    currentFrame = g_level_frame_count_l01;
    if (currentFrame - *timer < 11)
        return;
    height = level_get_water_height_pal();
    if (splash) {
        vec_copy(velocity, object->position);
        velocity[2] = height;
        effect = moby_spawn_scaled_effect(velocity, 4.0f);
        if (effect)
            set_moby_color(effect, 0x60, 0x50, 0);
    }
    if (bubbles > 0) {
      i = bubbles;
      do {
        --i;
        velocity[0] = object->position[0] + math_random_float_range(-0.3f, 0.3f);
        velocity[1] = object->position[1] + math_random_float_range(-0.3f, 0.3f);
        velocity[2] = height;
        size = math_random_float_range(0.5f, 0.9f);
        type = ((math_random_int_below(6) + 20) << 24) | 0x5060;
        part_spawn_ripple(velocity, g_water_height_l01, type, size, 5250.0f);
      } while (i != 0);
    }
    if (dropCount > 0) {
      j = dropCount;
      do {
        --j;
        angle = math_random_angle();
        radius = math_random_float_range(0.0f, 0.060000002f);
        velocity[0] = FastCos(angle) * radius;
        velocity[1] = FastSin(angle) * radius;
        velocity[2] = math_random_float_range(0.060000002f, PAL_SPEED(PER_SEC(8)));
        position[0] = object->position[0] + velocity[0] * 8.0f;
        position[1] = object->position[1] + velocity[0] * 8.0f;
        position[2] = height - math_random_float_range(0.0f, 0.2f);
        type = math_random_int_below(2);
        lifetime = math_random_int_range(90, 120);
        part_spawn_water_drop_pal(position, velocity, type, lifetime);
      } while (j != 0);
    }
    *timer = g_level_frame_count_l01;
}
