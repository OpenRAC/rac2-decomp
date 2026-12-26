#include "common.h"
#include "structs/moby.h"
#include "common.h"


#include "common.h"


#include "common.h"

/* The private data of the object, as far as this file uses it. */
typedef struct OozlaPartSpawn5Vars {
    /* 0x00 */ u8 pad_00[0x40C];
    /* 0x40C */ s32 unk_40C;
} OozlaPartSpawn5Vars;

typedef int OozlaQuad __attribute__((mode(TI)));
extern int g_oozla_intro_stage;
extern float level_get_water_height(void);
extern void *moby_spawn_scaled_effect(float *, float);
extern void set_moby_color(void *, int, int, int);
extern float math_random_float_range(float, float);
extern float math_random_angle(void);
extern float FastCos(float);
extern float FastSin(float);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern void *part_spawn_ripple(void *, void *, int, float, float);
extern void *part_spawn_water_drop(void *, void *, int, int);
extern float g_water_l01_height[];

/* Same body as func_L01_003B4200, with this function's own callees. */
/* Same body as func_L01_003D8C00, with this function's own callees. */
/* Spawns a water splash, bubbles and drops at the object, at most once every few frames. */
void part_spawn_water_splash_bubbles(Moby *object, int bubbles, int drops, int splash)
{
    float velocity[4], position[4];
    float height, angle, radius, size;
    OozlaPartSpawn5Vars *state = object->pvars;
    void *effect;
    int i, j, type, lifetime;
    if (g_oozla_intro_stage - state->unk_40C < 11)
        return;
    height = level_get_water_height();
    if (splash) {
        *(OozlaQuad *)velocity = *(OozlaQuad *)object->position;
        velocity[2] = height;
        effect = moby_spawn_scaled_effect(velocity, 2.25f);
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
        size = math_random_float_range(0.3f, 0.6f);
        type = ((math_random_int_below(6) + 20) << 24) | 0x5060;
        part_spawn_ripple(velocity, g_water_l01_height, type, size, 5250.0f);
      } while (i != 0);
    }
    if (drops > 0) {
      j = drops;
      do {
        --j;
        angle = math_random_angle();
        radius = math_random_float_range(0.0f, 0.0500000045f);
        velocity[0] = FastCos(angle) * radius;
        velocity[1] = FastSin(angle) * radius;
        velocity[2] = math_random_float_range(0.0500000045f, 0.13333334f);
        position[0] = object->position[0] + velocity[0] * 8.0f;
        position[1] = object->position[1] + velocity[0] * 8.0f;
        position[2] = height - math_random_float_range(0.0f, 0.2f);
        type = math_random_int_below(2);
        lifetime = math_random_int_range(90, 120);
        part_spawn_water_drop(position, velocity, type, lifetime);
      } while (j != 0);
    }
    state->unk_40C = g_oozla_intro_stage;
}
